const UI_SCALE = 1.1;
function fit(){
  const z = UI_SCALE;
  document.querySelectorAll(".col").forEach(c=>c.style.zoom=z);
}
addEventListener("resize", fit); fit();

const CFG = {
  playerSlots: 32, otherSlots: 50,
   maxWeight: 85, otherMaxWeight: 85,
  imgPath: "img/"
};
const S = {
  hotbar: [null,null,null,null,null],
  player: [], other: [],
  name: "PLAYER", otherName: "GROUND", otherSub: "Other type of inventory",
  sel: null
};

const hasCef = typeof cef !== "undefined";
const emit = (ev, ...a) => hasCef ? cef.emit(ev, ...a) : console.log("[emit]", ev, ...a);

if (hasCef) {
  cef.on("inventory:open",   json => { resetView(); load(JSON.parse(json)); show(true); });
  cef.on("inventory:update", json => load(JSON.parse(json)));
  cef.on("inventory:close",  ()   => show(false));
}
function load(d){
  S.name = d.name || S.name;
  CFG.maxWeight = d.maxWeight || CFG.maxWeight;
  CFG.otherMaxWeight = d.otherMax || CFG.otherMaxWeight;
  S.hotbar = (d.hotbar || []).concat([null,null,null,null,null]).slice(0,5);
  S.player = d.player || [];
  S.other  = d.other  || [];
  S.otherName = d.otherName || "GROUND";
  S.otherSub  = d.otherSub  || "Other type of inventory";
  if (drag.mode === "drag"){ deferRender = true; return; }
  render();
}

const $ = id => document.getElementById(id);
const fmtKg = n => (Math.round(n*100)/100).toFixed(2);
const total = arr => arr.reduce((s,i)=> s + (i ? i.qty*i.weight : 0), 0);

function slotEl(inv, idx, item){
  const el = document.createElement("div");
  el.className = "slot";
  el.dataset.inv = inv; el.dataset.idx = idx;
  if (S.sel && S.sel.inv===inv && S.sel.idx===idx) el.classList.add("sel");
  if (inv==="hotbar" && !item) el.innerHTML = `<div class="key">${idx+1}</div>`;
  if (item){
    const isImg = /\.(png|jpe?g|webp|svg|gif)$/i.test(item.icon||"");
    el.innerHTML =
      (inv==="hotbar" ? `<div class="key" style="font-size:40px;color:rgba(255,255,255,.07)">${idx+1}</div>` : "") +
      `<span class="qty">${item.qty}x</span><span class="kg">${item.qty*item.weight>=1? fmtKg(item.qty*item.weight)+"kg" : Math.round(item.qty*item.weight*1000)+"g"}</span>` +
      (isImg ? `<img src="${CFG.imgPath}${item.icon}" draggable="false" onerror="this.replaceWith(Object.assign(document.createElement('div'),{className:'glyph',textContent:'📦'}))">`
             : `<div class="glyph">${item.icon||"📦"}</div>`) +
      (item.dur!=null ? `<div class="dur"><i style="width:${item.dur}%"></i></div>` : "") +
      `<span class="nm">${item.name}</span>`;
  }
  return el;
}
function fill(container, inv, arr, count){
  container.innerHTML = "";
  for (let i=0;i<count;i++) container.appendChild(slotEl(inv,i,arr[i]||null));
}
function render(){
  fill($("hotbar"),"hotbar",S.hotbar,5);
  fill($("player"),"player",S.player,Math.max(CFG.playerSlots,S.player.length));
  fill($("other"), "other", S.other, Math.max(CFG.otherSlots,S.other.length));
  const pw = total(S.player)+total(S.hotbar), ow = total(S.other);
  $("pname").textContent = S.name.toUpperCase();
  $("pw").textContent = `${fmtKg(pw)} / ${CFG.maxWeight} KG`;
  $("pbar").style.width = Math.min(100, pw/CFG.maxWeight*100)+"%";
  $("oname").textContent = S.otherName.toUpperCase();
  $("osub").textContent = S.otherSub;
  $("ow").textContent = `${fmtKg(ow)} / ${CFG.otherMaxWeight} KG`;
  syncAmount(false);
}
const get = (inv,idx) => S[inv][idx] || null;
function show(v){
  $("app").classList.toggle("open", v);
  if (!v){ hideTip(); resetView(); }
}
function resetView(){
  resetDrag();
  S.sel = null;
  syncAmount(true);
  paintSelection();
}

const tip = $("tip");
function hideTip(){ tip.style.display="none"; }
const DRAG_THRESHOLD = 6;
const LONG_PRESS_MS  = 350;
const TOUCH_GHOST_LIFT = 70;
const drag = {mode:"none", pid:null, sx:0, sy:0, from:null, src:null, touch:false, timer:null, grid:null, lastY:0};
let deferRender = false;
const ghost = $("drag");
let hoverEl = null;

const sameSlot = (a,b) => a && b && a.inv===b.inv && a.idx===b.idx;
function toViewport(x, y){
  return {x, y};
}
function slotAt(x, y){
  const slots = document.querySelectorAll(".grid .slot");
  for (const el of slots){
    const g = el.closest(".grid").getBoundingClientRect();
    if (x < g.left || x > g.right || y < g.top || y > g.bottom) continue;
    const r = el.getBoundingClientRect();
    if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) return el;
  }
  return null;
}
function slotRef(el){ return {inv: el.dataset.inv, idx: +el.dataset.idx}; }
function setHover(el){
  if (hoverEl === el) return;
  if (hoverEl) hoverEl.classList.remove("over");
  hoverEl = el;
  if (el) el.classList.add("over");
}
const GHOST_HALF = 41;
function moveGhost(x, y){
  ghost.style.left = (x - GHOST_HALF) + "px";
  ghost.style.top  = (y - GHOST_HALF - (drag.touch ? TOUCH_GHOST_LIFT : 0)) + "px";
}
function paintSelection(){
  document.querySelectorAll(".slot").forEach(s=>{
    const on = S.sel && S.sel.inv===s.dataset.inv && S.sel.idx===+s.dataset.idx;
    s.classList.toggle("sel", !!on);
  });
}
function select(ref){
  const same = S.sel && sameSlot(S.sel, ref);
  S.sel = ref;
  syncAmount(!same);
  paintSelection();
}
function deselect(){
  S.sel = null;
  syncAmount(true);
  paintSelection();
}

function clearPress(){
  if (drag.timer){ clearTimeout(drag.timer); drag.timer = null; }
}
function startDrag(x, y){
  drag.mode = "drag";
  ghost.innerHTML = drag.src.innerHTML;
  ghost.className = "slot";
  ghost.style.transform = "scale(" + UI_SCALE + ")";
  ghost.style.display = "block";
  drag.src.classList.add("ghost");
  moveGhost(x, y);
}
function resetDrag(){
  clearPress();
  drag.mode = "none";
  drag.grid = null;
  ghost.style.display = "none";
  if (drag.src) drag.src.classList.remove("ghost");
  setHover(null);
  if (deferRender){ deferRender = false; render(); }
}

document.addEventListener("pointerdown", e=>{
  if (e.pointerType === "mouse" && e.button !== 0) return;
  const touch = e.pointerType !== "mouse";
  const s = e.target.closest(".slot");
  resetDrag();
  if (!s){
    const g = e.target.closest(".grid");
    if (g && touch) startScroll(e, g);
    return;
  }
  const ref = slotRef(s);
  const item = get(ref.inv, ref.idx);
  drag.mode = "pending";
  drag.pid = e.pointerId;
  drag.sx = e.clientX; drag.sy = e.clientY;
  drag.from = ref; drag.src = s;
  drag.grid = s.closest(".grid");
  drag.touch = touch;
  hideTip();
  if (drag.touch && item){
    const pid = e.pointerId;
    drag.timer = setTimeout(()=>{
      drag.timer = null;
      if (drag.mode === "pending" && drag.pid === pid) startDrag(drag.sx, drag.sy);
    }, LONG_PRESS_MS);
  }
});

function startScroll(e, g){
  drag.mode = "scroll";
  drag.pid = e.pointerId;
  drag.touch = true;
  drag.grid = g;
  drag.lastY = e.clientY;
}

window.addEventListener("blur", resetDrag);

document.addEventListener("pointermove", e=>{
  if (drag.mode === "none" || e.pointerId !== drag.pid) return;
  if (drag.mode === "pending"){
    if (Math.hypot(e.clientX - drag.sx, e.clientY - drag.sy) < DRAG_THRESHOLD) return;
    if (drag.touch){ clearPress(); drag.mode = "scroll"; drag.lastY = e.clientY; return; }
    if (!get(drag.from.inv, drag.from.idx)){ drag.mode = "scroll"; return; }
    startDrag(e.clientX, e.clientY);
  }
  if (drag.mode === "scroll"){
    if (drag.touch && drag.grid) drag.grid.scrollTop += drag.lastY - e.clientY;
    drag.lastY = e.clientY;
    return;
  }
  if (drag.mode === "drag"){
    moveGhost(e.clientX, e.clientY);
    setHover(slotAt(e.clientX, e.clientY));
  }
});

document.addEventListener("touchmove", e=>{ if (drag.mode === "drag" || drag.mode === "scroll") e.preventDefault(); }, {passive:false});
document.addEventListener("contextmenu", e=>e.preventDefault());

function endPointer(e){
  if (drag.mode === "none" || e.pointerId !== drag.pid) return;
  const mode = drag.mode, from = drag.from;
  const target = e.type === "pointerup" ? slotAt(e.clientX, e.clientY) : null;
  resetDrag();
  if (e.type === "pointercancel") return;
  if (mode === "drag"){
    const to = target ? slotRef(target) : null;
    if (to && !sameSlot(from, to)){ select(from); move(from, to); }
    return;
  }
  if (mode === "pending") tapSlot(from);
}
document.addEventListener("pointerup", endPointer);
document.addEventListener("pointercancel", endPointer);

function tapSlot(to){
  if (!to) return;
  if (S.sel){
    if (sameSlot(S.sel, to)) { deselect(); return; }
    const from = S.sel;
    if (get(from.inv, from.idx) && !(from.inv === "other" && to.inv === "other")) { move(from, to); return; }
    deselect();
  }
  if (get(to.inv, to.idx)) select(to);
}

document.addEventListener("pointermove", e=>{
  if (drag.mode !== "none" || e.pointerType !== "mouse") return;
  const s = e.target.closest(".slot");
  const it = s && get(s.dataset.inv, +s.dataset.idx);
  if (!it){ hideTip(); return; }
  tip.innerHTML = `<b>${it.name}</b><span>Jumlah: ${it.qty}<br>Berat: ${fmtKg(it.qty*it.weight)} kg${it.dur!=null?`<br>Kondisi: ${it.dur}%`:""}</span>`;
  tip.style.display = "block";
  tip.style.left = Math.min(e.clientX+16, innerWidth-250)+"px";
  tip.style.top  = Math.min(e.clientY+16, innerHeight-110)+"px";
});

function move(from, to){
  const a = get(from.inv, from.idx);
  if (!a || sameSlot(from, to)) return;
  if (from.inv === "other" && to.inv === "other") return;

  if (to.inv !== "other") applyLocalMove(from, to, a);

  emit("inventory:move", from.inv, from.idx, to.inv, to.idx);
  S.sel = (to.inv === "other") ? null : {inv: to.inv, idx: to.idx};
  render();
}

function applyLocalMove(from, to, a){
  if (from.inv === "other") return;
  const b = get(to.inv, to.idx);

  if (from.inv === to.inv){
    S[to.inv][to.idx] = a;
    S[from.inv][from.idx] = b || null;
    return;
  }
  if (from.inv === "player" && to.inv === "hotbar"){
    for (let j = 0; j < S.hotbar.length; j++) if (S.hotbar[j] && S.hotbar[j].id === a.id) S.hotbar[j] = null;
    if (b && b.home != null && !S.player[b.home]) S.player[b.home] = b;
    a.home = from.idx;
    S.hotbar[to.idx] = a;
    S.player[from.idx] = null;
    return;
  }
  if (from.inv === "hotbar" && to.inv === "player"){
    S.hotbar[from.idx] = null;
    if (a.home != null && !S.player[a.home]) S.player[a.home] = a;
  }
}

function toast(t){ const el=$("toast"); el.textContent=t; el.classList.add("show"); clearTimeout(toast.t); toast.t=setTimeout(()=>el.classList.remove("show"),1600); }
function amount(){ return Math.max(0, parseInt($("amount").value)||0); }
function selItem(){ return S.sel ? get(S.sel.inv, S.sel.idx) : null; }
function syncAmount(reset){
  const it = selItem(), el = $("amount"), max = it ? it.qty : 0;
  el.max = max;
  const v = reset ? 0 : amount();
  el.value = Math.max(0, Math.min(max, v));
}
$("amount").addEventListener("input", ()=>{
  const it = selItem(), el = $("amount");
  if (it && el.value !== "" && parseInt(el.value) > it.qty) el.value = it.qty;
});
$("amount").addEventListener("change", ()=>syncAmount(false));

$("btnClose").onclick = ()=>{ emit("inventory:close"); show(false); };
$("btnUse").onclick = ()=>{
  if (!S.sel || !get(S.sel.inv,S.sel.idx)) return toast("Pilih item dulu");
  emit("inventory:use", S.sel.inv, S.sel.idx, 1);
};
$("btnGive").onclick = ()=>{
  if (!S.sel || !get(S.sel.inv,S.sel.idx)) return toast("Pilih item dulu");
  const it = selItem(), n = Math.min(amount(), it.qty);
  if (n < 1) return toast("Isi jumlah dulu");
  emit("inventory:give", S.sel.inv, S.sel.idx, n);
};
document.addEventListener("keydown", e=>{
  if (e.key==="Escape" || e.key==="Tab"){ e.preventDefault(); emit("inventory:close"); show(false); }
  if (e.target.tagName==="INPUT") return;
  if (/^[1-5]$/.test(e.key) && S.sel){
    const it = get(S.sel.inv,S.sel.idx);
    if (it && S.sel.inv!=="hotbar") move(S.sel, {inv:"hotbar", idx:+e.key-1});
  }
});

if (!hasCef){
  load({
    name:"Sato Yumihada", maxWeight:85,
    hotbar:[
      {id:"pumpkin",name:"Haunted Pumpkin",qty:9,weight:.1,icon:"🎃",dur:60},
      {id:"brew",name:"Witch's Toxic Brew",qty:9,weight:.1,icon:"🧪",dur:30},
      null,
      {id:"radio",name:"Radio",qty:1,weight:1,icon:"📻"},
      {id:"phone",name:"Phone",qty:1,weight:.1,icon:"📱"}
    ],
    player:[{id:"scrap",name:"Metal Scrap",qty:330,weight:.01,icon:"⚙️"}],
    other:[]
  });
  show(true);
}