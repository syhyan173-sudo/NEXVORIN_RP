
const $ = id => document.getElementById(id);
const pad2 = n => String(n).padStart(2, "0");
const esc = s => String(s == null ? "" : s).replace(/[&<>"']/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", "\"": "&quot;", "'": "&#39;" }[c]));
const fmtNum = n => String(n || "").replace(/\D/g, "").replace(/(\d{4})(?=\d)/g, "$1-");
const mmss = s => { s = Math.max(0, Math.floor(s || 0)); return Math.floor(s / 60) + ":" + pad2(s % 60); };
const PALETTE = ["#5e5ce6", "#ff375f", "#30b0c7", "#ff9f0a", "#c73434", "#bf5af2", "#ff453a", "#64d2ff"];
const colorOf = s => PALETTE[[...String(s)].reduce((a, c) => a + c.charCodeAt(0), 0) % PALETTE.length];
const initials = n => String(n || "?").trim().split(/\s+/).slice(0, 2).map(w => w[0] || "").join("").toUpperCase();
const av = (name, cls = "") => `<div class="av ${cls}" style="background:${colorOf(name)}">${esc(initials(name))}</div>`;
const load = (k, d) => { try { const v = localStorage.getItem(k); return v ? JSON.parse(v) : d; } catch (e) { return d; } };
const save = (k, v) => { try { localStorage.setItem(k, JSON.stringify(v)); } catch (e) {} };
function setText(id, text) { const el = $(id); if (el && el.textContent !== text) el.textContent = text; }
const PHONE_TEXT_CELLS = 8;

function packText(s) {
    const str = String(s == null ? "" : s);
    const out = [];
    for (let c = 0; c < PHONE_TEXT_CELLS; c++) {
        let v = 0;
        for (let b = 0; b < 4; b++) {
            const i = c * 4 + b;
            let code = 0;
            if (i < str.length) {
                code = str.charCodeAt(i);
                if (code < 32 || code > 126) code = 63;
            }
            v |= code << (b * 8);
        }
        out.push(v);
    }
    return out;
}

function emit(name, ...args) {
    try {
        if (!window.cef || typeof window.cef.emit !== "function") return;
        const flat = [];
        for (const a of args) {
            if (typeof a === "string") flat.push(...packText(a));
            else if (typeof a === "boolean") flat.push(a ? 1 : 0);
            else flat.push(Number(a) || 0);
        }
        window.cef.emit(name, ...flat);
    } catch (e) {}
}

function decodeArgs(spec) {
    const kinds = spec ? spec.split(",") : [];
    return function (raw) {
        const out = [];
        let p = 0;
        for (const k of kinds) {
            if (k === "t") {
                let s = "", ended = false;
                for (let c = 0; c < PHONE_TEXT_CELLS; c++) {
                    const v = (raw[p++] | 0);
                    for (let b = 0; b < 4; b++) {
                        const code = (v >> (b * 8)) & 0xFF;
                        if (code === 0) ended = true;
                        if (!ended) s += String.fromCharCode(code);
                    }
                }
                out.push(s);
            } else {
                out.push(Number(raw[p++]) || 0);
            }
        }
        return out;
    };
}
function nowHM() {
    if (timeMode === "game") return pad2(gameTime.h) + ":" + pad2(gameTime.m);
    const d = new Date();
    return pad2(d.getHours()) + ":" + pad2(d.getMinutes());
}

const ICONS = {
    valet: '<path d="M4 17l8-8 4 4-8 8z"/><circle cx="17" cy="7" r="3"/>',
    back: '<path d="M15 5l-7 7 7 7"/>',
    chev: '<path d="M9 5l7 7-7 7"/>',
    down: '<path d="M5 9l7 7 7-7"/>',
    search: '<circle cx="11" cy="11" r="6.5"/><path d="M16 16l4.5 4.5"/>',
    plus: '<path d="M12 5v14M5 12h14"/>',
    eye: '<path d="M2 12s4-7 10-7 10 7 10 7-4 7-10 7S2 12 2 12z"/><circle cx="12" cy="12" r="3"/>',
    download: '<path d="M12 4v11M7 10l5 5 5-5M5 20h14"/>',
    pencil: '<path d="M4 20l4-1 11-11-3-3L5 16z"/>',
    palette: '<circle cx="12" cy="12" r="9"/><circle cx="8" cy="10" r="1.2"/><circle cx="12" cy="7" r="1.2"/><circle cx="16" cy="10" r="1.2"/>',
    x: '<path d="M6 6l12 12M18 6L6 18"/>',
    check: '<path d="M5 12.5l4.5 4.5L19 7.5"/>',
    phone: '<path d="M5 4h4l2 5-2.5 1.5a11 11 0 0 0 5 5L15 13l5 2v4a2 2 0 0 1-2 2A16 16 0 0 1 3 6a2 2 0 0 1 2-2z"/>',
    video: '<rect x="3" y="7" width="13" height="10" rx="2"/><path d="M16 11l5-3v8l-5-3"/>',
    send: '<path d="M4 12l16-8-6 16-2-7z"/>',
    clip: '<path d="M20 11l-8 8a5 5 0 0 1-7-7l8-8a3.5 3.5 0 0 1 5 5l-8 8a2 2 0 0 1-3-3l7-7"/>',
    mic: '<rect x="9" y="3" width="6" height="11" rx="3"/><path d="M5 11a7 7 0 0 0 14 0M12 18v3"/>',
    cam: '<path d="M4 8h3l2-3h6l2 3h3v11H4z"/><circle cx="12" cy="13" r="3.5"/>',
    flip: '<path d="M4 9a8 8 0 0 1 14-3l2-1v5h-5l2-2a5 5 0 0 0-9 2"/><path d="M20 15a8 8 0 0 1-14 3l-2 1v-5h5l-2 2a5 5 0 0 0 9-2"/>',
    bolt: '<path d="M13 2L4 14h7l-1 8 9-12h-7z"/>',
    play: '<path d="M8 5v14l11-7z" fill="currentColor"/>',
    pause: '<path d="M7 5h4v14H7zM13 5h4v14h-4z" fill="currentColor"/>',
    next: '<path d="M6 5l10 7-10 7zM17 5h2v14h-2z" fill="currentColor"/>',
    prev: '<path d="M18 5L8 12l10 7zM5 5h2v14H5z" fill="currentColor"/>',
    heart: '<path d="M12 20s-7-4.5-7-10a4 4 0 0 1 7-2.6A4 4 0 0 1 19 10c0 5.5-7 10-7 10z"/>',
    shuffle: '<path d="M4 7h3l10 10h3M4 17h3l3-3M14 7h3l3 3"/><path d="M17 4l3 3-3 3M17 14l3 3-3 3"/>',
    repeat: '<path d="M4 12V9a3 3 0 0 1 3-3h11M20 12v3a3 3 0 0 1-3 3H6"/><path d="M17 3l3 3-3 3M7 21l-3-3 3-3"/>',
    trash: '<path d="M4 7h16M9 7V4h6v3M6 7l1 13h10l1-13"/>',
    share: '<path d="M12 3v12M8 7l4-4 4 4M5 13v7h14v-7"/>',
    list: '<path d="M8 6h12M8 12h12M8 18h12"/><path d="M4 6h.01M4 12h.01M4 18h.01"/>',
    home: '<path d="M4 11l8-7 8 7v9h-5v-6h-6v6H4z"/>',
    library: '<path d="M4 6h3v12H4zM9 6h3v12H9z"/><path d="M15 5l3.5 1-3 12-3.5-1z"/>',
    chat: '<path d="M4 5h16v11H9l-5 4z"/>',
    status: '<circle cx="12" cy="12" r="8"/><path d="M12 4a8 8 0 0 1 0 16"/>',
    sliders: '<path d="M4 6h10M18 6h2M4 12h4M12 12h8M4 18h12M20 18h0"/><circle cx="16" cy="6" r="2"/><circle cx="10" cy="12" r="2"/><circle cx="16" cy="18" r="2"/>',
    user: '<circle cx="12" cy="8" r="4"/><path d="M4 21a8 8 0 0 1 16 0"/>',
    wifi: '<path d="M2 9a15 15 0 0 1 20 0M5 12.5a10 10 0 0 1 14 0M8.5 16a5 5 0 0 1 7 0"/><circle cx="12" cy="19.5" r=".8"/>',
    bt: '<path d="M7 7l10 10-5 4V3l5 4L7 17"/>',
    plane: '<path d="M3 13l18-7-7 18-2-7z"/>',
    hotspot: '<circle cx="12" cy="12" r="2.5"/><path d="M7.5 7.5a6.4 6.4 0 0 0 0 9M16.5 7.5a6.4 6.4 0 0 1 0 9M4.5 4.5a10.6 10.6 0 0 0 0 15M19.5 4.5a10.6 10.6 0 0 1 0 15"/>',
    bell: '<path d="M6 17V11a6 6 0 0 1 12 0v6l1.5 2h-15z"/><path d="M10 21h4"/>',
    moon: '<path d="M20 14A8 8 0 1 1 10 4a6 6 0 0 0 10 10z"/>',
    bag: '<path d="M5 8h14l-1 12H6zM9 8V6a3 3 0 0 1 6 0v2"/>',
    briefcase: '<rect x="3" y="7" width="18" height="13" rx="2"/><path d="M9 7V5h6v2"/>',
    bank: '<path d="M3 9l9-5 9 5M5 10v8M9 10v8M15 10v8M19 10v8M3 20h18"/>',
    globe: '<circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c3 3.5 3 14.5 0 18M12 3c-3 3.5-3 14.5 0 18"/>',
    pin: '<path d="M12 21s-6-6-6-11a6 6 0 0 1 12 0c0 5-6 11-6 11z"/><circle cx="12" cy="10" r="2"/>',
    arrowUp: '<path d="M12 19V5M6 11l6-6 6 6"/>',
    arrowDown: '<path d="M12 5v14M6 13l6 6 6-6"/>',
    car: '<path d="M5 16V11l2-5h10l2 5v5"/><path d="M3 16h18v3H3z"/><circle cx="7.5" cy="17.5" r="1.5"/><circle cx="16.5" cy="17.5" r="1.5"/>',
    bus: '<rect x="5" y="3" width="14" height="14" rx="3"/><path d="M5 11h14M9 17l-2 4M15 17l2 4"/><circle cx="9" cy="14" r=".8"/><circle cx="15" cy="14" r=".8"/>',
    lock: '<rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/>',
    unlock: '<rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V8a4 4 0 0 1 7.7-1.5"/>',
    fuel: '<path d="M4 21V5a2 2 0 0 1 2-2h7a2 2 0 0 1 2 2v16M4 21h11"/><path d="M15 9h2l3 3v7a1 1 0 0 1-2 0v-6"/><path d="M7 7h5"/>',
    card: '<rect x="2.5" y="5" width="19" height="14" rx="2.5"/><path d="M2.5 10h19M6 15h4"/>',
    clock: '<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/>',
    missed: '<path d="M5 19L19 5M19 5v8M19 5h-8"/>',
    dots: '<circle cx="12" cy="5" r="1.8" fill="currentColor" stroke="none"/><circle cx="12" cy="12" r="1.8" fill="currentColor" stroke="none"/><circle cx="12" cy="19" r="1.8" fill="currentColor" stroke="none"/>',
    users: '<circle cx="9" cy="8" r="3.5"/><path d="M2.5 20a6.5 6.5 0 0 1 13 0"/><path d="M16 4.6a3.5 3.5 0 0 1 0 6.8M18.5 13.8A6.5 6.5 0 0 1 21.5 20"/>'
};
const svg = (k, cls = "") => `<svg class="ic ${cls}" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">${ICONS[k] || ""}</svg>`;

let contacts = [];
const me = { name: "", num: "" };

let callLog = [];

let chats = [];

const stories = [];

let notifs = [];
let photos = load("mp_photos", []);
let bankValue = 0;
const bankLog = [];
let nearby = [];

const WP_DEFAULT = "assets/wallpaper.jpg";
let wpCur = load("mp_wallpaper", "") || WP_DEFAULT;
const wpSrc = () => wpCur;
function wpApply() {
    document.querySelectorAll(".wallpaper, .lock-wp").forEach(img => {
        if (img.getAttribute("src") !== wpCur) img.src = wpCur;
    });
}
function wpSet(src) { wpCur = src; save("mp_wallpaper", src); wpApply(); }
function wpReset() { wpCur = WP_DEFAULT; save("mp_wallpaper", ""); wpApply(); }
function applyAirUI() { const sb = $("sb"); if (sb) sb.classList.toggle("air-on", !!stg.air); }

let JOBS = [];
const MARKET = [
    { t: "Ikan Segar", p: "$250", s: "Penjual: Budi", c: "#30b0c7", i: "🐟" },
    { t: "Semen 50kg", p: "$1.200", s: "Toko Bangunan Jaya", c: "#8e8e93", i: "🧱" },
    { t: "Bensin 10L", p: "$180", s: "Pom Nexvorin", c: "#ff9f0a", i: "⛽" },
    { t: "Kayu Jati", p: "$900", s: "Dimas", c: "#a2845e", i: "🪵" },
    { t: "Jam Tangan", p: "$2.500", s: "Sari Dewi", c: "#5e5ce6", i: "⌚" }
];
const SAFARI_FAV = [
    ["Wiki Nexvorin", "#5e5ce6", "M"], ["Berita Kota", "#ff375f", "B"],
    ["Peta Kota", "#c73434", "P"], ["Bursa", "#ff9f0a", "$"]
];

const TRACK_DEFS = [
    ["Nexvorin Anthem", "Nexvorin Orchestra", "Royal Sessions", 96, 220, ["#ff7a18", "#af002d"]],
    ["Malam di Kota", "Lintas Kota", "Night Drive", 84, 196, ["#2b5876", "#4e4376"]],
    ["Lampu Pasar", "Sari & Band", "Pasar Sore", 110, 262, ["#f7971e", "#ffd200"]],
    ["Jalan Pulang", "Dimas Band", "Pulang", 92, 247, ["#00c6ff", "#0072ff"]],
    ["Hujan Senja", "Nadia", "Senja", 72, 174, ["#8e9eab", "#64748b"]],
    ["Olahraga Pagi", "Turbo Beat", "Gym Nexvorin", 128, 294, ["#991111", "#ef3838"]],
    ["Gerbang Timur", "Rizky Pratama", "Gerbang", 100, 233, ["#c33764", "#1d2671"]],
    ["Bintang Utara", "Nexvorin Choir", "Langit", 78, 185, ["#654ea3", "#eaafc8"]],
    ["Kopi Sore", "Lo-Fi Desa", "Teras", 88, 208, ["#a1683a", "#d9a86c"]],
    ["Balapan Liar", "Speedway", "Turbo", 140, 330, ["#ff416c", "#ff4b2b"]],
    ["Lagu Tidur", "Nadia", "Senja", 66, 165, ["#243b55", "#141e30"]],
    ["Festival Kota", "Nexvorin Orchestra", "Royal Sessions", 118, 277, ["#fc4a1a", "#f7b733"]]
];
const PAT = [0, 3, 7, 12, 7, 3, 10, 12];
const tracks = TRACK_DEFS.map((d, i) => ({
    id: "t" + i, title: d[0], artist: d[1], album: d[2], bpm: d[3],
    grad: d[5], dur: 150 + ((i * 37) % 110), src: "",
    notes: PAT.map(s => d[4] * Math.pow(2, s / 12))
}));
const trackById = id => tracks.find(t => t.id === id);
const PLAYLISTS = [
    { id: "pl1", name: "Lagu Favorit", desc: "Pilihan terbaik kamu", ids: [0, 1, 2, 3, 4, 5] },
    { id: "pl2", name: "Malam di Kota", desc: "Teman perjalanan malam", ids: [1, 4, 10, 8] },
    { id: "pl3", name: "Semangat Pagi", desc: "Mulai harimu", ids: [5, 9, 3, 11] },
    { id: "pl4", name: "Santai Sore", desc: "Sambil nongkrong", ids: [8, 2, 7, 4] }
];
const GENRES = [
    ["Pop", "#e13300"], ["Rock", "#8d67ab"], ["Dangdut", "#1e3264"], ["Hip-Hop", "#ba5d07"],
    ["Jazz", "#477d95"], ["Olahraga", "#8a1e1e"], ["Malam", "#2d46b9"], ["Santai", "#8c1932"]
];

const player = {
    list: [], idx: 0, playing: false, base: 0, t0: 0, vol: 0.7,
    ctx: null, gain: null, timer: null, audio: null,
    shuffle: false, repeat: false, liked: {}, lastId: null, lastIcon: null
};

function pTrack() { return player.list[player.idx] || null; }
function pPos() {
    const t = pTrack();
    if (!t) return 0;
    if (t.src && player.audio) return player.audio.currentTime || 0;
    return player.playing ? player.base + (Date.now() - player.t0) / 1000 : player.base;
}
function pDur() {
    const t = pTrack();
    if (!t) return 0;
    if (t.src && player.audio && isFinite(player.audio.duration)) return player.audio.duration;
    return t.dur;
}
function pStopSound() {
    clearInterval(player.timer);
    player.timer = null;
    if (player.audio) player.audio.pause();
}
function pAudioCtx() {
    if (!player.ctx) {
        const AC = window.AudioContext || window.webkitAudioContext;
        if (!AC) return null;
        player.ctx = new AC();
        player.gain = player.ctx.createGain();
        player.gain.gain.value = player.vol * 0.18;
        player.gain.connect(player.ctx.destination);
    }
    if (player.ctx.state === "suspended") player.ctx.resume();
    return player.ctx;
}
function pSynth(t) {
    const ctx = pAudioCtx();
    if (!ctx) return;
    clearInterval(player.timer);
    const beat = 60 / t.bpm;
    let step = 0;
    const tone = () => {
        const f = t.notes[step % t.notes.length];
        step++;
        const n = ctx.currentTime;
        const o = ctx.createOscillator();
        const g = ctx.createGain();
        o.type = "triangle";
        o.frequency.value = f;
        g.gain.setValueAtTime(0.0001, n);
        g.gain.exponentialRampToValueAtTime(1, n + 0.02);
        g.gain.exponentialRampToValueAtTime(0.0001, n + beat * 0.9);
        o.connect(g);
        g.connect(player.gain);
        o.start(n);
        o.stop(n + beat);
    };
    tone();
    player.timer = setInterval(tone, beat * 1000);
}
function pStart(from = 0) {
    const t = pTrack();
    if (!t) return;
    pStopSound();
    player.playing = true;
    player.base = from;
    player.t0 = Date.now();
    if (t.src) {
        if (!player.audio) player.audio = new Audio();
        if (player.audio.src !== t.src) player.audio.src = t.src;
        player.audio.currentTime = from;
        player.audio.volume = player.vol;
        player.audio.play().catch(() => {});
    } else {
        pSynth(t);
    }
}
function pPause() {
    if (!player.playing) return;
    player.base = pPos();
    player.playing = false;
    pStopSound();
}
function pToggle() {
    if (!pTrack()) return;
    if (player.playing) pPause(); else pStart(player.base);
}
function pPlay(list, idx) {
    player.list = list;
    player.idx = Math.max(0, idx);
    pStart(0);
}
function pNext() {
    if (!player.list.length) return;
    player.idx = player.shuffle
        ? Math.floor(Math.random() * player.list.length)
        : (player.idx + 1) % player.list.length;
    pStart(0);
}
function pPrev() {
    if (!player.list.length) return;
    if (pPos() > 3) { pStart(0); return; }
    player.idx = (player.idx - 1 + player.list.length) % player.list.length;
    pStart(0);
}
function pSeek(sec) {
    player.base = sec;
    if (player.audio && pTrack() && pTrack().src) player.audio.currentTime = sec;
    if (player.playing) pStart(sec);
}
function pVolume(v) {
    player.vol = Math.min(1, Math.max(0, v));
    if (player.gain) player.gain.gain.value = player.vol * 0.18;
    if (player.audio) player.audio.volume = player.vol;
}

const APPS = {};

const wa = { tab: "chats", chat: null, gid: null, view: null, menu: false, story: null, q: "", notif: true, sel: [] };
const WA_TABS = [["chats", "Chat", "chat"], ["groups", "Grup", "users"], ["status", "Pembaruan", "status"], ["calls", "Panggilan", "phone"], ["settings", "Setelan", "sliders"]];
let waBlocked = load("mp_wa_blocked", []);
let waGroups = load("mp_wa_groups", []);
const waSaveAll = () => { save("mp_wa_blocked", waBlocked); save("mp_wa_groups", waGroups); };

const waDigits = n => String(n || "").replace(/\D/g, "");
const waSaved = num => !!phFindName(num);
const waIsBlocked = num => waBlocked.includes(waDigits(num));
const waTitle = c => phFindName(c.num) || c.name;

function waTick(st) {
    if (st === "read") return '<i class="tick read">✓✓</i>';
    if (st === "delivered") return '<i class="tick">✓✓</i>';
    return '<i class="tick sent">✓</i>';
}
function waDeliverLater(m, online) {
    m.st = "sent";
    if (!online) return;
}
function waMarkRead(num) {
    const d = waDigits(num);
    const c = chats.find(x => waDigits(x.num) === d);
    if (!c) return;
    c.msgs.forEach(m => { if (m.me) m.st = "read"; });
    if (currentApp === "WhatsApp") refresh();
}
const waIsGOwner = g => (g.owner || "me") === "me";
const waHeadTitle = c => (waSaved(c.num) ? waTitle(c) : fmtNum(waDigits(c.num)));

const waPresence = {};
const waIsOnline = num => !!(waPresence[waDigits(num)] && waPresence[waDigits(num)].online);
function waStatus(c) {
    if (waIsOnline(c.num)) return "Online";
    const sn = c.seen || (waPresence[waDigits(c.num)] || {}).seen || "";
    return sn ? "Terakhir dilihat " + waFmtSeen(sn) : "Offline";
}

function waSetPresence(num, online, seen) {
    const d = waDigits(num);
    waPresence[d] = { online: !!online, seen: seen ? String(seen) : "" };
    const c = chats.find(x => waDigits(x.num) === d);
    if (c && seen) c.seen = String(seen);
    if (online) {
        const mark = m => {};
        if (c) c.msgs.forEach(mark);
        waGroups.forEach(g => { if (g.members.some(m => waDigits(m.num) === d)) g.msgs.forEach(mark); });
    }
    if (currentApp === "WhatsApp") refresh();
}

function waToggleBlock(num) {
    const d = waDigits(num);
    if (!d) return;
    if (waBlocked.includes(d)) { waBlocked = waBlocked.filter(x => x !== d); toast("Blokir dibuka"); }
    else { waBlocked.push(d); toast("Kontak diblokir"); }
    waSaveAll();
}

function waMenuHTML(items) {
    return `<div class="wa-scrim" data-act="wa-menu-close"></div><div class="wa-menu">${items.map(([a, l, d]) => `<button data-act="${a}" class="${d ? "danger" : ""}">${l}</button>`).join("")}</div>`;
}

function waBack() {
    if (wa.avbig) { wa.avbig = null; return; }
    if (wa.photo) { wa.photo = null; return; }
    if (wa.view === "avprev") { wa.view = "avedit"; return; }
    if (wa.story !== null) { waCloseStory(); return; }
    if (wa.view === "pick" || wa.view === "composer" || wa.view === "bio") { wa.view = null; return; }
    wa.menu = false;
    wa.mem = null;
    if (wa.view === "editc") { wa.view = "profile"; return; }
    if (wa.view === "newgroup") { wa.view = null; wa.tab = "groups"; return; }
    if (wa.view) { wa.view = null; return; }
    if (wa.gid) { wa.gid = null; return; }
    if (wa.chat) { wa.chat = null; return; }
}

function waCreateGroup() {
    const name = ($("waGName") ? $("waGName").value : "").trim();
    if (!name || wa.sel.length === 0) { toast("Isi nama grup dan pilih minimal satu anggota"); refresh(); return; }
    const members = wa.sel.map(d => {
        const c = contacts.find(x => waDigits(x.num) === d);
        return { name: c ? c.name : fmtNum(d), num: fmtNum(d) };
    });
    const g = { id: "g" + Date.now(), name, owner: "me", admins: [], members, msgs: [] };
    waGroups.unshift(g);
    waSaveAll();
    Object.assign(wa, { view: null, gid: g.id, chat: null, tab: "groups", sel: [], menu: false });
    toast("Grup dibuat");
    refresh();
}

function waLeaveGroup() {
    const i = waGroups.findIndex(x => x.id === wa.gid);
    if (i >= 0) waGroups.splice(i, 1);
    waSaveAll();
    Object.assign(wa, { gid: null, view: null, menu: false, tab: "groups" });
    toast("Anda keluar dari grup");
    refresh();
}

function waTabbar() {
    return `<nav class="tabbar">${WA_TABS.map(([k, l, i]) => `<button data-act="wa-tab" data-t="${k}" style="opacity:1;color:${wa.tab === k ? "#a80000" : "#8696a0"}">${svg(i)}<span>${l}</span></button>`).join("")}</nav>`;
}

function waTabHTML() {
    let head = "", body = "";
    if (wa.tab === "chats") {
        const q = wa.q.toLowerCase();
        const list = chats.filter(c => !q || c.name.toLowerCase().includes(q));
        head = `<div class="wa-top"><span class="link" data-act="wa-edit">${wa.edit ? "Selesai" : "Edit"}</span><b>Chat</b><button class="ibtn" data-act="wa-new" style="color:#a80000">${svg("plus")}</button></div>
            <div class="wa-search">${svg("search")}<input id="waQ" data-in="wa-q" placeholder="Cari" value="${esc(wa.q)}"></div>`;
        body = list.map(c => {
            const last = c.msgs[c.msgs.length - 1] || { t: "", tm: "" };
            return `<div class="wa-row${wa.edit ? " wa-editrow" : ""}" data-act="${wa.edit ? "wa-chatdel" : "wa-open"}" data-id="${c.id}">${wa.edit ? `<span class="wa-del">−</span>` : ""}${waRingHTML(c.num, c.name)}
                <div class="wa-mid"><b>${esc(waTitle(c))}</b><span>${last.me ? waTick(last.st) + " " : ""}${esc(last.t)}</span></div>
                <div class="wa-end"><small class="${c.unread ? "" : "plain"}">${esc(last.tm)}</small>${c.unread ? `<em>${c.unread}</em>` : ""}</div></div>`;
        }).join("") || `<div class="empty">Tidak ada chat.</div>`;
    } else if (wa.tab === "groups") {
        head = `<div class="wa-top"><b>Grup</b><button class="ibtn" data-act="wa-newgroup" style="color:#a80000">${svg("plus")}</button></div>`;
        body = waGroups.map(g => {
            const last = g.msgs[g.msgs.length - 1];
            const sub = last ? (last.me ? "Anda" : last.from) + ": " + last.t : g.members.length + 1 + " peserta";
            return `<div class="wa-row" data-act="wa-gopen" data-id="${g.id}">${av(g.name)}
                <div class="wa-mid"><b>${esc(g.name)}</b><span>${esc(sub)}</span></div>
                <div class="wa-end"><small class="plain">${last ? esc(last.tm) : ""}</small></div></div>`;
        }).join("") || `<div class="empty">Belum ada grup. Ketuk + untuk membuat grup.</div>`;
    } else if (wa.tab === "status") {
        head = `<div class="wa-top"><b>Pembaruan</b></div>`;
        body = `<div class="wa-row" data-act="wa-mystatus">${waAv(me.num, me.name)}<div class="wa-mid"><b>Status saya</b><span>${waMyPosts.length ? "Ketuk untuk melihat" : "Ketuk untuk menambahkan pembaruan"}</span></div></div>
            <div class="sec-h">Pembaruan terbaru</div>` +
            waGroupRows();
    } else if (wa.tab === "calls") {
        const f = wa.cfilter || "all";
        head = `<div class="wa-top"><b>Panggilan</b><button class="ibtn" data-act="wa-newcall" style="color:#a80000">${svg("plus")}</button></div>
            <div class="wa-chips"><button class="${f === "all" ? "on" : ""}" data-act="wa-cf" data-f="all">Semua</button><button class="${f === "miss" ? "on" : ""}" data-act="wa-cf" data-f="miss">Tak terjawab</button></div>`;
        let html = "", last = "";
        callLog.filter(c => f === "all" || c.type === "miss").forEach(c => {
            const day = waCallDay(c.stamp);
            if (day !== last) { html += `<div class="sec-h">${esc(day)}</div>`; last = day; }
            const red = c.type === "miss";
            const arrow = c.type === "out" ? "↗" : "↙";
            html += `<div class="wa-row" data-act="call" data-num="${esc(c.num)}">${waAv(c.num, c.name)}
                <div class="wa-mid"><b class="${red ? "red" : ""}">${esc(c.name)}</b><span class="${red ? "red" : ""}">${arrow} ${esc(c.t)}${c.dur ? " · " + mmss(c.dur) : ""}</span></div>
                <span class="ibtn" style="color:#a80000">${svg("phone")}</span></div>`;
        });
        body = html || `<div class="empty">${f === "miss" ? "Tidak ada panggilan tak terjawab." : "Belum ada panggilan."}</div>`;
    } else {
        head = `<div class="wa-top"><b>Setelan</b></div>`;
        const selfD = waDigits(me.num);
        const selfHas = !!(waAvMap[selfD] && waAvMap[selfD].mid);
        body = `<div class="wa-row" data-act="${selfHas ? "wa-avview" : "wa-avedit"}" data-n="${selfD}"><span class="wa-avwrap">${waAv(me.num, me.name, "wa-selfav")}<i class="wa-avcam">${svg("cam")}</i></span><div class="wa-mid"><b>${esc(me.name)}</b><span>${esc(me.num)}</span></div></div>
            <div class="wa-row" data-act="wa-avedit"><div class="wa-mid"><b>Foto profil</b><span>${selfHas ? "Ganti atau hapus foto" : "Pilih dari Galeri"}</span></div></div>
            <div class="wa-row" data-act="wa-bioedit"><div class="wa-mid"><b>Bio</b><span>${esc(waBioOf(me.num) || "Tambah bio")}</span></div></div>
            <div class="sec-h">Preferensi</div>
            <div class="wa-row" data-act="wa-notif"><div class="wa-mid"><b>Notifikasi pesan</b><span>${wa.notif ? "Aktif" : "Nonaktif"}</span></div></div>
            <div class="wa-row" data-act="wa-blist"><div class="wa-mid"><b>Kontak diblokir</b><span>${waBlocked.length} kontak</span></div></div>
            <div class="wa-row" data-act="wa-toast" data-m="Pengaturan privasi belum tersedia"><div class="wa-mid"><b>Privasi</b><span>Terakhir dilihat, foto profil</span></div></div>`;
    }
    return `<div class="app wa">${head}<div class="app-scroll">${body}</div>${wa.tab === "status" ? waFabsHTML() : ""}${waTabbar()}</div>`;
}

function waChatHTML() {
    const c = chats.find(x => x.id === wa.chat);
    if (!c) { wa.chat = null; return waTabHTML(); }
    const title = waHeadTitle(c);
    const saved = waSaved(c.num);
    const st = waStatus(c);
    const blocked = waIsBlocked(c.num);
    const msgs = c.msgs.map(m => `<div class="msg ${m.me ? "me" : ""}${m.kind === "balas" ? " rq-msg" : ""}">${waMsgBody(m)}<small>${esc(m.tm)}${m.me ? " " + waTick(m.st) : ""}</small></div>`).join("");
    const menu = wa.menu ? waMenuHTML([
        ["wa-profile", "Lihat kontak"],
        ...(saved ? [] : [["wa-addc", "Tambah ke kontak"]]),
        ["wa-block", blocked ? "Buka blokir" : "Blokir", !blocked],
        ["wa-clear", "Hapus chat", true]
    ]) : "";
    const input = blocked
        ? `<div class="wa-blocked">Kontak ini diblokir. <b data-act="wa-unblock">Buka blokir</b></div>`
        : `<div class="wa-input"><span class="ibtn" data-act="wa-attach" data-for="chat">${svg("clip")}</span><input id="waInput" placeholder="Pesan" data-enter="wa-send"><button class="wa-send" data-act="wa-send">${svg("send")}</button></div>`;
    return `<div class="app wa-chat">
        <div class="wa-chead">
            <span class="ibtn" data-act="wa-back">${svg("back")}</span>
            ${waAv(c.num, title)}
            <div class="wa-cname" data-act="wa-profile"><b>${esc(title)}</b><small class="st">${esc(st)}</small></div>
            <span class="ibtn" data-act="call" data-num="${esc(c.num)}" style="color:#a80000">${svg("phone")}</span>
            <span class="ibtn" data-act="wa-toast" data-m="Panggilan video belum tersedia" style="color:#a80000">${svg("video")}</span>
            <span class="ibtn" data-act="wa-menu">${svg("dots")}</span>
        </div>
        <div class="wa-msgs" id="waMsgs">${msgs}</div>
        ${input}
        ${menu}
    </div>`;
}

function waGroupChatHTML() {
    const g = waGroups.find(x => x.id === wa.gid);
    if (!g) { wa.gid = null; return waTabHTML(); }
    const msgs = g.msgs.map(m => `<div class="msg ${m.me ? "me" : ""}">${m.me ? "" : `<b class="from" style="color:${colorOf(m.from)}">${esc(m.from)}</b>`}${m.img ? `<img class="msg-img" src="${m.img}" alt="">` : esc(m.t)}<small>${esc(m.tm)}${m.me ? " " + waTick(m.st) : ""}</small></div>`).join("")
        || `<div class="wa-hint">Belum ada pesan di grup ini.</div>`;
    const menu = wa.menu ? waMenuHTML([["wa-ginfo", "Info grup"], ["wa-gleave", "Keluar grup", true]]) : "";
    return `<div class="app wa-chat">
        <div class="wa-chead">
            <span class="ibtn" data-act="wa-back">${svg("back")}</span>
            ${av(g.name)}
            <div class="wa-cname" data-act="wa-ginfo"><b>${esc(g.name)}</b><small>${g.members.length + 1} peserta</small></div>
            <span class="ibtn" data-act="wa-menu">${svg("dots")}</span>
        </div>
        <div class="wa-msgs" id="waMsgs">${msgs}</div>
        <div class="wa-input"><span class="ibtn" data-act="wa-attach" data-for="group">${svg("clip")}</span><input id="waInput" placeholder="Pesan" data-enter="wa-gsend"><button class="wa-send" data-act="wa-gsend">${svg("send")}</button></div>
        ${menu}
    </div>`;
}

function waProfileHTML() {
    const c = chats.find(x => x.id === wa.chat);
    if (!c) { wa.view = null; return waChatHTML(); }
    const title = waHeadTitle(c);
    const saved = waSaved(c.num);
    const blocked = waIsBlocked(c.num);
    const st = waStatus(c);
    const menu = wa.menu ? waMenuHTML(saved ? [["wa-editc", "Edit kontak"]] : [["wa-addc", "Tambah ke kontak"]]) : "";
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Info kontak</b><span class="ibtn" data-act="wa-menu">${svg("dots")}</span></div>
        <div class="app-scroll">
            <div class="wa-pbig">${waAvBig(c.num, title)}<b>${esc(title)}</b><small class="st">${esc(st)}</small></div>
            <div class="wa-pact">
                <button data-act="wa-msgp">${svg("chat")}<span>Pesan</span></button>
                <button data-act="call" data-num="${esc(c.num)}">${svg("phone")}<span>Telepon</span></button>
                <button data-act="wa-toast" data-m="Panggilan video belum tersedia">${svg("video")}<span>Video</span></button>
            </div>
            <div class="wa-grp">
                <div class="wa-row2 info"><span>Nomor</span>${esc(fmtNum(waDigits(c.num)))}</div>
                <div class="wa-bio"><small>Bio</small><b>${esc(waBioOf(c.num) || "Belum ada bio")}</b></div>
                ${saved ? "" : `<div class="wa-row2" data-act="wa-addc">Tambah ke kontak</div>`}
                <div class="wa-row2 danger" data-act="wa-clear">Hapus chat</div>
            </div>
            <div class="wa-grp">
                <div class="wa-row2 danger" data-act="wa-block">${blocked ? "Buka blokir" : "Blokir"} ${esc(waTitle(c))}</div>
            </div>
        </div>
        ${menu}
    </div>`;
}

function waEditHTML() {
    const c = chats.find(x => x.id === wa.chat);
    if (!c) { wa.view = null; return waChatHTML(); }
    const name = phFindName(c.num) || c.name;
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Edit kontak</b><button class="wa-hbtn" data-act="wa-esave">Simpan</button></div>
        <div class="app-scroll">
            <div class="wa-form"><label>Nama</label><input id="waEName" value="${esc(name)}" placeholder="Nama"></div>
            <div class="wa-form"><label>Nomor telepon</label><input id="waENum" value="${esc(fmtNum(waDigits(c.num)))}" placeholder="Nomor telepon" inputmode="numeric"></div>
        </div>
    </div>`;
}

function waGroupInfoHTML() {
    const g = waGroups.find(x => x.id === wa.gid);
    if (!g) { wa.view = null; return waTabHTML(); }
    const owner = waIsGOwner(g);
    const admins = g.admins || [];
    const rows = g.members.map(m => {
        const d = waDigits(m.num);
        const isAdm = admins.includes(d);
        return `<div class="wa-row" ${owner ? `data-act="wa-member" data-n="${d}"` : ""}>${waAv(m.num, m.name)}<div class="wa-mid"><b>${esc(m.name)}</b><span>${esc(fmtNum(d))}</span></div>${isAdm ? '<span class="wa-adm">Admin</span>' : ""}</div>`;
    }).join("");
    const target = wa.mem ? g.members.find(m => waDigits(m.num) === wa.mem) : null;
    const targetAdm = !!target && admins.includes(waDigits(target.num));
    const menu = target && owner ? `<div class="wa-scrim" data-act="wa-mem-close"></div><div class="wa-menu">
        <div class="wa-mhead">${esc(target.name)}</div>
        ${targetAdm
            ? `<button data-act="wa-mrmadm" data-n="${wa.mem}">Berhenti jadi admin</button>`
            : `<button data-act="wa-mkadm" data-n="${wa.mem}">Jadikan admin</button>`}
        <button class="danger" data-act="wa-mkick" data-n="${wa.mem}">Keluarkan dari grup</button>
    </div>` : "";
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Info grup</b></div>
        <div class="app-scroll">
            <div class="wa-pbig">${av(g.name, "big")}<b>${esc(g.name)}</b><small>Grup · ${g.members.length + 1} peserta</small></div>
            <div class="sec-h">${g.members.length + 1} peserta</div>
            <div class="wa-row">${waAv(me.num, me.name || "Anda")}<div class="wa-mid"><b>Anda</b><span>${esc(fmtNum(waDigits(me.num)))}</span></div>${owner ? '<span class="wa-adm">Admin</span>' : ""}</div>
            ${rows}
            <div class="wa-grp"><div class="wa-row2 danger" data-act="wa-gleave">Keluar dari grup</div></div>
        </div>
        ${menu}
    </div>`;
}

function waNewGroupHTML() {
    const list = [...contacts].sort((a, b) => a.name.localeCompare(b.name));
    const rows = list.map(c => {
        const d = waDigits(c.num);
        const on = wa.sel.includes(d);
        return `<div class="wa-row" data-act="wa-pick" data-n="${d}">${waAv(c.num, c.name)}
            <div class="wa-mid"><b>${esc(c.name)}</b><span>${esc(c.num)}</span></div>
            <span class="wa-chk ${on ? "on" : ""}">${on ? svg("check") : ""}</span></div>`;
    }).join("");
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Grup baru</b><button class="wa-hbtn" data-act="wa-gcreate">Buat</button></div>
        <div class="wa-search"><input id="waGName" placeholder="Nama grup"></div>
        <div class="sec-h">Pilih anggota · ${wa.sel.length} dipilih</div>
        <div class="app-scroll">${rows || '<div class="empty">Belum ada kontak tersimpan.</div>'}</div>
    </div>`;
}

function waBlockedHTML() {
    const rows = waBlocked.map(d => {
        const c = contacts.find(x => waDigits(x.num) === d);
        const name = c ? c.name : fmtNum(d);
        return `<div class="wa-row">${waAv(d, name)}<div class="wa-mid"><b>${esc(name)}</b><span>${esc(fmtNum(d))}</span></div><button class="wa-hbtn" data-act="wa-unblock-n" data-n="${d}">Buka</button></div>`;
    }).join("");
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Kontak diblokir</b></div>
        <div class="app-scroll">${rows || '<div class="empty">Tidak ada kontak yang diblokir.</div>'}</div>
    </div>`;
}

let waMyPosts = [];
let waLiked = load("mp_wa_liked", {});
const WA_BGS = ["#8c1212", "#d32525", "#5e0707", "#34b7f1", "#7e57c2", "#ef5350", "#ff9800", "#8d6e63"];
const waCompose = { mode: "img", bg: "#8c1212", text: "", pick: -1 };
function waSaveX() { save("mp_wa_liked", waLiked); }

const WA_PART = 32;
const WA_MAX_PARTS = 1500;
const waMedia = {};
let waOwnSeen = false;
const waNewMid = () => 1 + Math.floor(Math.random() * 1999999999);

function waChunks(str) {
    const out = [];
    for (let i = 0; i < str.length; i += WA_PART) out.push(str.slice(i, i + WA_PART));
    return out;
}

function waUpload(payload, mediaKind, done) {
    const mid = waNewMid();
    const parts = waChunks(payload);
    let i = 0;
    const step = () => {
        for (let n = 0; n < 16 && i < parts.length; n++, i++) emit("phone:waUp", mid, i, parts[i]);
        if (i < parts.length) { setTimeout(step, 25); return; }
        emit("phone:waUpDone", mid, parts.length, mediaKind);
        if (done) done(mid, parts.length);
    };
    step();
    return mid;
}

function xUpload(payload, done) {
    const mid = waNewMid();
    const parts = waChunks(payload);
    let i = 0;
    const step = () => {
        for (let n = 0; n < 16 && i < parts.length; n++, i++) emit("phone:xUp", mid, i, parts[i]);
        if (i < parts.length) { setTimeout(step, 25); return; }
        emit("phone:xUpDone", mid, parts.length);
        if (done) done(mid, parts.length);
    };
    step();
    return mid;
}

function waPhotoB64(src) {
    return new Promise(resolve => {
        const img = new Image();
        img.onload = () => {
            for (const side of [512, 400, 320, 256]) {
                for (const q of [0.85, 0.7, 0.55]) {
                    const k = Math.min(1, side / Math.max(img.width, img.height, 1));
                    const cv = document.createElement("canvas");
                    cv.width = Math.max(1, Math.round(img.width * k));
                    cv.height = Math.max(1, Math.round(img.height * k));
                    cv.getContext("2d").drawImage(img, 0, 0, cv.width, cv.height);
                    const b64 = cv.toDataURL("image/jpeg", q).split(",")[1] || "";
                    if (b64.length > 0 && b64.length <= WA_PART * WA_MAX_PARTS) { resolve(b64); return; }
                }
            }
            resolve(null);
        };
        img.onerror = () => resolve(null);
        img.src = src;
    });
}

function waMediaEntry(mid) {
    return waMedia[mid] || (waMedia[mid] = { parts: 0, got: {}, n: 0, data: null, asked: false, missing: false });
}

function waFetchMedia(mid, fromX = false) {
    if (!mid) return;
    const m = waMediaEntry(mid);
    if (m.data !== null || m.asked) return;
    m.asked = true;
    emit(fromX ? "phone:xFetch" : "phone:waFetch", mid);
}

function waMaybeDone(mid) {
    const m = waMedia[mid];
    if (!m || m.data !== null || m.missing || m.parts <= 0 || m.n < m.parts) return;
    let s = "";
    for (let i = 0; i < m.parts; i++) s += m.got[i] || "";
    m.data = s;
    m.got = {};
    if (currentApp === "WhatsApp") refresh();
    else xRenderSoon();
}

function waMsgFrom(body) {
    const str = String(body == null ? "" : body);
    const m = /^\[(Foto|Balas)\]#(\d+)(?:#(\d+))?$/.exec(str);
    if (!m) return { t: str };
    return { t: "", mid: Number(m[2]), kind: m[1] === "Foto" ? "foto" : "balas", pid: Number(m[3] || 0) };
}

function waPreview(body) {
    const f = waMsgFrom(body);
    if (!f.mid) return String(body);
    return f.kind === "foto" ? "Foto" : "Membalas status";
}

function waReplyCard(text, pid) {
    return `<div class="wa-rq" data-act="wa-rstatus" data-pid="${pid || 0}"><small>Balas status:</small><span>${esc(text)}</span></div>`;
}

const waPhotoSrc = {};
function waPhotoTag(src, key) {
    waPhotoSrc[key] = src;
    return `<img class="msg-img" src="${src}" alt="" data-act="wa-photo" data-pk="${key}">`;
}

function waMsgBody(m) {
    if (m.img) return waPhotoTag(m.img, "o" + (m.pk || (m.pk = Math.random().toString(36).slice(2))));
    if (m.kind === "balas" && !m.mid) return waReplyCard(m.t, m.pid);
    if (!m.mid) return esc(m.t);
    const d = waMedia[m.mid];
    if (d && d.missing) return `<i>${m.kind === "balas" ? "Balasan tidak tersedia" : "Foto tidak tersedia"}</i>`;
    if (!d || d.data === null) { waFetchMedia(m.mid); return `<i>Memuat...</i>`; }
    if (m.kind === "balas") return waReplyCard(d.data, m.pid);
    return waPhotoTag("data:image/jpeg;base64," + d.data, "m" + m.mid);
}

function waStoryPayload(s) {
    if (!s) return null;
    if (s.img || s.text) return s;
    const d = waMedia[s.mid];
    if (d && d.missing) return { ...s, type: "text", text: "Status tidak tersedia", bg: s.bg || WA_BGS[0] };
    if (!d || d.data === null) { waFetchMedia(s.mid); return null; }
    return s.type === "img" ? { ...s, img: "data:image/jpeg;base64," + d.data } : { ...s, text: d.data };
}

function waFabsHTML() {
    return `<div class="wa-fabs"><button class="wa-fab wa-fab-sm" data-act="wa-newtext" aria-label="Status teks">${svg("pencil")}</button><button class="wa-fab" data-act="wa-newphoto" aria-label="Status foto">${svg("cam")}</button></div>`;
}

function waPostStatus(mid, kind, bg, parts) {
    emit("phone:waStatusPost", mid, kind, bg, parts);
    emit("phone:waStatusList");
}

function waPickGridHTML(act) {
    if (!photos.length) return `<div class="empty">Belum ada foto. Ambil foto dulu di aplikasi Kamera.</div>`;
    return `<div class="wa-pick-grid">${photos.map((p, i) => `<img src="${p.src}" data-act="${act}" data-i="${i}" alt="">`).join("")}</div>`;
}
function waPickHTML() {
    const to = wa.gid ? "grup" : "chat";
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Kirim foto ke ${to}</b></div>
        <div class="app-scroll">${waPickGridHTML("wa-pickimg")}</div>
    </div>`;
}
function waStoryOf(key) {
    return typeof key === "string" ? waFindPost(Number(key.slice(1))) : null;
}

function waCapText(s) {
    if (!s || !s.cap) return "";
    const d = waMedia[s.cap];
    if (!d || d.data === null) { waFetchMedia(s.cap); return ""; }
    return d.data;
}

function waComposerHTML() {
    const edit = waCompose.editPid != null;
    if (waCompose.mode === "text") {
        return `<div class="app wa-cfull" style="background:${waCompose.bg}">
            <div class="wa-ctop"><span class="wa-cbtnc" data-act="wa-back">${svg("x")}</span><span class="wa-cbtnc" data-act="wa-cbgnext">${svg("palette")}</span></div>
            <div class="wa-ctext-wrap"><textarea id="waCText" data-in="wa-ctext" maxlength="120" placeholder="Ketik status">${esc(waCompose.text)}</textarea></div>
            <div class="wa-cbottom"><button class="wa-csend" data-act="wa-cpost">${svg("send")}</button></div>
        </div>`;
    }
    const src = edit ? waCompose.editImg : (waCompose.pick >= 0 && photos[waCompose.pick] ? photos[waCompose.pick].src : null);
    if (src) {
        return `<div class="app wa-cfull">
            <div class="wa-ctop"><span class="wa-cbtnc" data-act="${edit ? "wa-back" : "wa-cunpick"}">${svg("x")}</span></div>
            <div class="wa-cimg"><img src="${src}" alt=""></div>
            <div class="wa-capbar"><input id="waCap" data-in="wa-cap" maxlength="120" placeholder="Tambah keterangan..." value="${esc(waCompose.cap)}"></div>
            <div class="wa-cbottom wa-cbottom-row"><span class="wa-stpill">${svg("status")}<span>Status (1 disertakan)</span></span><button class="wa-csend" data-act="wa-cpost">${svg("send")}</button></div>
        </div>`;
    }
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Galeri</b></div>
        <div class="app-scroll">${waPickGridHTML("wa-cpick")}</div>
    </div>`;
}

function waMyListHTML() {
    const rows = waMyPosts.map((p, i) => {
        const pay = waStoryPayload(p);
        const thumb = pay && pay.type === "img"
            ? `<img src="${pay.img}" alt="">`
            : `<span class="wa-mthumb-txt" style="background:${p.bg}">${esc(pay && pay.text ? pay.text.slice(0, 8) : "")}</span>`;
        return `<div class="wa-row wa-mrow" data-act="wa-mview" data-pid="${p.pid}"><span class="wa-mthumb">${thumb}</span>
            <div class="wa-mid"><b>${p.viewers || 0}x dilihat</b><span>${esc(p.time)} • Bagikan hanya ke kontak</span></div>
            <button class="ibtn wa-mmore" data-act="wa-mopts" data-i="${i}">${svg("dots")}</button></div>`;
    }).join("");
    const menu = wa.mopt != null && waMyPosts[wa.mopt]
        ? waMenuHTML([["wa-medit", "Edit"], ["wa-mpdel", "Hapus", true]]) : "";
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Status saya</b></div>
        <div class="app-scroll">${rows || `<div class="empty">Belum ada status. Ketuk tombol di bawah untuk membuat.</div>`}<div class="wa-mnote">Status akan hilang setelah 24 jam.</div></div>
        ${waFabsHTML()}${menu}
    </div>`;
}

let waViewTimer = null;
const WA_VIEW_MS = 10000;

function waFindPost(pid) {
    return waMyPosts.find(p => p.pid === pid) || stories.find(x => x.pid === pid) || null;
}

function waGroupOf(item) {
    if (!item) return [];
    return item.own ? waMyPosts : stories.filter(x => x.owner === item.owner);
}

function waMarkView(item) {
    if (!item || item.own) return;
    emit("phone:waView", item.owner, item.pid);
    waFetchMedia(item.mid);
    if (item.cap) waFetchMedia(item.cap);
}

function waOpenStory(pid) {
    const item = waFindPost(pid);
    if (!item) { toast("Status sudah tidak tersedia"); return; }
    wa.story = "p" + pid;
    wa.viewStart = Date.now();
    waMarkView(item);
    if (waViewTimer) clearInterval(waViewTimer);
    waViewTimer = setInterval(() => {
        if (wa.story === null) { clearInterval(waViewTimer); waViewTimer = null; return; }
        const pct = Math.min(100, (Date.now() - wa.viewStart) / WA_VIEW_MS * 100);
        const f = $("waProgFill");
        if (f) f.style.width = pct + "%";
        if (pct >= 100) waStoryStep(1);
    }, 100);
}

function waCloseStory() {
    if (waViewTimer) { clearInterval(waViewTimer); waViewTimer = null; }
    wa.story = null;
    if (currentApp === "WhatsApp") refresh();
}

function waStoryStep(dir) {
    const cur = waStoryOf(wa.story);
    if (!cur) { waCloseStory(); return; }
    const grp = waGroupOf(cur);
    const i = grp.indexOf(cur) + dir;
    if (i >= grp.length) { waCloseStory(); return; }
    const next = grp[Math.max(0, i)];
    wa.story = "p" + next.pid;
    wa.viewStart = Date.now();
    waMarkView(next);
    if (currentApp === "WhatsApp") refresh();
}

function waGroupRows() {
    const seen = new Set();
    let html = "";
    stories.forEach(s => {
        if (seen.has(s.owner)) return;
        seen.add(s.owner);
        const n = stories.filter(x => x.owner === s.owner).length;
        html += `<div class="wa-row" data-act="wa-story" data-pid="${s.pid}">${waRingHTML(s.owner, s.name)}
            <div class="wa-mid"><b>${esc(s.name)}</b><span>${esc(s.time)}${n > 1 ? " • " + n + " status" : ""}</span></div></div>`;
    });
    return html;
}

function waStoryViewHTML() {
    const cur = waStoryOf(wa.story);
    const mine = !!cur.own;
    const name = mine ? "Status Anda" : cur.name;
    const pay = waStoryPayload(cur);
    const grp = waGroupOf(cur);
    const idx = grp.indexOf(cur);
    const pct = Math.min(100, Math.max(0, (Date.now() - (wa.viewStart || 0)) / WA_VIEW_MS * 100));
    const segs = grp.map((_, k) => {
        const w = k < idx ? 100 : (k === idx ? pct : 0);
        return `<span class="wa-seg"><i${k === idx ? ' id="waProgFill"' : ""} style="width:${w}%"></i></span>`;
    }).join("");
    let media;
    if (!pay) media = `<div class="wa-v-body" data-act="wa-story-close" style="background:${cur.bg || "#000"}"><i class="wa-v-load">Memuat...</i></div>`;
    else if (pay.type === "img") media = `<div class="wa-v-body wa-v-blk" data-act="wa-story-close"><img src="${pay.img}" alt=""></div>`;
    else media = `<div class="wa-v-body" data-act="wa-story-close" style="background:${pay.bg}"><p class="wa-v-txt">${esc(pay.text)}</p></div>`;
    const taps = `<div class="wa-tap wa-tap-l" data-act="wa-st-prev"></div><div class="wa-tap wa-tap-r" data-act="wa-st-next"></div>`;
    const capText = waCapText(cur);
    const cap = capText ? `<div class="wa-v-cap">${esc(capText)}</div>` : "";
    const top = `<div class="wa-v-prog">${segs}</div>
        <div class="wa-v-top"><span class="ibtn" data-act="wa-story-close">${svg("back")}</span>${waAv(mine ? me.num : cur.num, mine ? (me.name || "Saya") : cur.name, "wa-v-av")}
        <div class="wa-cname"><b>${esc(name)}</b><small>${esc(cur.time || "")}</small></div></div>`;
    const bot = mine
        ? `<div class="wa-v-bot"><button class="wa-v-eye" data-act="wa-mviewers">${svg("eye")}<span>${cur.viewers || 0}</span></button><button class="wa-v-del" data-act="wa-mdel">${svg("trash")}</button></div>`
        : `<div class="wa-v-bot wa-v-replybar"><input id="waReply" placeholder="Balas" data-enter="wa-sreply"><button class="wa-v-send" data-act="wa-sreply">${svg("send")}</button><button class="wa-v-heart ${cur.liked ? "on" : ""}" data-act="wa-slike">${svg("heart")}</button></div>`;
    return `<div class="app wa-viewer${mine ? "" : " wa-rep"}">${media}${taps}${cap}${top}${bot}</div>`;
}

function waPhotoViewHTML() {
    return `<div class="app wa-viewer wa-pv">
        <div class="wa-pv-img"><img src="${wa.photo}" alt=""></div>
        <div class="wa-pv-top"><span class="wa-cbtnc" data-act="wa-photo-close">${svg("x")}</span></div>
        <div class="wa-pv-bot"><button class="wa-pv-save" data-act="wa-photo-save">${svg("download")}<span>Simpan ke Galeri</span></button></div>
    </div>`;
}

APPS.WhatsApp = {
    title: "WhatsApp",
    render() {
        if (wa.avbig) return waAvViewHTML();
        if (wa.photo) return waPhotoViewHTML();
        if (wa.story !== null && waStoryOf(wa.story)) return waStoryViewHTML();
        if (wa.view === "pick") return waPickHTML();
        if (wa.view === "composer") return waComposerHTML();
        if (wa.view === "mylist") return waMyListHTML();
        if (wa.view === "newgroup") return waNewGroupHTML();
        if (wa.view === "blocked") return waBlockedHTML();
        if (wa.view === "ginfo" && wa.gid) return waGroupInfoHTML();
        if (wa.view === "editc" && wa.chat) return waEditHTML();
        if (wa.view === "bio") return waBioHTML();
        if (wa.view === "avedit") return waAvEditHTML();
        if (wa.view === "avprev") return waAvPrevHTML();
        if (wa.view === "profile" && wa.chat) return waProfileHTML();
        if (wa.gid) return waGroupChatHTML();
        if (wa.chat) return waChatHTML();
        return waTabHTML();
    },
    after() { const m = $("waMsgs"); if (m) m.scrollTop = m.scrollHeight; },
    act(a, el) {
        switch (a) {
            case "wa-attach": wa.attachFor = el.dataset.for; wa.view = "pick"; break;
            case "wa-pickimg": {
                const p = photos[Number(el.dataset.i)];
                if (!p) break;
                if (wa.gid) {
                    const g = waGroups.find(x => x.id === wa.gid);
                    if (g) {
                        g.msgs.push({ me: true, from: me.name || "Anda", t: "", img: p.src, tm: nowHM(), st: "sent" });
                        waDeliverLater(g.msgs[g.msgs.length - 1], g.members.some(m => waIsOnline(m.num)));
                        waSaveAll();
                    }
                } else {
                    const c = chats.find(x => x.id === wa.chat);
                    if (c) {
                        if (waIsBlocked(c.num)) { toast("Kontak ini diblokir"); break; }
                        const msg = { me: true, t: "", img: p.src, tm: nowHM(), st: "sent" };
                        c.msgs.push(msg);
                        waDeliverLater(msg, waIsOnline(c.num));
                        const num = c.num;
                        waPhotoB64(p.src).then(b64 => {
                            if (!b64) { toast("Foto tidak bisa dikirim"); return; }
                            waUpload(b64, 0, mid => emit("phone:waSendMedia", num, mid, 0, 0));
                        });
                    }
                }
                wa.view = null;
                toast("Foto terkirim");
                break;
            }
            case "wa-mystatus": wa.view = "mylist"; wa.mopt = null; break;
            case "wa-mnew": Object.assign(waCompose, { mode: "img", pick: -1, text: "", bg: WA_BGS[0] }); wa.story = null; wa.view = "composer"; break;
            case "wa-cmode": waCompose.mode = el.dataset.m; break;
            case "wa-cpick": waCompose.pick = Number(el.dataset.i); break;
            case "wa-cbg": waCompose.bg = el.dataset.c; break;
            case "wa-cpost": {
                const pid = waCompose.editPid;
                const edit = pid != null;
                if (waCompose.mode === "text") {
                    const t = waCompose.text.trim();
                    if (!t) { toast("Tulis status dulu"); break; }
                    const bgIdx = Math.max(0, WA_BGS.indexOf(waCompose.bg));
                    if (edit) waUpload(t, 1, m => { emit("phone:waStatusEdit", pid, m, 0); emit("phone:waStatusList"); });
                    else waUpload(t, 1, m => waPostStatus(m, 0, bgIdx, 0));
                } else {
                    const cap = (waCompose.cap || "").trim();
                    const withCap = done => { if (!cap) done(0); else waUpload(cap, 1, m => done(m)); };
                    if (edit) {
                        withCap(capMid => { emit("phone:waStatusEdit", pid, capMid, 1); emit("phone:waStatusList"); });
                    } else {
                        const p = photos[waCompose.pick];
                        if (!p) { toast("Pilih foto dulu"); break; }
                        toast("Mengunggah status...");
                        waPhotoB64(p.src).then(b64 => {
                            if (!b64) { toast("Foto tidak bisa dibagikan"); return; }
                            waUpload(b64, 1, m => withCap(capMid => waPostStatus(m, 1, 0, capMid)));
                        });
                    }
                }
                waCompose.editPid = null;
                wa.view = edit ? "mylist" : null;
                wa.tab = "status";
                wa.story = null;
                toast(edit ? "Perubahan disimpan" : "Status dibagikan");
                break;
            }
            case "wa-newtext": Object.assign(waCompose, { mode: "text", pick: -1, text: "", bg: WA_BGS[0], cap: "", editPid: null, editImg: null }); wa.story = null; wa.view = "composer"; break;
            case "wa-newphoto": Object.assign(waCompose, { mode: "img", pick: -1, text: "", cap: "", editPid: null, editImg: null }); wa.story = null; wa.view = "composer"; break;
            case "wa-cbgnext": waCompose.bg = WA_BGS[(Math.max(0, WA_BGS.indexOf(waCompose.bg)) + 1) % WA_BGS.length]; break;
            case "wa-cunpick": waCompose.pick = -1; break;
            case "wa-medit": {
                const p = waMyPosts[wa.mopt];
                wa.mopt = null;
                if (!p) break;
                const pay = waStoryPayload(p);
                if (!pay) { toast("Memuat status, coba lagi"); break; }
                if (p.type === "text") {
                    Object.assign(waCompose, { mode: "text", text: pay.text, bg: p.bg, pick: -1, cap: "", editPid: p.pid, editImg: null });
                } else {
                    if (p.cap && !waCapText(p)) { toast("Memuat keterangan, coba lagi"); break; }
                    Object.assign(waCompose, { mode: "img", text: "", pick: -1, cap: waCapText(p), editPid: p.pid, editImg: pay.img });
                }
                wa.view = "composer";
                break;
            }
            case "wa-mpdel": {
                const p = waMyPosts[wa.mopt];
                wa.mopt = null;
                if (!p) break;
                emit("phone:waStatusDelete", p.pid);
                waMyPosts.splice(waMyPosts.indexOf(p), 1);
                toast("Status dihapus");
                break;
            }
            case "wa-mopts": wa.mopt = Number(el.dataset.i); break;
            case "wa-mview": waOpenStory(Number(el.dataset.pid)); break;
            case "wa-mdel": {
                const p = waStoryOf(wa.story);
                wa.story = null;
                if (!p) break;
                emit("phone:waStatusDelete", p.pid);
                waMyPosts.splice(waMyPosts.indexOf(p), 1);
                toast("Status dihapus");
                break;
            }
            case "wa-mviewers": {
                const p = waStoryOf(wa.story);
                toast(p && p.viewers ? `Dilihat oleh ${p.viewers} orang` : "Belum ada yang melihat status ini");
                break;
            }
            case "wa-mlike": break;
            case "wa-slike": {
                const s = waStoryOf(wa.story);
                if (!s || s.own) break;
                s.liked = !s.liked;
                s.likes = Math.max(0, (s.likes || 0) + (s.liked ? 1 : -1));
                emit("phone:waLike", s.owner, s.pid, s.liked ? 1 : 0);
                break;
            }
            case "wa-sreply": {
                const inp = $("waReply");
                const text = (inp ? inp.value : "").trim();
                const s = waStoryOf(wa.story);
                if (!text || !s) break;
                let c = chats.find(x => waDigits(x.num) === s.num);
                if (!c) {
                    c = { id: "c" + Date.now(), name: s.name, num: fmtNum(s.num), unread: 0, msgs: [] };
                    chats.unshift(c);
                }
                if (waIsBlocked(c.num)) { toast("Kontak ini diblokir"); break; }
                const msg = { me: true, kind: "balas", t: text, pid: s.pid, tm: nowHM(), st: "sent" };
                c.msgs.push(msg);
                waDeliverLater(msg, waIsOnline(c.num));
                if (inp) inp.value = "";
                const num = c.num;
                waUpload(text, 0, mid => emit("phone:waSendMedia", num, mid, 1, s.pid));
                toast("Balasan terkirim ke chat");
                break;
            }
            case "wa-tab":
                Object.assign(wa, { tab: el.dataset.t, chat: null, gid: null, view: null, menu: false });
                if (el.dataset.t === "status" || el.dataset.t === "chats") emit("phone:waStatusList");
                if (el.dataset.t === "settings") emit("phone:waBioReq", waDigits(me.num));
                break;
            case "wa-open": {
                const c = chats.find(x => x.id === el.dataset.id);
                if (c) { c.unread = 0; emit("phone:waRead", waDigits(c.num)); Object.assign(wa, { chat: c.id, gid: null, view: null, menu: false }); }
                break;
            }
            case "wa-gopen": {
                const g = waGroups.find(x => x.id === el.dataset.id);
                if (g) Object.assign(wa, { gid: g.id, chat: null, view: null, menu: false });
                break;
            }
            case "wa-back": waBack(); break;
            case "wa-send": {
                const inp = $("waInput");
                const text = (inp ? inp.value : "").trim();
                const c = chats.find(x => x.id === wa.chat);
                if (!text || !c) return;
                if (waIsBlocked(c.num)) { toast("Kontak ini diblokir"); return; }
                c.msgs.push({ me: true, t: text, tm: nowHM(), st: "sent" });
                waDeliverLater(c.msgs[c.msgs.length - 1], waIsOnline(c.num));
                if (inp) inp.value = "";
                emit("phone:sendMessage", c.num, text);
                refresh();
                $("waInput") && $("waInput").focus();
                return;
            }
            case "wa-gsend": {
                const inp = $("waInput");
                const text = (inp ? inp.value : "").trim();
                const g = waGroups.find(x => x.id === wa.gid);
                if (!text || !g) return;
                g.msgs.push({ me: true, from: me.name || "Anda", t: text, tm: nowHM(), st: "sent" });
                waDeliverLater(g.msgs[g.msgs.length - 1], g.members.some(m => waIsOnline(m.num)));
                waSaveAll();
                if (inp) inp.value = "";
                refresh();
                $("waInput") && $("waInput").focus();
                return;
            }
            case "wa-newgroup": Object.assign(wa, { view: "newgroup", sel: [], menu: false }); break;
            case "wa-pick": {
                const d = el.dataset.n;
                wa.sel = wa.sel.includes(d) ? wa.sel.filter(x => x !== d) : [...wa.sel, d];
                break;
            }
            case "wa-gcreate": waCreateGroup(); return;
            case "wa-ginfo": Object.assign(wa, { view: "ginfo", menu: false, mem: null }); break;
            case "wa-member": wa.mem = el.dataset.n; break;
            case "wa-mem-close": wa.mem = null; break;
            case "wa-mkadm": {
                const g = waGroups.find(x => x.id === wa.gid);
                if (g) { g.admins = [...(g.admins || []), el.dataset.n]; waSaveAll(); toast("Dijadikan admin"); }
                wa.mem = null; break;
            }
            case "wa-mrmadm": {
                const g = waGroups.find(x => x.id === wa.gid);
                if (g) { g.admins = (g.admins || []).filter(x => x !== el.dataset.n); waSaveAll(); toast("Bukan admin lagi"); }
                wa.mem = null; break;
            }
            case "wa-mkick": {
                const g = waGroups.find(x => x.id === wa.gid);
                if (g) {
                    const m = g.members.find(x => waDigits(x.num) === el.dataset.n);
                    g.members = g.members.filter(x => waDigits(x.num) !== el.dataset.n);
                    g.admins = (g.admins || []).filter(x => x !== el.dataset.n);
                    waSaveAll();
                    toast((m ? m.name : "Anggota") + " dikeluarkan dari grup");
                }
                wa.mem = null; break;
            }
            case "wa-editc": Object.assign(wa, { view: "editc", menu: false }); break;
            case "wa-esave": {
                const c = chats.find(x => x.id === wa.chat);
                if (!c) break;
                const name = ($("waEName") ? $("waEName").value : "").trim();
                const d = waDigits($("waENum") ? $("waENum").value : "");
                if (!name || d.length < 3) { toast("Nama dan nomor wajib diisi"); break; }
                const old = phFindName(c.num);
                if (old) emit("phone:contactDelete", old);
                emit("phone:contactSave", name, d);
                c.name = name; c.num = fmtNum(d);
                wa.view = "profile";
                toast("Kontak disimpan");
                break;
            }
            case "wa-gleave": waLeaveGroup(); return;
            case "wa-menu": wa.menu = !wa.menu; break;
            case "wa-cf": wa.cfilter = el.dataset.f; break;
            case "wa-newcall": ct.view = "list"; ct.sel = null; openApp("Contacts"); return;
            case "wa-menu-close": wa.menu = false; wa.mopt = null; break;
            case "wa-profile": {
                Object.assign(wa, { view: "profile", menu: false });
                const pc = chats.find(x => x.id === wa.chat);
                if (pc) emit("phone:waBioReq", waDigits(pc.num));
                break;
            }
            case "wa-msgp": wa.view = null; break;
            case "wa-addc": {
                const c = chats.find(x => x.id === wa.chat);
                if (!c) return;
                ct.view = "add"; ct.sel = null; ct.pre = fmtNum(waDigits(c.num));
                wa.menu = false;
                openApp("Contacts");
                return;
            }
            case "wa-block": {
                const c = chats.find(x => x.id === wa.chat);
                if (c) waToggleBlock(c.num);
                wa.menu = false;
                break;
            }
            case "wa-unblock": {
                const c = chats.find(x => x.id === wa.chat);
                if (c) { waBlocked = waBlocked.filter(x => x !== waDigits(c.num)); waSaveAll(); toast("Blokir dibuka"); }
                break;
            }
            case "wa-unblock-n": waBlocked = waBlocked.filter(x => x !== el.dataset.n); waSaveAll(); toast("Blokir dibuka"); break;
            case "wa-blist": wa.view = "blocked"; break;
            case "wa-clear": {
                const c = chats.find(x => x.id === wa.chat);
                if (c) { c.msgs = []; c.unread = 0; }
                wa.menu = false;
                toast("Chat dihapus");
                break;
            }
            case "wa-story": waOpenStory(Number(el.dataset.pid)); break;
            case "wa-st-next": waStoryStep(1); break;
            case "wa-st-prev": waStoryStep(-1); break;
            case "wa-rstatus": {
                const pid = Number(el.dataset.pid);
                if (!pid) break;
                waOpenStory(pid);
                break;
            }
            case "wa-photo": wa.photo = waPhotoSrc[el.dataset.pk] || null; break;
            case "wa-photo-close": wa.photo = null; break;
            case "wa-photo-save":
                if (wa.photo) { addPhoto(wa.photo); toast("Tersimpan di Galeri"); }
                break;
            case "wa-story-close": waCloseStory(); break;
            case "wa-mystatus": toast("Status dibagikan"); break;
            case "wa-notif": wa.notif = !wa.notif; break;
            case "wa-toast": toast(el.dataset.m); return;
            case "wa-ringopen": {
                const its = stories.filter(x => x.owner === el.dataset.owner);
                const pick = its.find(x => !x.viewed) || its[0];
                if (pick) waOpenStory(pick.pid);
                break;
            }
            case "wa-avview": wa.avbig = el.dataset.n || null; break;
            case "wa-avclose": wa.avbig = null; break;
            case "wa-avedit": wa.view = "avedit"; wa.menu = false; break;
            case "wa-avsel": wa.avSel = Number(el.dataset.i); wa.view = "avprev"; break;
            case "wa-avsave": {
                const pic = photos[wa.avSel];
                if (!pic) { wa.view = "avedit"; break; }
                waAvSetFrom(pic.src);
                wa.view = null;
                break;
            }
            case "wa-avdel": waAvClear(); wa.view = null; break;
            case "wa-bioedit": wa.view = "bio"; wa.menu = false; break;
            case "wa-biosave": {
                const inp = $("waBioIn");
                const t = inp ? inp.value.trim().slice(0, 32) : "";
                emit("phone:waBioSet", t);
                waBioMap[waDigits(me.num)] = t;
                wa.view = null;
                toast("Bio disimpan");
                break;
            }
            case "wa-edit": wa.edit = !wa.edit; break;
            case "wa-chatdel": {
                const c = chats.find(x => x.id === el.dataset.id);
                if (!c) break;
                chats.splice(chats.indexOf(c), 1);
                if (wa.chat === c.id) wa.chat = null;
                emit("phone:waChatDelete", waDigits(c.num));
                toast("Chat dihapus");
                break;
            }
            case "wa-new": ct.view = "list"; ct.sel = null; openApp("Contacts"); return;
            case "call": phCallFrom(el.dataset.num, "WhatsApp"); return;
        }
        refresh();
    },
    input(k, el) {
        if (k === "wa-q") { wa.q = el.value; refresh(); }
        if (k === "wa-ctext") waCompose.text = el.value;
        if (k === "wa-cap") waCompose.cap = el.value;
    }
};

const ph = { tab: "keypad", num: "", call: null, origin: null };
const KEYS = [["1", ""], ["2", "ABC"], ["3", "DEF"], ["4", "GHI"], ["5", "JKL"], ["6", "MNO"], ["7", "PQRS"], ["8", "TUV"], ["9", "WXYZ"], ["*", ""], ["0", "+"], ["#", ""]];

function phFindName(num) {
    const d = String(num || "").replace(/\D/g, "");
    const c = contacts.find(x => x.num.replace(/\D/g, "") === d);
    return c ? c.name : "";
}
function phKeypadHTML() {
    const name = phFindName(ph.num);
    return `<div class="app ph">
        <div class="app-scroll" style="padding-bottom:0">
            <div class="ph-display">${esc(fmtNum(ph.num)) || "&nbsp;"}</div>
            <div class="ph-name">${esc(name)}</div>
            <div class="keys">${KEYS.map(([k, l]) => `<button class="key" data-act="ph-key" data-k="${k}"><b>${k}</b>${l ? `<small>${l}</small>` : ""}</button>`).join("")}</div>
            <div class="ph-row">
                <span style="width:calc(var(--su)*12)"></span>
                <button class="callbtn" data-act="ph-call">${svg("phone")}</button>
                <button class="ph-del" data-act="ph-del" aria-label="Hapus">⌫</button>
            </div>
        </div>
        <nav class="tabbar" style="background:#000">
            <button data-act="ph-tab" data-t="keypad" style="opacity:1;color:${ph.tab === "keypad" ? "#0a84ff" : "#8e8e93"}">${svg("sliders")}<span>Keypad</span></button>
            <button data-act="ph-tab" data-t="recents" style="opacity:1;color:${ph.tab === "recents" ? "#0a84ff" : "#8e8e93"}">${svg("list")}<span>Riwayat</span></button>
        </nav>
    </div>`;
}
function phRecentsHTML() {
    const rows = callLog.map(c => `<div class="row" data-act="ph-redial" data-num="${esc(c.num)}">
        <div class="grow"><div style="font-size:calc(var(--su)*3.6);${c.type === "miss" ? "color:#ff453a" : ""}">${esc(c.name)}</div>
        <div class="sub">${c.type === "out" ? "Keluar" : c.type === "miss" ? "Tak terjawab" : "Masuk"} · ${esc(c.t)}</div></div>
        <span class="ibtn" style="color:#0a84ff">${svg("phone")}</span></div>`).join("");
    return `<div class="app ph">
        <div class="bigtitle"><span>Riwayat</span></div>
        <div class="app-scroll">${rows || '<div class="empty">Belum ada riwayat panggilan.</div>'}</div>
        <nav class="tabbar" style="background:#000">
            <button data-act="ph-tab" data-t="keypad" style="opacity:1;color:#8e8e93">${svg("sliders")}<span>Keypad</span></button>
            <button data-act="ph-tab" data-t="recents" style="opacity:1;color:#0a84ff">${svg("list")}<span>Riwayat</span></button>
        </nav>
    </div>`;
}
function phCallHTML() {
    const c = ph.call;
    const conn = c.status === "connected";
    return `<div class="app ph ph-call-screen">
        <div class="pc-top">
            <small>${esc(phStatusText(c))}</small>
            <b>${esc(c.name)}</b>
            <span>${esc(c.num)}</span>
            <em id="pcTime">${conn ? mmss((Date.now() - c.start) / 1000) : ""}</em>
        </div>
        <div style="padding-bottom:calc(var(--su)*8)"><button class="callbtn end" data-act="ph-end">${svg("x")}</button></div>
    </div>`;
}
const PH_GHOST_MS = 30000;
const PH_PENDING_MS = 4000;

function phCall(num) {
    const digits = String(num || "").replace(/\D/g, "");
    if (digits.length < 3) { toast("Masukkan nomor telepon"); return; }
    const shown = fmtNum(digits);
    const name = phFindName(digits) || shown;
    const known = waPresence[digits];

    if (known && !known.online) {
        const call = { num: shown, name, status: "dialing", start: 0, ghost: true };
        ph.call = call;
        if (currentApp !== "Phone") openApp("Phone");
        else refresh();
        setTimeout(() => {
            if (ph.call === call) {
                toast("Tidak dijawab");
                phCallEnded();
            }
        }, PH_GHOST_MS);
        return;
    }

    const call = { num: shown, name, status: "dialing", start: 0, pending: true };
    ph.call = call;
    emit("phone:call", shown);
    if (currentApp !== "Phone") openApp("Phone");
    else refresh();
    setTimeout(() => {
        if (ph.call === call && call.pending) phCallEnded();
    }, PH_PENDING_MS);
}
function phCallNum(num) {
    ph.num = String(num || "").replace(/\D/g, "");
    phCall(num);
}
function waLogCall(type, c, dur) {
    const now = Math.floor(Date.now() / 1000);
    callLog.unshift({ name: c.name || c.num, num: c.num, type, t: hhmm(now), stamp: now, dur: dur || 0 });
    if (callLog.length > 100) callLog.length = 100;
}
function waCallDay(stamp) {
    if (!stamp) return "";
    const d = new Date(Number(stamp) * 1000);
    const today = new Date();
    const yest = new Date(); yest.setDate(today.getDate() - 1);
    if (d.toDateString() === today.toDateString()) return "Hari ini";
    if (d.toDateString() === yest.toDateString()) return "Kemarin";
    return pad2(d.getDate()) + "/" + pad2(d.getMonth() + 1) + "/" + d.getFullYear();
}

function phCallFrom(num, from) {
    const digits = String(num || "").replace(/\D/g, "");
    ph.origin = digits.length >= 3 && from !== "Phone" ? from : null;
    phCallNum(num);
    if (currentApp !== "Phone") openApp("Phone");
}
function phCallEnded() {
    const ended = ph.call;
    if (ended) {
        const dur = ended.status === "connected" && ended.start ? Math.round((Date.now() - ended.start) / 1000) : 0;
        waLogCall(ended.incoming ? (dur ? "in" : "miss") : "out", ended, dur);
    }
    ph.call = null;
    const back = ph.origin;
    ph.origin = null;
    if (back && currentApp === "Phone") openApp(back);
    else if (currentApp === "Phone") refresh();
}
function phStatusText(c) {
    if (c.status === "connected") return "Tersambung";
    return waIsOnline(c.num) ? "Berdering..." : "Memanggil...";
}
function phEnd() {
    if (ph.call && !ph.call.ghost) emit("phone:endCall", ph.call.num);
    phCallEnded();
}

APPS.Phone = {
    title: "Telepon",
    render() { return ph.call ? phCallHTML() : (ph.tab === "keypad" ? phKeypadHTML() : phRecentsHTML()); },
    act(a, el) {
        switch (a) {
            case "ph-key": if (ph.num.length < 20) ph.num += el.dataset.k; break;
            case "ph-del": ph.num = ph.num.slice(0, -1); break;
            case "ph-call": ph.origin = null; phCall(ph.num); return;
            case "ph-end": phEnd(); return;
            case "ph-redial": phCallNum(el.dataset.num); return;
            case "ph-tab": ph.tab = el.dataset.t; break;
        }
        refresh();
    }
};

const ct = { view: "list", q: "", sel: null, pre: "" };
function ctFind(name) { return contacts.find(c => c.name === name); }

function ctListHTML() {
    const q = ct.q.toLowerCase();
    const list = contacts
        .filter(c => !q || c.name.toLowerCase().includes(q) || c.num.includes(q))
        .sort((a, b) => a.name.localeCompare(b.name));
    let last = "", rows = "";
    list.forEach(c => {
        const L = (c.name[0] || "#").toUpperCase();
        if (L !== last) { rows += `<div class="ct-letter">${esc(L)}</div>`; last = L; }
        rows += `<div class="ct-row" data-act="ct-open" data-n="${esc(c.name)}">${av(c.name)}<span>${esc(c.name)}</span></div>`;
    });
    return `<div class="app light">
        <div class="bigtitle"><span>Kontak</span><button class="ibtn blue" data-act="ct-add">${svg("plus")}</button></div>
        <div class="search-field">${svg("search")}<input id="ctQ" data-in="ct-q" placeholder="Cari" value="${esc(ct.q)}"></div>
        <div class="app-scroll" style="background:#fff">${rows || '<div class="empty">Belum ada kontak tersimpan.</div>'}</div>
        <div class="ct-count">${contacts.length} kontak</div>
    </div>`;
}
function ctDetailHTML() {
    const c = ctFind(ct.sel);
    if (!c) { ct.view = "list"; return ctListHTML(); }
    return `<div class="app light">
        <div class="nav"><span class="blue" data-act="ct-back" style="display:flex;align-items:center;cursor:pointer">${svg("back")}Kontak</span></div>
        <div class="app-scroll">
            <div class="ct-detail">${av(c.name, "big")}<h2>${esc(c.name)}</h2><p>${esc(c.num)}</p></div>
            <div class="ct-actions">
                <button data-act="ct-msg"><span class="circ">${svg("chat")}</span>Pesan</button>
                <button data-act="ct-call"><span class="circ">${svg("phone")}</span>Telepon</button>
            </div>
            <div class="grp"><div class="row" data-act="ct-del" style="justify-content:center;color:#ff3b30">Hapus kontak</div></div>
        </div>
    </div>`;
}
function ctAddHTML() {
    return `<div class="app light">
        <div class="nav"><span class="blue" data-act="ct-back" style="cursor:pointer">Batal</span><span style="font-weight:700">Kontak Baru</span><span class="blue" data-act="ct-save" style="cursor:pointer;font-weight:700">Simpan</span></div>
        <div class="form-inline"><input id="ctName" class="field-in" placeholder="Nama"><input id="ctNum" class="field-in" placeholder="Nomor telepon" inputmode="numeric" value="${esc(ct.pre || "")}"></div>
    </div>`;
}
APPS.Contacts = {
    title: "Kontak",
    render() { return ct.view === "add" ? ctAddHTML() : ct.view === "detail" ? ctDetailHTML() : ctListHTML(); },
    act(a, el) {
        switch (a) {
            case "ct-open": ct.view = "detail"; ct.sel = el.dataset.n; break;
            case "ct-back": ct.view = "list"; ct.sel = null; ct.pre = ""; break;
            case "ct-add": ct.view = "add"; break;
            case "ct-save": {
                const name = ($("ctName").value || "").trim();
                const num = fmtNum(($("ctNum").value || "").replace(/\D/g, ""));
                if (!name || num.replace(/\D/g, "").length < 3) { toast("Nama dan nomor wajib diisi"); return; }
                emit("phone:contactSave", name, num.replace(/\D/g, ""));
                ct.view = "list";
                ct.pre = ""; toast("Menyimpan kontak...");
                break;
            }
            case "ct-msg": {
                const c = ctFind(ct.sel);
                if (!c) return;
                let chat = chats.find(x => x.num === c.num);
                if (!chat) { chat = { id: "c" + Date.now(), name: c.name, num: c.num, unread: 0, msgs: [] }; chats.unshift(chat); }
                Object.assign(wa, { tab: "chats", chat: chat.id, gid: null, view: null, menu: false });
                openApp("WhatsApp");
                return;
            }
            case "ct-call": { const c = ctFind(ct.sel); if (c) phCallFrom(c.num, "Contacts"); return; }
            case "ct-del": emit("phone:contactDelete", ct.sel); ct.view = "list"; ct.sel = null; toast("Kontak dihapus"); break;
        }
        refresh();
    },
    input(k, el) { if (k === "ct-q") { ct.q = el.value; refresh(); } }
};

const cam = { zoom: 1 };

function camHTML() {
    const last = photos[0];
    const z = cam.zoom || 1;
    const zb = (n) => `<button class="cam-z${z === n ? " on" : ""}" data-lv="${n}" data-act="cam-z${n}" disabled>${n === 0 ? "0.3" : n}x</button>`;
    return `<div class="app cam-app">
        <canvas class="cam-preview" id="camPreview" width="240" height="481"></canvas>
        <div class="cam-shade-top"></div>
        <div class="cam-shade-bottom"></div>
        <button class="cam-back" data-act="cam-back" aria-label="Kembali">
            <svg viewBox="0 0 24 24" width="22" height="22"><path d="M15 5l-7 7 7 7" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"/></svg>
        </button>
        <div class="cam-top"><span class="cam-title">Kamera</span></div>
        <div class="cam-msg" id="camMsg"></div>
        <div class="cam-zoom" id="camZoomRow">${zb(0)}${zb(1)}${zb(2)}${zb(3)}</div>
        <div class="cam-bar">
            <button class="cam-thumb" id="camThumb" data-act="cam-gallery">${last ? `<img src="${last.src}" alt="">` : ""}</button>
            <button class="cam-shutter" id="camShutter" aria-label="Ambil foto" disabled><i></i></button>
            <button class="cam-flip" id="camFlip" aria-label="Ganti kamera depan/belakang" disabled>
                <svg viewBox="0 0 24 24" width="22" height="22"><path d="M4 4v6h6M20 20v-6h-6M5.5 15A8 8 0 0 0 19 17M18.5 9A8 8 0 0 0 5 7" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/></svg>
            </button>
        </div>
    </div>`;
}
function addPhoto(src) {
    photos.unshift({ id: Date.now(), src, t: nowHM() });
    photos = photos.slice(0, 24);
    save("mp_photos", photos);
}
APPS.Camera = {
    title: "Kamera",
    init() { cam.zoom = 1; },
    render() { return camHTML(); },
    act(a) {
        if (a === "cam-back") closeApp();
        else if (a === "cam-gallery") openApp("Gallery");
    }
};

const gl = { idx: -1, pick: false };
APPS.Gallery = {
    title: "Foto",
    render() {
        if (gl.idx >= 0 && photos[gl.idx]) {
            const p = photos[gl.idx];
            return `<div class="app">
                <div class="nav"><span class="blue" data-act="gl-close" style="display:flex;align-items:center;cursor:pointer">${svg("back")}Foto</span><span class="grey" style="font-size:calc(var(--su)*3.2)">${esc(p.t)}</span></div>
                <div style="flex:1;min-height:0;display:flex;align-items:center;justify-content:center;padding:calc(var(--su)*2)">
                    <img src="${p.src}" alt="" style="max-width:100%;max-height:100%;object-fit:contain;border-radius:calc(var(--su)*1.5)">
                </div>
                <div class="gl-bar">
                    <button class="ibtn" data-act="gl-nav" data-d="1" style="color:#0a84ff">${svg("back")}</button>
                    <button class="ibtn" data-act="gl-wp" style="color:#0a84ff" aria-label="Jadikan wallpaper">${svg("palette")}</button>
                    <button class="ibtn" data-act="gl-send" style="color:#0a84ff">${svg("share")}</button>
                    <button class="ibtn" data-act="gl-del" style="color:#ff453a">${svg("trash")}</button>
                    <button class="ibtn" data-act="gl-nav" data-d="-1" style="color:#0a84ff">${svg("chev")}</button>
                </div>
            </div>`;
        }
        const body = photos.length
            ? `<div class="gl-grid">${photos.map((p, i) => `<img src="${p.src}" data-act="gl-open" data-i="${i}" alt="">`).join("")}</div>`
            : `<div class="empty">Belum ada foto.<br>Ambil foto dengan aplikasi Kamera.</div>`;
        const top = gl.pick
            ? `<div class="nav"><span class="blue" data-act="gl-cancel" style="display:flex;align-items:center;cursor:pointer">${svg("back")}Batal</span></div>
               <div class="bigtitle" style="padding-top:0"><span>Pilih wallpaper</span></div>`
            : `<div class="bigtitle"><span>Foto</span></div>`;
        return `<div class="app light">${top}<div class="app-scroll">${body}</div></div>`;
    },
    act(a, el) {
        switch (a) {
            case "gl-open": {
                const i = Number(el.dataset.i);
                if (gl.pick) {
                    if (photos[i]) { wpSet(photos[i].src); toast("Wallpaper diganti"); }
                    gl.pick = false;
                    openApp("Settings");
                    return;
                }
                gl.idx = i;
                break;
            }
            case "gl-cancel": gl.pick = false; openApp("Settings"); return;
            case "gl-close": gl.idx = -1; break;
            case "gl-nav": gl.idx = Math.min(photos.length - 1, Math.max(0, gl.idx - Number(el.dataset.d))); break;
            case "gl-wp": if (photos[gl.idx]) { wpSet(photos[gl.idx].src); toast("Wallpaper diganti"); } gl.idx = -1; break;
            case "gl-del": photos.splice(gl.idx, 1); save("mp_photos", photos); gl.idx = -1; toast("Foto dihapus"); break;
            case "gl-send": openApp("AirDrop"); toast("Pilih perangkat untuk mengirim foto"); return;
        }
        refresh();
    }
};

const stg = { view: "main", air: false, bright: 100, vol: 70 };
const stgSw = k => `<span class="switch ${stg[k] ? "on" : ""}" data-act="stg-tog" data-k="${k}"></span>`;
const stgIco = (name, color) => `<span style="width:calc(var(--su)*6.6);height:calc(var(--su)*6.6);border-radius:calc(var(--su)*1.6);background:${color};display:flex;align-items:center;justify-content:center;color:#fff;flex-shrink:0">${svg(name)}</span>`;
const stgChev = svg("chev", "chev");

function stgNav(title, inner) {
    return `<div class="app light"><div class="nav"><span class="blue" data-act="stg-back" style="display:flex;align-items:center;cursor:pointer">${svg("back")}Pengaturan</span></div>
        <div class="bigtitle" style="padding-top:0"><span>${title}</span></div>
        <div class="app-scroll">${inner}</div></div>`;
}
APPS.Settings = {
    title: "Pengaturan",
    render() {
        if (stg.view === "display") {
            return stgNav("Layar & Kecerahan", `<div class="grp" style="padding:calc(var(--su)*3.5)">
                <div style="font-size:calc(var(--su)*3.4)">Kecerahan</div>
                <input type="range" min="40" max="100" value="${stg.bright}" class="set-slider" data-in="stg-bright">
                </div><div class="set-pv" style="filter:brightness(${stg.bright / 100})">Pratinjau teks. Layar akan menyesuaikan kecerahan.</div>`);
        }
        if (stg.view === "sound") {
            return stgNav("Suara", `<div class="grp" style="padding:calc(var(--su)*3.5)">
                <div style="font-size:calc(var(--su)*3.4)">Volume musik</div>
                <input type="range" min="0" max="100" value="${stg.vol}" class="set-slider" data-in="stg-vol">
                </div>`);
        }
        if (stg.view === "wallpaper") {
            return stgNav("Wallpaper", `<div class="grp" style="padding:calc(var(--su)*3)">
                    <img src="${esc(wpSrc())}" alt="" style="display:block;width:100%;max-height:calc(var(--su)*110);object-fit:cover;border-radius:calc(var(--su)*2)">
                </div>
                <div class="grp" style="margin-top:calc(var(--su)*4)">
                    <div class="row" data-act="stg-wp-pick">${stgIco("palette", "#30b0c7")}<div class="grow">Pilih foto dari Galeri</div>${stgChev}</div>
                    <div class="row" data-act="stg-wp-reset"><div class="grow" style="color:#ff3b30">Kembalikan ke default</div></div>
                </div>`);
        }
        if (stg.view === "about") {
            return stgNav("Tentang", `<div class="grp">
                <div class="row"><div class="grow">Nama perangkat</div><span class="val">Nexvorin Phone</span></div>
                <div class="row"><div class="grow">Versi</div><span class="val">2.1</span></div>
                <div class="row"><div class="grow">Nomor</div><span class="val">${esc(me.num)}</span></div>
            </div><div class="set-ver">Nexvorin Phone · Dibuat untuk roleplay Nexvorin</div>`);
        }
        return `<div class="app light"><div class="bigtitle"><span>Pengaturan</span></div><div class="app-scroll">
            <div class="grp">
                <div class="row">${stgIco("plane", "#ff9f0a")}<div class="grow">Mode Pesawat</div>${stgSw("air")}</div>
            </div>
            <div class="grp" style="margin-top:calc(var(--su)*4)">
                <div class="row" data-act="stg-go" data-v="display">${stgIco("sliders", "#8e8e93")}<div class="grow">Layar & Kecerahan</div>${stgChev}</div>
                <div class="row" data-act="stg-go" data-v="sound">${stgIco("bell", "#ff2d55")}<div class="grow">Suara & Volume</div>${stgChev}</div>
                <div class="row" data-act="stg-go" data-v="wallpaper">${stgIco("palette", "#30b0c7")}<div class="grow">Wallpaper</div><img class="wp-thumb" src="${esc(wpSrc())}" alt=""></div>
            </div>
            <div class="grp" style="margin-top:calc(var(--su)*4)">
                <div class="row" data-act="stg-go" data-v="about"><div class="grow">Tentang</div>${stgChev}</div>
            </div>
        </div></div>`;
    },
    act(a, el) {
        switch (a) {
            case "stg-go": stg.view = el.dataset.v; break;
            case "stg-back": stg.view = "main"; break;
            case "stg-tog": {
                if (el.dataset.k === "air") { stg.air = !stg.air; emit("phone:airplane", stg.air ? 1 : 0); applyAirUI(); }
                break;
            }
            case "stg-wp-pick": gl.pick = true; gl.idx = -1; openApp("Gallery"); return;
            case "stg-wp-reset": wpReset(); toast("Wallpaper dikembalikan ke default"); break;
        }
        refresh();
    },
    input(k, el) {
        if (k === "stg-bright") {
            stg.bright = Number(el.value);
            const s = $("screen");
            if (s) s.style.setProperty("--bright", (stg.bright / 100).toFixed(2));
            const pv = el.closest(".app") && el.closest(".app").querySelector(".set-pv");
            if (pv) pv.style.filter = "brightness(" + (stg.bright / 100) + ")";
        }
        if (k === "stg-vol") { stg.vol = Number(el.value); pVolume(stg.vol / 100); }
    }
};

const air = { on: false };
const AD_ORBIT_MAX = 6;
const AD_GLYPH = '<svg viewBox="0 0 60 60" aria-hidden="true"><g fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round"><path d="M23.64 36.36A9 9 0 1 1 36.36 36.36"/><path d="M19.39 40.61A15 15 0 1 1 40.61 40.61"/><path d="M15.15 44.85A21 21 0 1 1 44.85 44.85"/></g><circle cx="30" cy="30" r="3.6" fill="currentColor"/></svg>';

APPS.AirDrop = {
    title: "AirDrop",
    render() {
        const on = air.on;
        const orbit = on ? nearby.slice(0, AD_ORBIT_MAX) : [];
        const more = on ? nearby.slice(AD_ORBIT_MAX) : [];
        const n = orbit.length;
        const who = esc(me.name) || "Perangkat ini";

        const devs = orbit.map((d, i) => {
            const a = -Math.PI / 2 + (i * 2 * Math.PI) / n;
            const dx = (Math.cos(a) * 28).toFixed(2);
            const dy = (Math.sin(a) * 20).toFixed(2);
            return `<div class="ad-dev" style="--dx:${dx};--dy:${dy};--i:${i}" data-act="air-send" data-id="${d.id}" data-n="${esc(d.name)}" role="button" aria-label="Kirim ke ${esc(d.name)}"><span class="ad-av" style="background:${colorOf(d.name)}">${esc(initials(d.name))}</span><span class="ad-nm">${esc(d.name)}</span></div>`;
        }).join("");

        const status = !on
            ? ["AirDrop mati", "Pilih Semua Kontak agar perangkat ini bisa ditemukan."]
            : nearby.length
                ? ["Perangkat di sekitar", "Ketuk nama untuk mengirim."]
                : ["Mencari perangkat", "Pastikan pemain lain berada dekat dan AirDrop-nya aktif."];

        const moreList = more.length
            ? `<div class="sec-h">Lainnya di sekitar</div><div class="grp">${more.map(d => `<div class="row" data-act="air-send" data-id="${d.id}" data-n="${esc(d.name)}">${av(d.name)}<div class="grow"><b style="font-weight:500">${esc(d.name)}</b></div></div>`).join("")}</div>`
            : "";

        const opt = (v, label, sel) => `<div class="ad-opt" data-act="air-set" data-v="${v}" role="button"><span>${label}</span>${sel ? svg("check", "ad-ck") : ""}</div>`;
        const foot = on ? `Perangkat ini terlihat sebagai "${who}".` : "Perangkat ini tidak terlihat oleh pemain lain.";

        return `<div class="app light airdrop">
            <div class="bigtitle"><span>AirDrop</span></div>
            <div class="app-scroll">
                <div class="ad-stage${on ? " on" : ""}">
                    <div class="ad-ring"><i></i><i></i><i></i></div>
                    <div class="ad-core">${AD_GLYPH}</div>
                    ${devs}
                </div>
                <div class="ad-status"><b>${status[0]}</b><span>${status[1]}</span></div>
                ${moreList}
                <div class="sec-h">Izinkan saya ditemukan oleh</div>
                <div class="grp">${opt(0, "Mati", !on)}${opt(1, "Semua Kontak", on)}</div>
                <div class="ad-foot">${foot}</div>
            </div></div>`;
    },
    act(a, el) {
        if (a === "air-set") {
            const v = el.dataset.v === "1";
            if (v === air.on) return;
            air.on = v;
            emit("phone:shareContact", v ? 1 : 0);
            toast(v ? "AirDrop aktif" : "AirDrop dimatikan");
            refresh();
            return;
        }
        if (a === "air-send") {
            if (!air.on) { toast("Aktifkan AirDrop terlebih dahulu"); return; }
            const n = el.dataset.n;
            el.classList.add("sending");
            setTimeout(() => el.classList.remove("sending"), 1400);
            toast("Mengirim ke " + n + "...");
            emit("phone:airdrop", Number(el.dataset.id));
        }
    }
};

APPS.Bank = {
    title: "Nexvorin Bank",
    render() {
        const log = bankLog.length
            ? bankLog.map(b => `<div class="li"><div>${b.in ? "Terima dari " : "Transfer ke "}${esc(b.to)}<small>${esc(b.t)} · ${b.pending ? "Menunggu konfirmasi" : "Berhasil"}</small></div><b>${b.in ? "+" : "-"}$${b.amt.toLocaleString("en-US")}</b></div>`).join("")
            : `<div style="color:#7f92b5;font-size:calc(var(--su)*3.1)">Belum ada transaksi.</div>`;
        return `<div class="app bank">
            <div class="bigtitle" style="font-size:calc(var(--su)*5.4)"><span>Nexvorin Bank</span></div>
            <div class="app-scroll">
                <div class="bk-card"><small>Saldo rekening</small><h2 id="bankBalance">$${bankValue.toLocaleString("en-US")}</h2>
                    <div class="acc"><span>Rekening Utama</span><span>${esc(me.num.replace(/\D/g, "").slice(-4) || "0000")}</span></div></div>
                <div class="bk-acts">
                    <button data-act="bk-focus"><span class="circ">${svg("arrowUp")}</span>Kirim</button>
                </div>
                <div class="bk-form">
                    <h4 style="margin:0 0 calc(var(--su)*2);font-size:calc(var(--su)*3.4);color:#9db4dd;font-weight:500">Transfer</h4>
                    <input id="bkTo" class="field-in" placeholder="ID / nomor pemain tujuan" inputmode="numeric">
                    <input id="bkAmt" class="field-in" type="number" min="1" placeholder="Jumlah transfer">
                    <button class="btn" data-act="bk-send">Kirim Transfer</button>
                </div>
                <div class="bk-log"><h4>Riwayat transaksi</h4>${log}</div>
            </div></div>`;
    },
    act(a, el) {
        if (a === "bk-focus") { const i = $("bkTo"); if (i) i.focus(); return; }
        if (a === "bk-send") {
            const to = ($("bkTo").value || "").trim();
            const amt = Math.floor(Number($("bkAmt").value));
            if (!to) { toast("Isi ID tujuan"); return; }
            if (!(amt > 0)) { toast("Jumlah transfer tidak valid"); return; }
            if (amt > bankValue) { toast("Saldo tidak cukup"); return; }
            bankLog.unshift({ to, amt, t: nowHM(), pending: true });
            emit("phone:transfer", to, amt);
            toast("Transfer dikirim");
            refresh();
        }
    }
};

const sp = { tab: "home", q: "", pl: null, full: false };

function plIds(id) {
    if (id === "liked") return tracks.filter(t => player.liked[t.id]).map(t => t.id);
    const p = PLAYLISTS.find(x => x.id === id);
    return p ? p.ids.map(i => tracks[i].id) : [];
}
function plMeta(id) {
    if (id === "liked") return { name: "Lagu yang disukai", desc: "Playlist kamu", grad: ["#450af5", "#efc4c4"] };
    const p = PLAYLISTS.find(x => x.id === id);
    const first = p && p.ids[0] !== undefined ? tracks[p.ids[0]] : tracks[0];
    return { name: p ? p.name : "Playlist", desc: p ? p.desc : "", grad: first.grad };
}
function spTrackRow(t, idx) {
    const cur = pTrack() && pTrack().id === t.id;
    return `<div class="sp-row ${cur ? "cur" : ""}" data-act="sp-track" data-tid="${t.id}">
        ${idx !== undefined ? `<span class="sp-num">${idx + 1}</span>` : ""}
        <div class="sp-cov sm" style="background:linear-gradient(135deg,${t.grad[0]},${t.grad[1]})">♪</div>
        <div class="sp-mtxt"><b>${esc(t.title)}</b><span>${esc(t.artist)}</span></div>
        ${cur && player.playing ? '<span style="color:#b91d1d">♪</span>' : ""}
    </div>`;
}
function spHomeHTML() {
    return `<h2>Selamat datang</h2>
        <div class="sp-grid">${PLAYLISTS.map(p => {
            const g = tracks[p.ids[0]].grad;
            return `<div class="sp-card" data-act="sp-pl" data-id="${p.id}"><div class="sp-cov" style="background:linear-gradient(135deg,${g[0]},${g[1]})">♫</div><b>${esc(p.name)}</b></div>`;
        }).join("")}</div>
        <h3>Populer untuk kamu</h3>
        ${tracks.slice(0, 6).map(t => spTrackRow(t)).join("")}`;
}
function spSearchHTML() {
    const q = sp.q.trim().toLowerCase();
    const head = `<h2>Cari</h2><div class="sp-search">${svg("search")}<input id="spQ" data-in="sp-q" placeholder="Judul lagu atau artis" value="${esc(sp.q)}"></div>`;
    if (!q) {
        return head + `<h3>Telusuri semua</h3><div class="sp-genres">${GENRES.map(([n, c]) => `<div class="sp-genre" style="background:${c}" data-act="sp-genre" data-g="${n}">${esc(n)}</div>`).join("")}</div>`;
    }
    const res = tracks.filter(t => (t.title + " " + t.artist + " " + t.album).toLowerCase().includes(q));
    return head + (res.length ? res.map(t => spTrackRow(t)).join("") : `<div class="empty">Tidak ada hasil untuk "${esc(sp.q)}"</div>`);
}
function spLibHTML() {
    const likedCount = Object.keys(player.liked).filter(k => player.liked[k]).length;
    return `<h2>Koleksi</h2>
        <div class="sp-lib" data-act="sp-liked"><div class="sp-cov sm" style="background:linear-gradient(135deg,#450af5,#efc4c4);color:#fff">♥</div>
            <div class="sp-mtxt"><b>Lagu yang disukai</b><span>Playlist · ${likedCount} lagu</span></div></div>
        ${PLAYLISTS.map(p => {
            const g = tracks[p.ids[0]].grad;
            return `<div class="sp-lib" data-act="sp-pl" data-id="${p.id}"><div class="sp-cov sm" style="background:linear-gradient(135deg,${g[0]},${g[1]})">♫</div>
                <div class="sp-mtxt"><b>${esc(p.name)}</b><span>Playlist · ${p.ids.length} lagu</span></div></div>`;
        }).join("")}`;
}
function spPlaylistHTML() {
    const ids = plIds(sp.pl);
    const meta = plMeta(sp.pl);
    const here = player.playing && pTrack() && ids.includes(pTrack().id);
    return `<div style="padding:0 calc(var(--su)*3)"><span class="ibtn" data-act="sp-back" style="color:#fff">${svg("back")}</span></div>
        <div class="sp-pl-head"><div class="sp-cov big" style="background:linear-gradient(135deg,${meta.grad[0]},${meta.grad[1]})">♫</div>
            <h2>${esc(meta.name)}</h2><p>${esc(meta.desc)}</p></div>
        <div class="sp-pl-actions">
            <button class="sp-play" data-act="sp-play-pl">${svg(here ? "pause" : "play")}</button>
            <button class="ibtn" data-act="sp-shuffle" style="color:${player.shuffle ? "#b91d1d" : "#b3b3b3"}">${svg("shuffle")}</button>
        </div>
        ${ids.map((id, i) => spTrackRow(trackById(id), i)).join("") || `<div class="empty">Belum ada lagu.</div>`}`;
}
function spMiniHTML() {
    const t = pTrack();
    if (!t || sp.full) return "";
    return `<div class="sp-mini" data-act="sp-full">
        <div class="sp-cov sm" style="background:linear-gradient(135deg,${t.grad[0]},${t.grad[1]})">♪</div>
        <div class="sp-mtxt"><b>${esc(t.title)}</b><span>${esc(t.artist)}</span></div>
        <button class="ibtn" data-act="sp-toggle" id="spMiniPlay">${svg(player.playing ? "pause" : "play")}</button>
        <button class="ibtn" data-act="sp-next">${svg("next")}</button>
    </div>`;
}
function spFullHTML() {
    const t = pTrack();
    const liked = !!player.liked[t.id];
    return `<div class="sp-full" style="background:linear-gradient(180deg,${t.grad[0]} 0%,#121212 72%)">
        <div class="sp-fhead"><button class="ibtn" data-act="sp-close">${svg("down")}</button><span>Sedang diputar</span><span style="width:calc(var(--su)*5.4)"></span></div>
        <div class="sp-cov big" style="background:linear-gradient(135deg,${t.grad[0]},${t.grad[1]})">♪</div>
        <div class="sp-ftitle"><div><b>${esc(t.title)}</b><span>${esc(t.artist)}</span></div>
            <button class="ibtn" data-act="sp-like" style="color:${liked ? "#b91d1d" : "#fff"}">${svg("heart")}</button></div>
        <div class="sp-bar" data-act="sp-seek"><div class="sp-fill" id="spFill"></div></div>
        <div class="sp-times"><span id="spTime">${mmss(pPos())}</span><span id="spDur">-${mmss(Math.max(0, pDur() - pPos()))}</span></div>
        <div class="sp-ctrls">
            <button class="ibtn" data-act="sp-shuffle" style="color:${player.shuffle ? "#b91d1d" : "#fff"}">${svg("shuffle")}</button>
            <button class="ibtn big" data-act="sp-prev">${svg("prev")}</button>
            <button class="playbig" id="spPlayBtn" data-act="sp-toggle">${svg(player.playing ? "pause" : "play")}</button>
            <button class="ibtn big" data-act="sp-next">${svg("next")}</button>
            <button class="ibtn" data-act="sp-repeat" style="color:${player.repeat ? "#b91d1d" : "#fff"}">${svg("repeat")}</button>
        </div>
        <div class="sp-vol">${svg("bolt")}<input type="range" min="0" max="100" value="${Math.round(player.vol * 100)}" data-in="sp-vol"></div>
    </div>`;
}
function spHTML() {
    let main;
    if (sp.pl) main = spPlaylistHTML();
    else if (sp.tab === "home") main = spHomeHTML();
    else if (sp.tab === "search") main = spSearchHTML();
    else main = spLibHTML();
    const tabs = [["home", "Beranda", "home"], ["search", "Cari", "search"], ["library", "Koleksi", "library"]];
    const tabbar = `<nav class="tabbar sp-tabs" style="background:#121212">${tabs.map(([k, l, i]) => {
        const on = !sp.pl && sp.tab === k;
        return `<button data-act="sp-tab" data-t="${k}" style="opacity:1;color:${on ? "#fff" : "#8e8e93"}">${svg(i)}<span>${l}</span></button>`;
    }).join("")}</nav>`;
    return `<div class="app sp">
        <div class="app-scroll sp-main">${main}</div>
        ${spMiniHTML()}
        ${tabbar}
        ${sp.full && pTrack() ? spFullHTML() : ""}
    </div>`;
}
function spUpdate() {
    const pos = pPos(), dur = pDur();
    const f = $("spFill");
    if (f) f.style.width = (dur ? Math.min(100, pos / dur * 100) : 0) + "%";
    setText("spTime", mmss(pos));
    setText("spDur", "-" + mmss(Math.max(0, dur - pos)));
    const icon = player.playing ? "pause" : "play";
    if (player.lastIcon !== icon) {
        player.lastIcon = icon;
        ["spPlayBtn", "spMiniPlay"].forEach(id => { const el = $(id); if (el) el.innerHTML = svg(icon); });
    }
}

APPS.Spotify = {
    title: "Spotify",
    render() { return spHTML(); },
    act(a, el, e) {
        switch (a) {
            case "sp-tab": sp.tab = el.dataset.t; sp.pl = null; sp.full = false; break;
            case "sp-pl": sp.pl = el.dataset.id; sp.full = false; break;
            case "sp-liked": sp.pl = "liked"; break;
            case "sp-back": sp.pl = null; break;
            case "sp-track": {
                let ids = sp.pl ? plIds(sp.pl) : tracks.map(t => t.id);
                const tid = el.dataset.tid;
                if (!ids.includes(tid)) ids = tracks.map(t => t.id);
                pPlay(ids.map(trackById), ids.indexOf(tid));
                break;
            }
            case "sp-play-pl": {
                const ids = plIds(sp.pl);
                const here = player.playing && pTrack() && ids.includes(pTrack().id);
                if (here) pPause();
                else if (pTrack() && ids.includes(pTrack().id)) pStart(player.base);
                else if (ids.length) pPlay(ids.map(trackById), 0);
                break;
            }
            case "sp-toggle": if (!pTrack()) pPlay(tracks, 0); else pToggle(); break;
            case "sp-next": pNext(); break;
            case "sp-prev": pPrev(); break;
            case "sp-shuffle": player.shuffle = !player.shuffle; break;
            case "sp-repeat": player.repeat = !player.repeat; break;
            case "sp-like": { const t = pTrack(); if (t) player.liked[t.id] = !player.liked[t.id]; break; }
            case "sp-full": sp.full = true; break;
            case "sp-close": sp.full = false; break;
            case "sp-seek": {
                const r = el.getBoundingClientRect();
                const ratio = Math.min(1, Math.max(0, (e.clientX - r.left) / r.width));
                pSeek(ratio * pDur());
                spUpdate();
                return;
            }
            case "sp-genre": toast("Playlist " + el.dataset.g + " segera hadir"); return;
        }
        refresh();
    },
    input(k, el) {
        if (k === "sp-q") { sp.q = el.value; refresh(); }
        if (k === "sp-vol") pVolume(Number(el.value) / 100);
    },
    after() { spUpdate(); }
};

const saf = { q: "", res: "" };
const XLOGO_PATH = "M18.2 2.3h3.4l-7.4 8.5 8.7 11.5h-6.8l-5.3-7-6.1 7H2.7l7.9-9L2.3 2.3h7l4.8 6.4z";
const xlogo = () => `<svg viewBox="0 0 24 24" class="x-logo" aria-hidden="true"><path d="${XLOGO_PATH}" fill="currentColor"/></svg>`;
const nfmt = n => Number(n).toLocaleString("id-ID");
const XTABS = [["home", "home"], ["search", "search"], ["compose", "plus"], ["activity", "heart"], ["chat", "chat"], ["profile", "user"]];
const XKEY = ["feed", "prof", "one"];

const X_BG = ["", "#0a84ff", "#d13030", "#ff9f0a", "#bf5af2", "#ff375f", "#64d2ff", "#ffd60a"];
const X_FG = ["#fff", "#fff", "#fff", "#fff", "#fff", "#fff", "#000", "#000"];

const xs = { tab: "home", feed: 0, me: 0, composer: false, draft: "", pick: -1, busy: false, view: null, cmt: "", q: "", del: null, open: {}, renaming: false, nameDraft: "", avPick: false, hasDm: false, dmDraft: "", dmPick: false, bg: 0 };

const xLive = { feed: [], prof: [], one: [], users: { 0: [], 1: [], 2: [], 3: [] }, cmts: [], cmtPid: 0, act: [], profile: null, dm: [], dmHead: null, dmMsgs: [], dmUid: 0 };
const xBuf = { feed: [], prof: [], one: [], users: { 0: [], 1: [], 2: [], 3: [] }, cmts: [], cmtPid: 0, act: [], dm: [], dmMsgs: [] };
let xSearchTimer = null;
let xRenderTimer = null;

function xRenderSoon() {
    if (currentApp !== "X") return;
    clearTimeout(xRenderTimer);
    xRenderTimer = setTimeout(() => { if (currentApp === "X") refresh(); }, 80);
}

function xTextOf(mid) {
    if (!mid) return "";
    const d = waMedia[mid];
    if (!d || (d.data === null && !d.missing)) { waFetchMedia(mid, true); return null; }
    if (d.missing) return "(tidak tersedia)";
    return d.data;
}

function xImgOf(mid) {
    if (!mid) return null;
    const d = waMedia[mid];
    if (!d || d.data === null) { if (!d || !d.missing) waFetchMedia(mid, true); return null; }
    if (d.missing) return null;
    return "data:image/jpeg;base64," + d.data;
}

const xAv = (name, mid, cls = "") => {
    const src = mid ? xImgOf(mid) : null;
    return src ? `<div class="av ${cls} x-avimg" style="background-image:url('${src}')"></div>` : av(name, cls);
};

function xAge(s) {
    s = Math.max(0, Number(s) || 0);
    if (s < 60) return "baru saja";
    if (s < 3600) return Math.floor(s / 60) + " mnt";
    if (s < 86400) return Math.floor(s / 3600) + " jam";
    return Math.floor(s / 86400) + " hari";
}

const xHandle = name => "@" + String(name || "").toLowerCase().replace(/\s+/g, ".");

function xFindPost(pid) {
    return (xLive.one.find(p => p.pid === pid)) || xLive.feed.find(p => p.pid === pid) || xLive.prof.find(p => p.pid === pid) || null;
}

function xApplyLike(pid, on) {
    for (const list of [xLive.feed, xLive.prof, xLive.one]) {
        const p = list.find(x => x.pid === pid);
        if (p && p.liked !== on) { p.liked = on; p.likes = Math.max(0, p.likes + (on ? 1 : -1)); }
    }
}

function xPostHTML(p, full = false) {
    const open = full || !!xs.open[p.pid];
    const text = xTextOf(p.tm);
    const img = xImgOf(p.im);
    const confirm = xs.del === p.pid
        ? `<div class="x-confirm"><span>Hapus postingan ini?</span><div><button class="vh-btn" data-act="x-del-cancel">Batal</button><button class="yl-danger" data-act="x-del-ok" data-pid="${p.pid}">Hapus</button></div></div>`
        : "";
    const bgOn = !p.im && p.bg > 0 && text;
    const body = text === null ? `<div class="x-load">Memuat...</div>` : bgOn ? `<div class="x-bgcard" style="background:${X_BG[p.bg]};color:${X_FG[p.bg]}"><div class="x-bgtext">${esc(text)}</div></div>` : text ? `<div class="x-cap">${esc(text)}</div>` : "";
    const photo = p.im ? (img ? `<img class="x-photo" src="${img}" alt="">` : `<div class="x-photo-ph">Memuat foto...</div>`) : "";
    const tap = full ? "" : ` data-act="x-expand" data-pid="${p.pid}"`;
    return `<div class="x-post${open ? "" : " x-small"}">
        <div class="x-ph">
            <div class="x-who" data-act="x-profile" data-uid="${p.uid}">${xAv(p.name, p.avm)}<div class="grow"><b>${esc(p.name)}</b><small>${xAge(p.age)}</small></div></div>
            ${p.mine ? `<span class="x-dots" data-act="x-delask" data-pid="${p.pid}">•••</span>` : ""}
        </div>
        ${confirm}
        <div class="x-tap"${tap}>${body}${photo}</div>
        <div class="x-acts">
            <span class="x-act" data-act="x-like" data-pid="${p.pid}" data-on="${p.liked ? 0 : 1}" style="color:${p.liked ? "#ff3040" : "#fff"}">${svg("heart")}</span>
            <span class="x-act" data-act="x-open" data-pid="${p.pid}">${svg("chat")}</span>
        </div>
        <div class="x-cnt"><b>${nfmt(p.likes)} suka</b></div>
        <div class="x-cmt" data-act="x-open" data-pid="${p.pid}">${nfmt(p.comments)} komentar</div>
    </div>`;
}

function xFollowBtn(uid, on) {
    return `<button class="x-fbtn${on ? " on" : ""}" data-act="x-follow" data-uid="${uid}" data-on="${on ? 0 : 1}">${on ? "Mengikuti" : "Ikuti"}</button>`;
}

function xUserRowHTML(u) {
    const sub = u.isMe ? "Anda" : u.isFollow ? "Mengikuti Anda" : "";
    return `<div class="x-urow">
        <div class="x-who" data-act="x-profile" data-uid="${u.uid}">${xAv(u.name, u.avm)}<div class="grow"><b>${esc(u.name)}</b><small>${esc(xHandle(u.name))}${sub ? " · " + sub : ""}</small></div></div>
        ${u.isMe ? "" : xFollowBtn(u.uid, u.isFollow)}
    </div>`;
}

function xComposerHTML() {
    const p = xs.pick >= 0 ? photos[xs.pick] : null;
    const n = xs.draft.length;
    return `<div class="x-top x-ctop"><span class="ibtn" data-act="x-cancel">${svg("x")}</span><b>Postingan baru</b><b class="x-share${xs.busy ? " dim" : ""}" data-act="x-publish">${xs.busy ? "Mengirim..." : "Bagikan"}</b></div>
        <textarea class="x-area" id="xDraft" data-in="x-draft" maxlength="280" placeholder="Apa yang sedang terjadi?">${esc(xs.draft)}</textarea>
        <div class="x-cfoot">${n}/280</div>
        ${p ? `<div class="x-pvwrap"><img class="x-pvimg" src="${p.src}" alt=""><button class="x-pvdel" data-act="x-unpick" aria-label="Hapus foto">${svg("x")}</button></div>` : ""}
        ${p ? "" : `<div class="sec-h">Warna latar</div><div class="x-bgpick">${X_BG.map((c, i) => `<span class="x-bgchip${xs.bg === i ? " sel" : ""}" data-act="x-bg" data-i="${i}" style="background:${c || "#262626"}"></span>`).join("")}</div>`}<div class="sec-h">Foto dari galeri</div>
        ${photos.length
            ? `<div class="x-gal">${photos.map((ph, i) => `<img class="x-gthumb${i === xs.pick ? " sel" : ""}" src="${ph.src}" data-act="x-pick" data-i="${i}" alt="">`).join("")}</div>`
            : `<div class="empty">Belum ada foto. Ambil foto dulu di aplikasi Kamera.</div>`}`;
}

function xFeedHTML() {
    const tabs = `<div class="x-feedtabs"><button class="${xs.feed === 0 ? "on" : ""}" data-act="x-feedmode" data-m="0">Untuk Anda</button><button class="${xs.feed === 1 ? "on" : ""}" data-act="x-feedmode" data-m="1">Mengikuti</button></div>`;
    const list = xLive.feed.map(p => xPostHTML(p)).join("");
    const empty = xs.feed === 1
        ? "Belum ada postingan dari akun yang Anda ikuti."
        : "Belum ada postingan. Jadilah yang pertama memposting!";
    return tabs + (list || `<div class="empty">${empty}</div>`);
}

function xSearchHTML() {
    const q = xs.q.trim();
    const field = `<div class="search-field" style="margin-top:calc(var(--su)*2.4)">${svg("search")}<input id="xQ" data-in="x-q" placeholder="Cari pengguna" value="${esc(xs.q)}"></div>`;
    if (q) {
        const rows = xLive.users[2].map(u => xUserRowHTML(u)).join("");
        return field + (rows || `<div class="empty">Tidak ada pengguna yang cocok.</div>`);
    }
    const sugg = xLive.users[3].map(u => xUserRowHTML(u)).join("");
    return field + (sugg ? `<div class="sec-h">Saran untuk Anda</div>${sugg}` : `<div class="empty">Belum ada saran.</div>`);
}

function xDmListHTML() {
    const now = Date.now() / 1000;
    const rows = xLive.dm.map(d => `<div class="x-urow"><div class="x-who" data-act="x-dm-open" data-uid="${d.uid}">${xAv(d.name, d.avm)}<div class="grow"><b>${esc(d.name)}</b><small>${xAge(now - d.lastp)}</small></div></div></div>`).join("");
    return `<div class="sec-h">Chat</div>` + (rows || `<div class="empty">Belum ada chat. Ikuti seseorang lalu kirim pesan pertama.</div>`);
}

function xDmHTML(uid) {
    const h = xLive.dmHead && xLive.dmHead.uid === uid ? xLive.dmHead : null;
    const msgs = xLive.dmUid === uid ? xLive.dmMsgs : [];
    const list = msgs.map(m => {
        const t = xTextOf(m.tm);
        const img = xImgOf(m.im);
        const time = new Date(m.posted * 1000).toLocaleTimeString("id-ID", { hour: "2-digit", minute: "2-digit" });
        return `<div class="x-msg${m.mine ? " me" : ""}">${img ? `<img class="x-msg-img" src="${img}" alt="">` : ""}${t === null ? "<i>Memuat...</i>" : t ? `<div>${esc(t)}</div>` : ""}<small>${time}</small></div>`;
    }).join("");
    const head = h ? `<div class="x-dmhead" data-act="x-profile" data-uid="${uid}">${xAv(h.name, h.avm)}<b>${esc(h.name)}</b></div>` : "";
    const gallery = xs.dmPick
        ? (photos.length
            ? `<div class="x-avgrid">${photos.map((ph, i) => `<img src="${ph.src}" alt="" data-act="x-dm-pick" data-i="${i}">`).join("")}</div>`
            : `<div class="empty">Belum ada foto. Ambil foto dulu di aplikasi Kamera.</div>`)
        : "";
    const canSend = !!(h && h.follow);
    const bar = canSend
        ? `<div class="x-cbar"><span class="ibtn" data-act="x-dm-attach">${svg("clip")}</span><input id="xDm" data-in="x-dm" data-enter="x-dm-send" maxlength="200" placeholder="Kirim pesan..." value="${esc(xs.dmDraft)}"><button class="x-csend" data-act="x-dm-send" aria-label="Kirim">${svg("send")}</button></div>`
        : `<div class="x-dmfollow"><span>Ikuti dulu untuk bisa chat</span><button data-act="x-follow" data-uid="${uid}" data-on="1">Ikuti</button></div>`;
    return `<div class="x-dm">${head}<div class="x-dmlist">${list || `<div class="empty">Belum ada pesan. Kirim pesan pertama Anda.</div>`}</div>${gallery}${bar}</div>`;
}

function xActivityHTML() {
    const verb = { 0: "menyukai postingan Anda", 1: "mengomentari postingan Anda", 2: "mulai mengikuti Anda" };
    const rows = xLive.act.map(a => {
        const act = a.kind === 2 ? `data-act="x-profile" data-uid="${a.uid}"` : `data-act="x-open" data-pid="${a.pid}"`;
        return `<div class="x-actrow" ${act}>${av(a.name)}<div class="grow"><b>${esc(a.name)}</b> ${verb[a.kind] || ""} <small class="x-muted">${xAge(a.age)}</small></div></div>`;
    }).join("");
    return `<div class="sec-h">Aktivitas</div>` + (rows || `<div class="empty">Belum ada aktivitas. Suka, komentar, dan pengikut baru akan muncul di sini.</div>`);
}

function xTileHTML(p) {
    let inner;
    if (p.im) {
        const img = xImgOf(p.im);
        inner = img ? `<img src="${img}" alt="">` : `<div class="x-tbg">Memuat...</div>`;
    } else {
        const t = xTextOf(p.tm);
        const bg = p.bg > 0 ? p.bg : 0;
        inner = `<div class="x-tbg" style="background:${X_BG[bg] || "#262626"};color:${X_FG[bg]}"><span>${t === null ? "" : esc(t || "")}</span></div>`;
    }
    return `<div class="x-tile" data-act="x-open" data-pid="${p.pid}">${inner}<div class="x-tstat"><span>${svg("heart")}${nfmt(p.likes)}</span><span>${svg("eye")}${nfmt(p.views || 0)}</span></div></div>`;
}

function xGridHTML() {
    if (!xLive.prof.length) return "";
    return `<div class="x-grid">${xLive.prof.map(p => xTileHTML(p)).join("")}</div>`;
}

function xProfileBodyHTML(uid, isTab) {
    const pf = xLive.profile && xLive.profile.uid === uid ? xLive.profile : null;
    if (!pf) return `<div class="empty">Memuat profil...</div>`;
    const posts = xGridHTML();

    let own = "";
    if (pf.isMe) {
        own += xs.renaming
            ? `<div class="x-namebox"><input id="xName" data-in="x-name" data-enter="x-name-save" maxlength="32" placeholder="Nama baru" value="${esc(xs.nameDraft)}"><button class="x-fbtn" data-act="x-name-save">Simpan</button><button class="x-fbtn on" data-act="x-name-cancel">Batal</button></div>`
            : `<button class="x-editbtn" data-act="x-name-edit">Ubah nama</button>`;
        if (xs.avPick) {
            own += `<div class="sec-h">Pilih foto profil dari galeri</div>` + (photos.length
                ? `<div class="x-avgrid">${photos.map((ph, i) => `<img src="${ph.src}" alt="" data-act="x-av-pick" data-i="${i}">`).join("")}</div>`
                : `<div class="empty">Belum ada foto. Ambil foto dulu di aplikasi Kamera.</div>`)
              + `<button class="x-editbtn" data-act="x-av-cancel">Batal</button>`;
        } else {
            own += `<button class="x-editbtn" data-act="x-av-open">Ganti foto profil</button>`;
        }
    }

    const fLabel = pf.isFollow ? "Mengikuti" : pf.theyFollow ? "Ikuti balik" : "Ikuti";
    const btn = pf.isMe ? "" : `<div class="x-btnrow"><button class="x-editbtn${pf.isFollow ? "" : " primary"}" data-act="x-follow" data-uid="${uid}" data-on="${pf.isFollow ? 0 : 1}">${fLabel}</button><button class="x-editbtn" data-act="x-dm-open" data-chk="1" data-uid="${uid}">Chat</button></div>`;
    return `<div class="x-prof">${xAv(pf.name, pf.avm, "big")}<div class="x-pstats">
            <div><b>${nfmt(pf.posts)}</b><small>Postingan</small></div>
            <div data-act="x-users" data-uid="${uid}" data-mode="0"><b>${nfmt(pf.followers)}</b><small>Pengikut</small></div>
            <div data-act="x-users" data-uid="${uid}" data-mode="1"><b>${nfmt(pf.following)}</b><small>Mengikuti</small></div></div></div>
        <div class="x-pname"><b>${esc(pf.name)}</b><small>${esc(xHandle(pf.name))}</small></div>
        ${own}
        ${btn}
        ${posts || `<div class="empty">${pf.isMe ? "Anda belum punya postingan." : "Belum ada postingan."}</div>`}`;
}

function xDetailHTML(pid) {
    const p = xLive.one.find(x => x.pid === pid) || xFindPost(pid);
    if (!p) return `<div class="app-scroll"><div class="empty">Postingan tidak tersedia.</div></div>`;
    const cmts = xLive.cmtPid === pid ? xLive.cmts : [];
    const list = cmts.map(c => {
        const t = xTextOf(c.tm);
        return `<div class="x-cmtrow">${av(c.name)}<div class="grow"><div><b>${esc(c.name)}</b> <small class="x-muted">${xAge(c.age)}</small></div><div class="x-ctext">${t === null ? "<i>Memuat...</i>" : esc(t)}</div></div></div>`;
    }).join("");
    return `<div class="app-scroll">${xPostHTML(p, true)}<div class="sec-h">Komentar (${nfmt(cmts.length)})</div>${list || `<div class="empty">Belum ada komentar.</div>`}</div>
        <div class="x-cbar"><input id="xCmt" data-in="x-cmt" data-enter="x-cmt-send" maxlength="200" placeholder="Tulis komentar..." value="${esc(xs.cmt)}"><button class="x-csend" data-act="x-cmt-send" aria-label="Kirim">${svg("send")}</button></div>`;
}

function xSubHTML() {
    const v = xs.view;
    const titles = { dm: "Chat", post: "Postingan", profile: "Profil", users: v && v.mode === 0 ? "Pengikut" : "Mengikuti" };
    const head = `<div class="x-chead"><span class="ibtn" data-act="x-back">${svg("back")}</span><b>${titles[v.t] || ""}</b></div>`;
    if (v.t === "post") return head + xDetailHTML(v.pid);
    if (v.t === "dm") return head + xDmHTML(v.uid);
    if (v.t === "profile") return head + `<div class="app-scroll">${xProfileBodyHTML(v.uid, false)}</div>`;
    const rows = xLive.users[v.mode].map(xUserRowHTML).join("");
    return head + `<div class="app-scroll">${rows || `<div class="empty">Belum ada ${v.mode === 0 ? "pengikut" : "akun yang diikuti"}.</div>`}</div>`;
}

function xBodyHTML() {
    if (xs.tab === "home") return xFeedHTML();
    if (xs.tab === "search") return xSearchHTML();
    if (xs.tab === "activity") return xActivityHTML();
    if (xs.tab === "chat") return xDmListHTML();
    return xProfileBodyHTML(xs.me, true) || `<div class="empty">Memuat profil...</div>`;
}

function xTabsHTML() {
    return `<nav class="x-tabs">${XTABS.filter(([k]) => k !== "chat" || xs.hasDm).map(([k, ic]) => `<button class="x-tab" data-act="${k === "compose" ? "x-compose" : "x-tab"}" data-t="${k}" style="color:${xs.tab === k ? "#fff" : "#8e8e93"}">${svg(ic)}</button>`).join("")}</nav>`;
}

function xLoadProfile(uid) {
    if (!uid) return;
    if (!xLive.profile || xLive.profile.uid !== uid) { xLive.profile = null; xLive.prof = []; }
    emit("phone:xProfile", uid);
}

function xOpenProfile(uid) {
    xs.view = { t: "profile", uid };
    xs.del = null;
    xLoadProfile(uid);
    refresh();
}

function xOpenUsers(uid, mode) {
    xs.view = { t: "users", uid, mode };
    xLive.users[mode] = [];
    emit("phone:xUsers", uid, mode);
    refresh();
}

function xOpenPost(pid) {
    xs.view = { t: "post", pid };
    xs.cmt = "";
    xs.del = null;
    xLive.one = [];
    emit("phone:xView", pid);
    emit("phone:xPostOne", pid);
    emit("phone:xComments", pid);
    refresh();
}

function xGoTab(t) {
    xs.tab = t;
    xs.view = null;
    xs.del = null;
    if (t === "home") emit("phone:xList", xs.feed);
    else if (t === "search") emit("phone:xSuggest");
    else if (t === "chat") emit("phone:xDmList");
    else if (t === "activity") emit("phone:xActivity");
    else if (t === "profile") { if (xs.me) xLoadProfile(xs.me); else emit("phone:xList", xs.feed); }
}

function xFollow(uid, on) {
    emit("phone:xFollow", uid, on ? 1 : 0);
    if (xLive.profile && xLive.profile.uid === uid) {
        xLive.profile.isFollow = on;
        xLive.profile.followers = Math.max(0, xLive.profile.followers + (on ? 1 : -1));
    }
    for (const k of [0, 1, 2]) for (const u of xLive.users[k]) if (u.uid === uid) u.isFollow = on;
    emit("phone:xProfile", uid);
    refresh();
}

function xDelete(pid) {
    emit("phone:xDelete", pid);
    xLive.feed = xLive.feed.filter(p => p.pid !== pid);
    xLive.prof = xLive.prof.filter(p => p.pid !== pid);
    xs.del = null;
    if (xs.view && xs.view.t === "post" && xs.view.pid === pid) xs.view = null;
    emit("phone:xList", xs.feed);
    toast("Postingan dihapus");
    refresh();
}

function xPublish() {
    if (xs.busy) return;
    const text = xs.draft.trim();
    const p = xs.pick >= 0 ? photos[xs.pick] : null;
    if (!text && !p) { toast("Tulis sesuatu atau pilih foto dulu"); return; }
    if (text.length > 280) { toast("Maksimal 280 karakter"); return; }

    xs.busy = true;
    refresh();

    const fail = () => { xs.busy = false; refresh(); };
    const sendPost = (tMid, iMid) => {
        emit("phone:xPost", tMid, iMid, iMid ? 0 : xs.bg);
        emit("phone:xList", xs.feed);
        xs.busy = false;
        xs.composer = false;
        xs.draft = "";
        xs.pick = -1;
        xs.tab = "home";
        xs.view = null;
        toast("Postingan dibagikan");
        refresh();
    };
    const withImg = done => {
        if (!p) { done(0); return; }
        waPhotoB64(p.src).then(b64 => {
            if (!b64) { toast("Foto tidak bisa diunggah"); fail(); return; }
            xUpload(b64, m => done(m));
        });
    };
    withImg(iMid => {
        if (!text) { sendPost(0, iMid); return; }
        xUpload(text, tMid => sendPost(tMid, iMid));
    });
}

function dmSent(uid, tMid, iMid) {
    emit("phone:xDmSend", uid, tMid, iMid);
    emit("phone:xDmThread", uid);
    emit("phone:xDmList");
    xs.hasDm = true;
}

function xSendComment() {
    const t = xs.cmt.trim();
    const pid = xs.view && xs.view.t === "post" ? xs.view.pid : 0;
    if (!pid) return;
    if (!t) { toast("Tulis komentar dulu"); return; }
    if (t.length > 200) { toast("Komentar maksimal 200 karakter"); return; }

    xs.cmt = "";
    const p = xFindPost(pid);
    if (p) p.comments += 1;
    xUpload(t, mid => { emit("phone:xComment", pid, mid); emit("phone:xComments", pid); });
    refresh();
}

let xLastSearch = "";
function xDoSearch() {
    const q = xs.q.trim();
    if (q === xLastSearch) return;
    xLastSearch = q;
    if (!q) { xLive.users[2] = []; refresh(); return; }
    emit("phone:xSearch", q);
}

function xSubOrTabHTML() {
    if (xs.view) return xSubHTML();
    return xHeaderHTML() + `<div class="app-scroll">${xBodyHTML()}</div>` + xTabsHTML();
}

function xHeaderHTML() {
    if (xs.tab === "home") return `<div class="x-top"><span class="x-wordmark" data-act="x-refresh">${xlogo()}</span><span class="x-top-ic" data-act="x-tab" data-t="activity">${svg("heart")}</span></div>`;
    const title = { search: "Cari", activity: "Aktivitas", profile: "Profil" }[xs.tab] || "";
    return `<div class="x-top"><b>${title}</b></div>`;
}

APPS.X = {
    title: "X",
    init() {
        xs.view = null;
        xs.tab = "home";
        xs.composer = false;
        xs.del = null;
        emit("phone:xList", xs.feed);
    },
    render() {
        if (xs.composer) return `<div class="app dark x-app">${xComposerHTML()}</div>`;
        return `<div class="app dark x-app">${xSubOrTabHTML()}</div>`;
    },
    act(a, el) {
        switch (a) {
            case "x-tab": xGoTab(el.dataset.t); break;
            case "x-refresh": emit("phone:xList", xs.feed); return;
            case "x-feedmode": xs.feed = Number(el.dataset.m) === 1 ? 1 : 0; emit("phone:xList", xs.feed); break;
            case "x-compose": xs.composer = true; xs.draft = ""; xs.pick = -1; xs.busy = false; break;
            case "x-cancel": xs.composer = false; break;
            case "x-pick": xs.pick = Number(el.dataset.i); break;
            case "x-unpick": xs.pick = -1; break;
            case "x-publish": xPublish(); return;
            case "x-like": {
                const pid = Number(el.dataset.pid), on = el.dataset.on === "1";
                xApplyLike(pid, on);
                emit("phone:xLike", pid, on ? 1 : 0);
                break;
            }
            case "x-expand": { const pid = Number(el.dataset.pid); xs.open[pid] = !xs.open[pid]; break; }
            case "x-name-edit": xs.renaming = true; xs.nameDraft = (xLive.profile && xLive.profile.name) || ""; break;
            case "x-name-cancel": xs.renaming = false; break;
            case "x-name-save": {
                const nm = xs.nameDraft.trim();
                if (!nm) { toast("Nama tidak boleh kosong"); break; }
                emit("phone:xRename", nm);
                if (xs.me) emit("phone:xProfile", xs.me);
                if (xLive.profile) xLive.profile.name = nm;
                xs.renaming = false;
                toast("Nama diubah");
                break;
            }
            case "x-av-open": xs.avPick = true; break;
            case "x-av-cancel": xs.avPick = false; break;
            case "x-av-pick": {
                const ph = photos[Number(el.dataset.i)];
                if (!ph) break;
                xs.avPick = false;
                toast("Mengunggah foto profil...");
                waPhotoB64(ph.src).then(b64 => {
                    if (!b64) { toast("Foto tidak bisa diunggah"); return; }
                    xUpload(b64, m => { emit("phone:xAvatar", m); if (xs.me) emit("phone:xProfile", xs.me); });
                });
                break;
            }
            case "x-dm-open": {
                const uid = Number(el.dataset.uid);
                if (el.dataset.chk === "1" && !(xLive.profile && xLive.profile.isFollow)) { toast("Ikuti dulu untuk bisa chat"); break; }
                xs.view = { t: "dm", uid }; xs.dmPick = false; xs.dmDraft = "";
                emit("phone:xDmThread", uid);
                break;
            }
            case "x-dm-attach": xs.dmPick = !xs.dmPick; break;
            case "x-dm-send": {
                const txt = xs.dmDraft.trim();
                const uid = xs.view && xs.view.t === "dm" ? xs.view.uid : 0;
                if (!txt || !uid) break;
                if (!(xLive.dmHead && xLive.dmHead.uid === uid && xLive.dmHead.follow)) { toast("Ikuti dulu untuk bisa chat"); break; }
                xs.dmDraft = "";
                xUpload(txt, tMid => dmSent(uid, tMid, 0));
                break;
            }
            case "x-dm-pick": {
                const ph = photos[Number(el.dataset.i)];
                const uid = xs.view && xs.view.t === "dm" ? xs.view.uid : 0;
                if (!ph || !uid) break;
                xs.dmPick = false;
                waPhotoB64(ph.src).then(b64 => {
                    if (!b64) { toast("Foto tidak bisa dikirim"); return; }
                    xUpload(b64, iMid => dmSent(uid, 0, iMid));
                });
                break;
            }
            case "x-bg": xs.bg = Number(el.dataset.i); break;
            case "x-open": xOpenPost(Number(el.dataset.pid)); return;
            case "x-back": xs.view = null; xs.del = null; break;
            case "x-profile": xOpenProfile(Number(el.dataset.uid)); return;
            case "x-users": xOpenUsers(Number(el.dataset.uid), Number(el.dataset.mode) === 1 ? 1 : 0); return;
            case "x-follow": xFollow(Number(el.dataset.uid), el.dataset.on === "1"); if (xs.view && xs.view.t === "dm") emit("phone:xDmThread", xs.view.uid); return;
            case "x-delask": xs.del = Number(el.dataset.pid); break;
            case "x-del-cancel": xs.del = null; break;
            case "x-del-ok": xDelete(Number(el.dataset.pid)); return;
            case "x-cmt-send": xSendComment(); return;
        }
        refresh();
    },
    input(k, el) {
        if (k === "x-draft") { xs.draft = el.value; return; }
        if (k === "x-cmt") { xs.cmt = el.value; return; }
        if (k === "x-name") { xs.nameDraft = el.value; return; }
        if (k === "x-dm") { xs.dmDraft = el.value; return; }
        if (k === "x-q") {
            xs.q = el.value;
            clearTimeout(xSearchTimer);
            xSearchTimer = setTimeout(xDoSearch, 350);
        }
    }
};

const YL_MAX_LEN = 144;
const YL_PART = 32;
let YL_LIST = [];
let ylBuf = [];
let ylCooldown = 0;
const yl = { tab: "pasang", draft: "" };

const ylFmt = s => Math.floor(s / 60) + ":" + String(s % 60).padStart(2, "0");
const ylClean = s => String(s || "").replace(/[{}%]/g, " ").replace(/\s+/g, " ").trim().slice(0, YL_MAX_LEN);
const ylPreview = text => (text || "...") + " | CP: " + (me.name || "Anda") + " | Ph: [" + (me.num || "-") + "]";
const ylCdText = () => ylCooldown > 0 ? "Bisa pasang iklan lagi dalam " + ylFmt(ylCooldown) + "." : "Anda bisa pasang iklan sekarang.";

function ylListHTML() {
    if (!YL_LIST.length) return `<div class="empty">Belum ada iklan yang antre atau tayang.</div>`;
    return `<div class="sec-h">Antrean iklan</div><div class="grp">${YL_LIST.map((a, i) => `<div class="row">
        <div class="grow"><b style="font-weight:500">${esc(a.text)}</b>
        <div class="sub">${esc(a.issuer)} · Ph: ${esc(a.num)} · urutan ${i + 1}</div></div></div>`).join("")}</div>
        <div class="ad-foot">Iklan tayang berurutan sekitar 2 menit sekali dan muncul di chat semua pemain.</div>`;
}

function ylFormHTML() {
    return `<div class="sec-h">Teks iklan</div>
        <div class="grp" style="padding:calc(var(--su)*2.5)">
            <textarea data-in="yl-draft" maxlength="${YL_MAX_LEN}" rows="4" placeholder="Tulis iklan Anda" style="width:100%;box-sizing:border-box;border:0;outline:0;resize:none;font:inherit;font-size:calc(var(--su)*3.2);background:transparent;color:inherit">${esc(yl.draft)}</textarea>
            <div class="sub" id="ylCount" style="text-align:right">${yl.draft.length}/${YL_MAX_LEN}</div>
        </div>
        <div class="sec-h">Pratinjau di chat</div>
        <div class="grp"><div class="row"><div class="grow"><b id="ylPrev" style="font-weight:500">${esc(ylPreview(yl.draft))}</b></div></div></div>
        <div class="ad-foot" id="ylCd">${ylCdText()}</div>
        <div class="grp" style="margin-top:calc(var(--su)*3)"><button class="btn" data-act="yl-submit" ${ylCooldown > 0 ? "disabled" : ""}>Pasang iklan</button></div>`;
}

APPS.Yellow = {
    title: "Yellow",
    init() { emit("phone:adSync"); },
    render() {
        const tab = (t, label) => `<button class="vh-btn" data-act="yl-tab" data-t="${t}" style="${yl.tab === t ? "" : "background:none;color:#8e8e93"}">${label}</button>`;
        return `<div class="app light yl-app">
            <div class="bigtitle"><span>Yellow</span></div>
            <div style="display:flex;gap:calc(var(--su)*2);padding:0 calc(var(--su)*3) calc(var(--su)*2)">${tab("pasang", "Pasang iklan")}${tab("iklan", "Iklan")}</div>
            <div class="app-scroll">${yl.tab === "iklan" ? ylListHTML() : ylFormHTML()}</div>
        </div>`;
    },
    act(a, el) {
        switch (a) {
            case "yl-tab": yl.tab = el.dataset.t; break;
            case "yl-submit": {
                const text = ylClean(yl.draft);
                if (!text) { toast("Tulis iklan terlebih dahulu"); return; }
                if (ylCooldown > 0) { toast("Anda belum bisa memasang iklan lagi"); return; }
                for (let i = 0, p = 0; i < text.length; i += YL_PART, p++) emit("phone:adPart", p, text.slice(i, i + YL_PART));
                emit("phone:adSubmit");
                return;
            }
        }
        refresh();
    },
    input(k, el) {
        if (k !== "yl-draft") return;
        yl.draft = el.value.slice(0, YL_MAX_LEN);
        const c = $("ylCount"); if (c) c.textContent = yl.draft.length + "/" + YL_MAX_LEN;
        const p = $("ylPrev"); if (p) p.textContent = ylPreview(yl.draft);
    }
};

setInterval(() => {
    if (ylCooldown <= 0) return;
    ylCooldown--;
    const cd = $("ylCd"); if (cd) cd.textContent = ylCdText();
    if (ylCooldown === 0 && currentApp === "Yellow") refresh();
}, 1000);

let VEH = [];
let vehBuf = [];
const vh = { sel: null };
const vhOf = slot => VEH.find(v => v.slot === slot);
const vhStatus = v => v.spawned ? "Di jalan" : "Disimpan di garasi";

function vhListHTML() {
    const list = VEH.length
        ? `<div class="grp">${VEH.map(v => `<div class="row" data-act="vh-open" data-id="${v.slot}">
                <div class="vh-ic">${svg("car")}</div>
                <div class="grow"><b>${esc(v.nama)}</b><div class="sub">${esc(v.plat)} · ${v.kunci ? "Terkunci" : "Tidak terkunci"} · ${vhStatus(v)}</div></div>
                ${svg("chev", "chev")}</div>`).join("")}</div>`
        : `<div class="empty">Anda belum memiliki kendaraan.</div>`;
    return `<div class="app dark">
        <div class="bigtitle"><span>Kendaraan</span></div>
        <div class="app-scroll">
            <div class="sec-h">Garasi saya</div>
            ${list}
        </div>
    </div>`;
}

function vhDetailHTML(v) {
    return `<div class="app dark">
        <div class="xm-chead"><span class="ibtn" data-act="vh-back">${svg("back")}</span><b class="xm-cname">${esc(v.nama)}</b></div>
        <div class="app-scroll">
            <div class="vh-hero">${svg("car")}<b>${esc(v.nama)}</b><small>${esc(v.plat)}</small></div>
            <div class="sec-h">Kontrol</div>
            <div class="grp">
                <div class="row"><div class="grow"><b>Kunci pintu</b><div class="sub">${v.kunci ? "Terkunci" : "Terbuka"}</div></div>
                    <button class="vh-btn" data-act="vh-lock" data-id="${v.slot}">${v.kunci ? "Buka" : "Kunci"}</button></div>
                <div class="row"><div class="grow"><b>Status</b><div class="sub">${vhStatus(v)}</div></div></div>
            </div>
            <div class="sec-h">Info</div>
            <div class="grp">
                <div class="row"><div class="grow"><b>Bahan bakar</b><div class="vh-bar"><i style="width:${v.bbm}%"></i></div></div><span class="val">${v.bbm}%</span></div>
                <div class="row"><div class="grow"><b>Plat nomor</b></div><span class="val">${esc(v.plat)}</span></div>
            </div>
            <div class="sec-h">Aksi</div>
            <div class="grp">
                <div class="row" data-act="vh-track" data-id="${v.slot}"><div class="grow"><b>Lacak kendaraan</b><div class="sub">Tandai lokasi kendaraan di GPS</div></div>${svg("pin")}</div>
                <div class="row" data-act="vh-valet" data-id="${v.slot}"><div class="grow"><b>Valet</b><div class="sub">Antar kendaraan ke lokasi Anda · biaya dari bank</div></div>${svg("valet")}</div>
            </div>
        </div>
    </div>`;
}

APPS.Vehicle = {
    title: "Kendaraan",
    render() { const v = vhOf(vh.sel); return v ? vhDetailHTML(v) : vhListHTML(); },
    act(a, el) {
        const slot = Number(el.dataset.id);
        switch (a) {
            case "vh-open": vh.sel = slot; break;
            case "vh-back": vh.sel = null; break;
            case "vh-lock": emit("phone:vehLock", slot); return;
            case "vh-track": emit("phone:vehTrack", slot); return;
            case "vh-valet": emit("phone:vehValet", slot); return;
        }
        refresh();
    }
};

let UB_DEST = [];
let ubBuf = [];
const ubState = { st: 0, online: 0 };
let ubRole = 0;
let UB_ORDERS = [];
let ubOrdBuf = [];
let ubActive = null;
const tr = { q: "", dest: null };

const trRp = n => "$" + Number(n).toLocaleString("en-US");
const ubRoute = o => esc(o.loc) + " → " + esc(o.dest);

function ubDriverHTML() {
    const active = ubActive ? `<div class="sec-h">Pesanan aktif</div>
        <div class="grp tr-live">
            <div class="tr-live-top"><span class="tr-badge">Uber</span><b>${esc(ubActive.name)}</b><small>${ubRoute(ubActive)}</small></div>
            <div class="tr-live-row"><span>No. HP</span><b>${esc(ubActive.num)}</b></div>
            <div class="tr-live-row"><span>Tarif</span><b>${trRp(ubActive.cost)}</b></div>
            <button class="btn" data-act="ub-done">Selesaikan pesanan</button>
        </div>` : "";
    const list = UB_ORDERS.length
        ? `<div class="grp">${UB_ORDERS.map(o => `<div class="row ub-order">
              <div class="tr-ic ub-ic">${svg("pin")}</div>
              <div class="grow"><b>${esc(o.name)}</b><div class="sub">${ubRoute(o)}</div></div>
              <button class="vh-btn ub-accept" data-act="ub-accept" data-id="${o.cust}">${trRp(o.cost)} · Terima</button></div>`).join("")}</div>`
        : `<div class="ub-empty"><span class="ub-live"></span>Belum ada order masuk. Order baru akan muncul di sini.</div>`;
    return `${active}<div class="sec-h"><span class="ub-live"></span>Order masuk (${UB_ORDERS.length})</div>${list}`;
}

function trBodyHTML() {
    if (ubState.st === 1) {
        return `<div class="sec-h">Pesanan aktif</div>
        <div class="grp tr-live">
            <div class="tr-live-top"><span class="tr-badge">Uber</span><b>Mencari driver...</b><small>Driver Uber yang sedang on duty akan melihat pesanan Anda.</small></div>
            <button class="btn danger" data-act="tr-cancel">Batalkan pesanan</button>
        </div>`;
    }
    if (ubState.st === 2) {
        return `<div class="sec-h">Pesanan aktif</div>
        <div class="grp tr-live">
            <div class="tr-live-top"><span class="tr-badge">Uber</span><b>Driver menuju lokasi Anda</b><small>Tunggu di lokasi penjemputan.</small></div>
        </div>`;
    }
    const d = tr.dest !== null ? UB_DEST.find(x => x.i === tr.dest) : null;
    if (d) {
        return `<div class="sec-h">Konfirmasi pesanan</div>
        <div class="grp">
            <div class="row"><div class="tr-ic" style="background:#e3e3e8;color:#007aff">${svg("pin")}</div>
                <div class="grow"><b>${esc(d.n)}</b><div class="sub">Biaya dibayar dari bank setelah perjalanan selesai</div></div>
                <span class="val">${trRp(d.h)}</span></div>
        </div>
        <div class="grp" style="margin-top:calc(var(--su)*3)">
            <div class="row" data-act="tr-order" style="justify-content:center"><b style="color:#007aff">Pesan Uber</b></div>
            <div class="row" data-act="tr-back" style="justify-content:center"><b style="color:#007aff;font-weight:500">Batal</b></div>
        </div>`;
    }
    const q = tr.q.toLowerCase();
    const dests = UB_DEST.filter(x => !q || x.n.toLowerCase().includes(q));
    return `<div class="sec-h">${q ? "Hasil pencarian" : "Pilih tujuan"}</div>
    <div class="grp">${dests.map(x => `<div class="row" data-act="tr-dest" data-i="${x.i}">
        <div class="tr-ic" style="background:#e3e3e8;color:#007aff">${svg("pin")}</div>
        <div class="grow"><b>${esc(x.n)}</b><div class="sub">Tarif ${trRp(x.h)}</div></div>${svg("chev", "chev")}</div>`).join("") || `<div class="empty">Tujuan tidak ditemukan.</div>`}</div>`;
}

APPS.Trans = {
    title: "Trans",
    init() { emit("phone:uberSync"); },
    render() {
        const driver = ubRole === 1;
        const card = driver
            ? `<div><small>Order masuk</small><b>${UB_ORDERS.length}</b></div><div><small>Saldo bank</small><b>${trRp(bankValue)}</b></div>`
            : `<div><small>Saldo bank</small><b>${trRp(bankValue)}</b></div><div><small>Driver Uber online</small><b>${ubState.online}</b></div>`;
        return `<div class="app light">
            <div class="bigtitle"><span>Trans</span></div>
            <div class="tr-card">${card}</div>
            <div class="search-field">${svg("search")}<input id="trQ" data-in="tr-q" placeholder="Mau ke mana?" value="${esc(tr.q)}"></div>
            <div class="app-scroll">${driver ? ubDriverHTML() : ""}${trBodyHTML()}</div>
        </div>`;
    },
    act(a, el) {
        switch (a) {
            case "tr-dest": tr.dest = Number(el.dataset.i); tr.q = ""; break;
            case "tr-back": tr.dest = null; break;
            case "tr-order": if (tr.dest !== null) { emit("phone:uberOrder", tr.dest); tr.dest = null; return; } break;
            case "tr-cancel": emit("phone:uberCancel"); return;
            case "ub-accept": emit("phone:uberAccept", Number(el.dataset.id)); return;
            case "ub-done": emit("phone:uberComplete"); return;
        }
        refresh();
    },
    input(k, el) { if (k === "tr-q") { tr.q = el.value; refresh(); } }
};

const mk = { q: "" };
APPS.Marketplace = {
    title: "Marketplace",
    render() {
        const q = mk.q.toLowerCase();
        const list = MARKET.filter(m => !q || m.t.toLowerCase().includes(q));
        return `<div class="app light">
            <div class="bigtitle"><span>Marketplace</span></div>
            <div class="search-field">${svg("search")}<input id="mkQ" data-in="mk-q" placeholder="Cari barang" value="${esc(mk.q)}"></div>
            <div class="app-scroll"><div class="grp">${list.map((m, i) => `<div class="mk-card" data-act="mk-buy" data-i="${i}">
                <div class="thumb" style="background:${m.c}">${m.i}</div>
                <div class="grow"><b>${esc(m.t)}</b><small>${esc(m.s)}</small></div><div class="pr">${m.p}</div></div>`).join("") || `<div class="empty">Barang tidak ditemukan.</div>`}</div></div>
        </div>`;
    },
    act(a, el) { if (a === "mk-buy") { const m = MARKET.filter(x => !mk.q || x.t.toLowerCase().includes(mk.q.toLowerCase()))[Number(el.dataset.i)]; toast(m ? "Hubungi " + m.s + " lewat WhatsApp" : "Barang tidak tersedia"); } },
    input(k, el) { if (k === "mk-q") { mk.q = el.value; refresh(); } }
};

APPS["Job Center"] = {
    title: "Job Center",
    render() {
        return `<div class="app light"><div class="bigtitle"><span>Job Center</span></div>
            <div class="app-scroll"><div class="sec-h">Lowongan tersedia</div>
            <div class="grp">${JOBS.map(j => `<div class="row"><div class="grow"><b style="font-weight:600">${esc(j.t)}</b><div class="sub">${esc(j.d)}</div></div>
                <button class="btn" style="width:auto;padding:calc(var(--su)*1.8) calc(var(--su)*3.2);font-size:calc(var(--su)*3.1)" data-act="job-take" data-id="${j.id}">Ambil</button></div>`).join("")}</div>
            </div></div>`;
    },
    act(a, el) {
        if (a === "job-take") {
            const j = JOBS.find(x => x.id === Number(el.dataset.id));
            if (!j) return;
            emit("phone:job", j.id);
            toast("Mengajukan " + j.t + "...");
        }
    }
};

const GPS_WORLD = 1600;
const GPS_K = GPS_WORLD / 6000;
const GPS_FOCUS_SPAN = 650;
const GPS_COL = ["#0a84ff", "#ff9f0a", "#d13030", "#bf5af2", "#5ac8fa"];
const GPS_ICONS = {
    0: '<path d="M12 21s-6-5.6-6-10a6 6 0 0 1 12 0c0 4.4-6 10-6 10z"/><circle cx="12" cy="11" r="2.2"/>',
    1: '<path d="M4 21V9l8-5 8 5v12"/><path d="M9 21v-6h6v6"/><path d="M3 21h18"/>',
    2: '<path d="M21 16v-2l-8-5V3.5a1.5 1.5 0 0 0-3 0V9l-8 5v2l8-2.5V19l-2 1.5V22l3.5-1 3.5 1v-1.5L13 19v-5.5z"/>',
    3: '<path d="M12 3l7 3v5c0 4.5-3 8-7 10-4-2-7-5.5-7-10V6z"/><path d="M12 8.5l1.1 2.3 2.5.3-1.8 1.7.5 2.5-2.3-1.2-2.3 1.2.5-2.5-1.8-1.7 2.5-.3z"/>',
    4: '<rect x="4" y="4" width="16" height="16" rx="3"/><path d="M12 8v8M8 12h8"/>',
    5: '<rect x="5" y="3" width="14" height="18" rx="1"/><path d="M9 3v18M15 3v18"/>',
    6: '<rect x="9" y="3" width="6" height="11" rx="3"/><path d="M5 11a7 7 0 0 0 14 0M12 18v3"/>',
    7: '<path d="M4 15l1.5-5A2 2 0 0 1 7.4 8.6h9.2A2 2 0 0 1 18.5 10L20 15v4h-3v-2H7v2H4z"/><path d="M4 15h16"/>',
    8: '<rect x="3" y="5" width="18" height="14" rx="2"/><circle cx="9" cy="11" r="2"/><path d="M6 16c.5-1.6 1.7-2.5 3-2.5s2.5.9 3 2.5M14 10h4M14 13h4"/>',
    9: '<path d="M12 3l7 3v5c0 4.5-3 8-7 10-4-2-7-5.5-7-10V6z"/><path d="M9 12l2 2 4-4"/>',
    10: '<path d="M5 8h14l-1 12H6z"/><path d="M9 8a3 3 0 0 1 6 0"/>',
    11: '<path d="M4 9l1-5h14l1 5"/><path d="M4 9a2.7 2.7 0 0 0 5.3 0 2.7 2.7 0 0 0 5.4 0A2.7 2.7 0 0 0 20 9"/><path d="M5 12v8h14v-8"/>',
    12: '<path d="M14.7 6.3a4 4 0 0 0-5.4 5.2L3.5 17.3a2 2 0 1 0 3.2 3.2l5.8-5.8a4 4 0 0 0 5.2-5.4l-2.5 2.5-2.2-.4-.4-2.2z"/>',
    13: '<path d="M6 8v8M18 8v8M3 10v4M21 10v4M6 12h12"/>',
    14: '<rect x="4" y="4" width="16" height="16" rx="3"/><circle cx="9" cy="9" r="1"/><circle cx="15" cy="9" r="1"/><circle cx="9" cy="15" r="1"/><circle cx="15" cy="15" r="1"/>',
    15: '<path d="M12 3l2.7 5.6 6.1.9-4.4 4.3 1 6.1L12 17l-5.4 2.9 1-6.1L3.2 9.5l6.1-.9z"/>',
    16: '<path d="M4 11l8-7 8 7"/><path d="M6 10v10h12V10"/><path d="M10 20v-5h4v5"/>',
    17: '<path d="M3 8l9-5 9 5v8l-9 5-9-5z"/><path d="M3 8l9 5 9-5M12 13v8"/>',
    18: '<rect x="3" y="7" width="18" height="13" rx="2"/><path d="M9 7V5a1 1 0 0 1 1-1h4a1 1 0 0 1 1 1v2M3 13h18"/>',
    fs: '<path d="M4 9V4h5M20 9V4h-5M4 15v5h5M20 15v5h-5"/>',
    exit: '<path d="M9 4v5H4M15 4v5h5M9 20v-5H4M15 20v-5h5"/>',
    me: '<circle cx="12" cy="12" r="3"/><path d="M12 3v3M12 18v3M3 12h3M18 12h3"/>',
    prev: '<path d="M15 5l-7 7 7 7"/>',
    next: '<path d="M9 5l7 7-7 7"/>'
};
const gpsIc = n => `<svg class="gps-ic" viewBox="0 0 24 24" aria-hidden="true">${GPS_ICONS[n] || GPS_ICONS[0]}</svg>`;

const gps = {
    cats: [], places: [], cat: 0, sel: -1, marked: -1,
    me: null, inside: false,
    cx: 0, cy: 0, span: 2400, z: 1,
    anim: 0, poll: 0, picker: false, pickTimer: 0, drag: false,
    pin: null
};
let gpsBuf = { cats: [], places: [] };

const gpsPlace = id => gps.places.find(p => p.id === id);
const gpsCatPlaces = () => gps.places.filter(p => p.cat === gps.cat);
const gpsColor = p => GPS_COL[p.cat % GPS_COL.length];

function gpsDistText(p) {
    if (!gps.me || gps.inside) return "";
    const d = Math.hypot(p.x - gps.me.x, p.y - gps.me.y);
    return d < 1000 ? (Math.round(d / 10) * 10) + " m" : (d / 1000).toFixed(1).replace(".", ",") + " km";
}

function gpsApply() {
    const v = $("gpsView"), w = $("gpsWorld");
    if (!v || !w) return;
    const vw = v.clientWidth, vh = v.clientHeight;
    if (!vw || !vh) return;
    const z = Math.min(vw, vh) / (gps.span * GPS_K);
    gps.z = z;
    const px = (gps.cx + 3000) * GPS_K, py = (3000 - gps.cy) * GPS_K;
    w.style.transform = `translate(${(vw / 2 - px * z).toFixed(1)}px,${(vh / 2 - py * z).toFixed(1)}px) scale(${z.toFixed(4)})`;
    w.style.setProperty("--iz", (1 / z).toFixed(4));
}

function gpsFly(cx, cy, span, ms) {
    cancelAnimationFrame(gps.anim);
    span = Math.max(250, Math.min(6000, span));
    if (!ms) { gps.cx = cx; gps.cy = cy; gps.span = span; gpsApply(); return; }
    const a = { cx: gps.cx, cy: gps.cy, ls: Math.log(gps.span) };
    const b = { cx, cy, ls: Math.log(span) };
    const dist = Math.hypot(b.cx - a.cx, b.cy - a.cy);
    const top = Math.log(6000) - Math.max(a.ls, b.ls);
    const hop = Math.max(0, Math.min(top, Math.log(Math.max(dist * 1.4, 1)) - Math.max(a.ls, b.ls)));
    const t0 = performance.now();
    const step = now => {
        const t = Math.min(1, (now - t0) / ms);
        const e = t < .5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2;
        gps.cx = a.cx + (b.cx - a.cx) * e;
        gps.cy = a.cy + (b.cy - a.cy) * e;
        gps.span = Math.exp(a.ls + (b.ls - a.ls) * e + hop * Math.sin(Math.PI * e));
        gpsApply();
        if (t < 1) gps.anim = requestAnimationFrame(step);
    };
    gps.anim = requestAnimationFrame(step);
}

function gpsFit(ms) {
    const v = $("gpsView");
    const pts = gpsCatPlaces().map(p => ({ x: p.x, y: p.y }));
    if (!pts.length) {
        if (gps.me && !gps.inside) gpsFly(gps.me.x, gps.me.y, 2400, ms);
        else gpsFly(0, 0, 6000, ms);
        return;
    }
    if (gps.me && !gps.inside) pts.push({ x: gps.me.x, y: gps.me.y });
    const xs = pts.map(q => q.x), ys = pts.map(q => q.y);
    const minx = Math.min(...xs), maxx = Math.max(...xs), miny = Math.min(...ys), maxy = Math.max(...ys);
    const vw = (v && v.clientWidth) || 1, vh = (v && v.clientHeight) || 1, m = Math.min(vw, vh);
    const need = Math.max((maxx - minx) * m / vw, (maxy - miny) * m / vh);
    gpsFly((minx + maxx) / 2, (miny + maxy) / 2, need * 1.3 + 350, ms);
}

function gpsDrawPins() {
    const box = $("gpsPins");
    if (!box) return;
    box.innerHTML = gpsCatPlaces().map(p =>
        `<div class="gps-pin${p.id === gps.sel ? " sel" : ""}${p.id === gps.marked ? " mk" : ""}" data-act="gps-pin" data-id="${p.id}" ` +
        `style="left:${((p.x + 3000) / 60).toFixed(3)}%;top:${((3000 - p.y) / 60).toFixed(3)}%;--c:${gpsColor(p)}">${gpsIc(p.icon)}<i></i></div>`
    ).join("");
}

function gpsDrawList() {
    const box = $("gpsList");
    if (!box) return;
    const items = gpsCatPlaces();
    if (!gps.places.length) { box.innerHTML = `<div class="gps-empty">Memuat lokasi...</div>`; return; }
    if (!items.length) { box.innerHTML = `<div class="gps-empty">Belum ada lokasi di kategori ini</div>`; return; }
    box.innerHTML = items.map(p =>
        `<div class="gps-row${p.id === gps.sel ? " sel" : ""}${p.id === gps.marked ? " mk" : ""}" data-act="gps-pick" data-id="${p.id}" style="--c:${gpsColor(p)}">` +
        `<span class="gps-ico">${gpsIc(p.icon)}</span>` +
        `<span class="gps-nm"><b>${esc(p.name)}</b>${p.desc ? `<small>${esc(p.desc)}</small>` : ""}</span>` +
        `<span class="gps-dist" data-id="${p.id}">${gpsDistText(p)}</span></div>`
    ).join("");
}

function gpsDrawCat() {
    const nm = $("gpsCatName"), hd = $("gpsCat");
    if (nm) nm.textContent = gps.cats[gps.cat] || "GPS";
    if (hd) hd.classList.toggle("open", gps.picker);
    const cnt = $("gpsCatCount");
    if (cnt) cnt.textContent = gps.cats.length > 1 ? (gps.cat + 1) + " / " + gps.cats.length : "";
}

function gpsMarkStyle() {
    document.querySelectorAll(".gps-pin, .gps-row").forEach(el => {
        const id = Number(el.dataset.id);
        el.classList.toggle("sel", id === gps.sel);
        el.classList.toggle("mk", id === gps.marked);
    });
    const mk = $("gpsMark"), un = $("gpsUnmark");
    if (mk) mk.disabled = gps.sel < 0 || gps.sel === gps.marked;
    if (un) un.disabled = gps.marked === -1;
}

function gpsUpdateMe() {
    const el = $("gpsMe");
    if (!el) return;
    if (!gps.me || gps.inside) { el.style.display = "none"; return; }
    el.style.display = "";
    el.style.left = ((gps.me.x + 3000) / 60).toFixed(3) + "%";
    el.style.top = ((3000 - gps.me.y) / 60).toFixed(3) + "%";
    el.style.setProperty("--rot", (-gps.me.a) + "deg");
    document.querySelectorAll(".gps-dist").forEach(d => {
        const p = gpsPlace(Number(d.dataset.id));
        if (p) d.textContent = gpsDistText(p);
    });
}

function gpsPointAt(clientX, clientY) {
    const v = $("gpsView");
    const r = v.getBoundingClientRect();
    const sx = (clientX - r.left) * (v.clientWidth / r.width);
    const sy = (clientY - r.top) * (v.clientHeight / r.height);
    const pu = gps.z * GPS_K;
    return {
        x: gps.cx + (sx - v.clientWidth / 2) / pu,
        y: gps.cy - (sy - v.clientHeight / 2) / pu
    };
}

function gpsDrawRoute() {
    const mk = $("gpsClick");
    if (!mk) return;
    if (!gps.pin) { mk.style.display = "none"; return; }
    mk.style.display = "";
    mk.style.left = ((gps.pin.x + 3000) / 60).toFixed(3) + "%";
    mk.style.top = ((3000 - gps.pin.y) / 60).toFixed(3) + "%";
}

function gpsBuild(first) {
    gpsDrawPins(); gpsDrawList(); gpsDrawCat(); gpsUpdateMe(); gpsMarkStyle();
    gpsDrawRoute();
    if (!first) return;
    gpsBindMap();
    requestAnimationFrame(() => {
        if (gps.me && !gps.inside) gpsFly(gps.me.x, gps.me.y, 2400, 0);
        else gpsFit(0);
    });
}

function gpsSelect(id) {
    const p = gpsPlace(id);
    if (!p) return;
    gps.sel = id;
    gpsMarkStyle();
    const row = document.querySelector(`.gps-row[data-id="${id}"]`);
    if (row && row.scrollIntoView) row.scrollIntoView({ block: "nearest", behavior: "smooth" });
    gpsFly(p.x, p.y, GPS_FOCUS_SPAN, 950);
}

function gpsCatStep(d) {
    const n = gps.cats.length;
    if (n < 2) return;
    gps.cat = (gps.cat + d + n) % n;
    gps.sel = -1;
    gpsDrawPins(); gpsDrawList(); gpsDrawCat(); gpsMarkStyle();
    gpsFit(800);
    gpsPickerKeep();
}

function gpsPickerKeep() {
    clearTimeout(gps.pickTimer);
    if (!gps.picker) return;
    gps.pickTimer = setTimeout(() => { gps.picker = false; gpsDrawCat(); }, 4500);
}

function gpsSetFull(on) {
    const ph = $("phone");
    if (!ph) return;
    ph.classList.toggle("gps-full", !!on);
    const b = document.querySelector(".gps-fs");
    if (b) b.innerHTML = gpsIc(on ? "exit" : "fs");
    requestAnimationFrame(gpsApply);
}

let gpsDrag = null, gpsWinBound = false;
function gpsBindMap() {
    const v = $("gpsView");
    if (!v) return;
    v.addEventListener("mousedown", e => {
        if (e.target.closest(".gps-btn") || e.button !== 0) return;
        gpsDrag = { x: e.clientX, y: e.clientY, cx: gps.cx, cy: gps.cy, moved: false };
    });
    v.addEventListener("wheel", e => {
        e.preventDefault();
        gpsFly(gps.cx, gps.cy, gps.span * (e.deltaY > 0 ? 1.3 : 0.77), 200);
    }, { passive: false });
    v.addEventListener("click", e => {
        if (gps.drag || e.button !== 0) return;
        if (e.target.closest("[data-act]")) return;
        const p = gpsPointAt(e.clientX, e.clientY);
        if (Math.abs(p.x) > 3000 || Math.abs(p.y) > 3000) return;
        gps.pin = p;
        gpsDrawRoute();
        emit("phone:gpsClick", Math.round(p.x), Math.round(p.y));
    });
    if (gpsWinBound) return;
    gpsWinBound = true;
    window.addEventListener("mousemove", e => {
        const d = gpsDrag;
        if (!d) return;
        const dx = e.clientX - d.x, dy = e.clientY - d.y;
        if (!d.moved && Math.hypot(dx, dy) < 4) return;
        if (!d.moved) cancelAnimationFrame(gps.anim);
        d.moved = true;
        const pu = gps.z * GPS_K;
        gps.cx = d.cx - dx / pu;
        gps.cy = d.cy + dy / pu;
        gpsApply();
    });
    window.addEventListener("mouseup", () => {
        if (gpsDrag && gpsDrag.moved) { gps.drag = true; setTimeout(() => { gps.drag = false; }, 0); }
        gpsDrag = null;
    });
}

function gpsStartPoll() {
    clearInterval(gps.poll);
    gps.poll = setInterval(() => {
        if (currentApp !== "GPS") { clearInterval(gps.poll); gps.poll = 0; return; }
        emit("phone:gpsSync");
    }, 1000);
}

APPS.GPS = {
    title: "GPS",
    init() { gpsStartPoll(); },
    render() {
        return `<div class="app dark gps-app"><div class="gps-root">
            <div class="gps-mapcol"><div id="gpsView" class="gps-view">
                <div id="gpsWorld" class="gps-world">
                    <img class="gps-img" src="assets/gta_map.jpg" draggable="false" alt="">
                    <div id="gpsPins"></div>
                    <div id="gpsClick" class="gps-click" style="display:none"></div>
                    <div id="gpsMe" class="gps-me" style="display:none"><i></i><svg viewBox="0 0 24 24"><path d="M12 2.5l7 18-7-4.6-7 4.6z"/></svg></div>
                </div>
                <button class="gps-btn gps-fs" data-act="gps-fs" aria-label="Layar penuh">${gpsIc("fs")}</button>
                <button class="gps-btn gps-loc" data-act="gps-me" aria-label="Posisi saya">${gpsIc("me")}</button>
            </div></div>
            <div class="gps-side">
                <div id="gpsCat" class="gps-cat">
                    <button class="gps-arr" data-act="gps-prev" aria-label="Sebelumnya">${gpsIc("prev")}</button>
                    <div class="gps-catbox" data-act="gps-cattoggle"><span class="gps-lb">[</span><b id="gpsCatName">GPS</b><span class="gps-lb">]</span><small id="gpsCatCount"></small></div>
                    <button class="gps-arr" data-act="gps-next" aria-label="Berikutnya">${gpsIc("next")}</button>
                </div>
                <div id="gpsList" class="gps-list"></div>
                <div class="gps-actions">
                    <button id="gpsMark" class="btn" data-act="gps-mark" disabled>Tandai Map</button>
                    <button id="gpsUnmark" class="btn danger" data-act="gps-unmark" disabled>Hapus Checkpoint</button>
                </div>
            </div>
        </div></div>`;
    },
    after() { gpsBuild(true); },
    act(a, el) {
        if (gps.drag) return;
        if (a === "gps-fs") gpsSetFull(!$("phone").classList.contains("gps-full"));
        else if (a === "gps-me") { if (gps.me && !gps.inside) gpsFly(gps.me.x, gps.me.y, 1500, 800); else toast("Posisi tidak tersedia di dalam interior"); }
        else if (a === "gps-cattoggle") { gps.picker = !gps.picker; gpsDrawCat(); gpsPickerKeep(); }
        else if (a === "gps-prev") gpsCatStep(-1);
        else if (a === "gps-next") gpsCatStep(1);
        else if (a === "gps-pick" || a === "gps-pin") gpsSelect(Number(el.dataset.id));
        else if (a === "gps-mark") {
            if (gps.sel < 0) return;
            emit("phone:gpsMark", gps.sel);
        }
        else if (a === "gps-unmark") {
            if (gps.marked !== -1) emit("phone:gpsUnmark");
            gps.pin = null; gpsDrawRoute();
        }
    }
};

const srch = { q: "" };
const LAUNCH = ["AirDrop", "Bank", "Spotify", "Phone", "WhatsApp", "Contacts", "X", "Yellow", "Marketplace", "Camera", "Gallery", "Settings", "Vehicle", "Trans", "YouTube", "GPS"];
APPS.Search = {
    title: "Cari",
    render() {
        const q = srch.q.toLowerCase();
        const list = LAUNCH.filter(n => !q || n.toLowerCase().includes(q));
        return `<div class="app cari-app">
            <div class="bigtitle"><span>Cari</span></div>
            <div class="search-field" style="background:#2c2c2e;color:#8e8e93">${svg("search")}<input id="srQ" data-in="sr-q" placeholder="Cari aplikasi" value="${esc(srch.q)}"></div>
            <div class="app-scroll">${list.map(n => `<div class="srow" data-act="sr-open" data-n="${n}"><span class="ic-box" style="background:${colorOf(n)}">${esc(n[0])}</span><span>${esc(n)}</span></div>`).join("")}</div>
        </div>`;
    },
    act(a, el) { if (a === "sr-open") openApp(el.dataset.n); },
    input(k, el) { if (k === "sr-q") { srch.q = el.value; refresh(); } }
};

const YT_MARKUP = `
        <div class="yt-app">

            <div id="ytTop" class="yt-top">
                <div class="yt-brand">
                    <svg class="yt-logo" viewBox="0 0 28 20"><rect width="28" height="20" rx="5" fill="#ff0000"/><path d="M11 5.5v9l8-4.5z" fill="#fff"/></svg>
                    <span>YouTube</span>
                </div>
                <div class="yt-actions">
                    <button onclick="toast('Cast belum tersedia')"><svg viewBox="0 0 24 24" class="yt-ic"><path d="M3 8V6a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2v12a2 2 0 0 1-2 2h-5"/><path d="M3 12a9 9 0 0 1 9 9M3 16a5 5 0 0 1 5 5"/><circle cx="3.5" cy="20.5" r=".8" fill="currentColor"/></svg></button>
                    <button onclick="toast('Belum ada notifikasi')"><svg viewBox="0 0 24 24" class="yt-ic"><path d="M6 17V11a6 6 0 0 1 12 0v6l1.5 2h-15z"/><path d="M10 21h4"/></svg></button>
                    <button onclick="ytOpenSearch()"><svg viewBox="0 0 24 24" class="yt-ic"><circle cx="11" cy="11" r="6.5"/><path d="M16 16l5 5"/></svg></button>
                </div>
                <div class="yt-searchrow">
                    <button onclick="ytCloseSearch()"><svg viewBox="0 0 24 24" class="yt-ic"><path d="M15 5l-7 7 7 7"/></svg></button>
                    <input id="ytInput" placeholder="Telusuri judul video atau channel"
                           onkeydown="if(event.key==='Enter') ytSearch()">
                    <button onclick="ytSearch()"><svg viewBox="0 0 24 24" class="yt-ic"><circle cx="11" cy="11" r="6.5"/><path d="M16 16l5 5"/></svg></button>
                </div>
            </div>

            <div class="yt-chips">
                <button class="yt-tab yt-compass" onclick="toast('Jelajahi belum tersedia')"><svg viewBox="0 0 24 24" class="yt-ic"><circle cx="12" cy="12" r="9"/><path d="M15.5 8.5l-2 5-5 2 2-5z"/></svg></button>
                <button class="yt-tab active" data-tab="all" onclick="ytTab('all')">Semua</button>
            </div>

            <div id="ytFeed" class="yt-feed">
                <div id="ytPlayer" class="yt-player hidden"></div>
                <div id="ytResults" class="yt-results"></div>
            </div>


        </div>
`;
APPS.YouTube = {
    title: "YouTube",
    render() { return `<div class="app app-yt">${YT_MARKUP}</div>`; }
};

const ALIAS = { "Messages": "WhatsApp", "Music": "Spotify", "Job center": "Job Center" };

let YT_API_KEY = "";
let ytKeyPart = ["", ""];
const YT_REGION = "ID";

const YT_TABS = {
    all:   {},
    music: { cat: "10" },
    live:  { live: true },
    game:  { cat: "20" },
    fun:   { cat: "24" }
};

let ytTabNow = "all";
let ytReq = 0;

const ytCache = {};
const YT_CACHE_MS = 10 * 60 * 1000;

async function ytApi(endpoint, params) {
    params.key = YT_API_KEY;

    const url = "https://www.googleapis.com/youtube/v3/" + endpoint +
        "?" + new URLSearchParams(params).toString();

    const hit = ytCache[url];
    if (hit && Date.now() - hit.t < YT_CACHE_MS) return hit.data;

    const res = await fetch(url);
    const data = await res.json();

    if (data.error) throw new Error(data.error.message || "API error");

    ytCache[url] = { t: Date.now(), data: data };
    return data;
}


function ytCount(n) {
    n = Number(n);
    if (!Number.isFinite(n)) return "";

    const f = (v, unit) => {
        const t = v >= 10 ? Math.round(v) : Math.round(v * 10) / 10;
        return String(t).replace(".", ",") + " " + unit;
    };

    if (n >= 1e9) return f(n / 1e9, "M");
    if (n >= 1e6) return f(n / 1e6, "jt");
    if (n >= 1e3) return f(n / 1e3, "rb");
    return String(n);
}

function ytAgo(iso) {
    const sec = (Date.now() - new Date(iso).getTime()) / 1000;
    if (!Number.isFinite(sec) || sec < 60) return "baru saja";

    const units = [
        [31536000, "tahun"], [2592000, "bulan"], [86400, "hari"],
        [3600, "jam"], [60, "menit"]
    ];

    for (const [size, name] of units) {
        if (sec >= size) return Math.floor(sec / size) + " " + name + " yang lalu";
    }
    return "baru saja";
}

function ytSeconds(iso) {
    const m = /^PT(?:(\d+)H)?(?:(\d+)M)?(?:(\d+)S)?$/.exec(iso || "");
    if (!m) return 0;
    return (+m[1] || 0) * 3600 + (+m[2] || 0) * 60 + (+m[3] || 0);
}

function ytDuration(sec) {
    if (!sec) return "";
    const h = Math.floor(sec / 3600);
    const m = Math.floor((sec % 3600) / 60);
    const s = sec % 60;
    return h ? h + "." + pad2(m) + "." + pad2(s) : m + "." + pad2(s);
}


function ytPickThumb(snippet) {
    const t = (snippet && snippet.thumbnails) || {};
    return (t.maxres || t.standard || t.high || t.medium || t.default || {}).url || "";
}

async function ytFetchVideos(ids) {
    ids = ids.filter(Boolean);
    if (!ids.length) return [];

    const data = await ytApi("videos", {
        part: "snippet,status,contentDetails,statistics",
        id: ids.join(",")
    });
    return data.items || [];
}

async function ytPrepare(videos) {
    const items = videos
        .filter(v => !v.status || v.status.embeddable !== false)
        .map(v => {
            const sec = ytSeconds(v.contentDetails && v.contentDetails.duration);
            const live = v.snippet.liveBroadcastContent === "live";

            return {
                type: "video",
                id: v.id,
                title: v.snippet.title,
                channel: v.snippet.channelTitle,
                channelId: v.snippet.channelId,
                thumb: ytPickThumb(v.snippet),
                avatar: "",
                views: v.statistics ? v.statistics.viewCount : null,
                published: v.snippet.publishedAt,
                duration: ytDuration(sec),
                live: live,
                short: !live && sec > 0 && sec <= 60
            };
        });

    const channelIds = [...new Set(items.map(i => i.channelId))].slice(0, 50);

    if (channelIds.length) {
        try {
            const data = await ytApi("channels", {
                part: "snippet",
                id: channelIds.join(",")
            });

            const avatars = {};
            (data.items || []).forEach(c => {
                const t = c.snippet.thumbnails || {};
                avatars[c.id] = (t.default || t.medium || {}).url || "";
            });

            items.forEach(i => { i.avatar = avatars[i.channelId] || ""; });
        } catch (e) {}
    }

    return items;
}

function ytChannelItem(c) {
    const t = c.snippet.thumbnails || {};

    return {
        type: "channel",
        id: c.id.channelId,
        title: c.snippet.channelTitle || c.snippet.title,
        thumb: (t.medium || t.default || {}).url || ""
    };
}


function ytMessage(text) {
    const list = $("ytResults");
    if (list) list.textContent = text;
}

function ytCommand(frame, func, args) {
    try {
        frame.contentWindow.postMessage(
            JSON.stringify({ event: "command", func: func, args: args || [] }),
            "*"
        );
    } catch (e) {}
}

let ytStoppedAt = 0;
const YT_STOP_GUARD_MS = 800;

let ytPlayNo = 0;
function ytFrameSrc(id, muted) {
    return "http://cef/ui_phone/yt.html?v=" + encodeURIComponent(id) +
        "&autoplay=1&mute=" + (muted ? 1 : 0) + "&controls=0&rel=0&enablejsapi=1&r=" + (++ytPlayNo);
}

function ytPlay(id) {
    const box = $("ytPlayer");

    if (!box || !/^[\w-]{11}$/.test(String(id))) return;
    if (Date.now() - ytStoppedAt < YT_STOP_GUARD_MS) return;

    const prevFrame = box.querySelector("iframe");
    if (prevFrame) ytSilence(prevFrame);
    ytReleasePlayer(box);

    pPause();
    const ph = $("phone");
    if (ph) ph.classList.add("yt-vid");

    const frame = document.createElement("iframe");
    frame.dataset.vid = String(id);
    frame.setAttribute("sandbox", "allow-scripts allow-same-origin allow-presentation allow-forms");
    frame.src = ytFrameSrc(id, false);
    frame.allow = "autoplay; encrypted-media; picture-in-picture; fullscreen";
    frame.referrerPolicy = "strict-origin-when-cross-origin";

    const shield = document.createElement("div");
    shield.className = "yt-shield";
    shield.style.cssText = "position:absolute;inset:0;z-index:1;background:transparent;";
    ["click", "pointerdown", "pointerup", "touchstart", "touchend", "mousedown", "mouseup"].forEach(ev =>
        shield.addEventListener(ev, e => { e.stopPropagation(); e.preventDefault(); }, { passive: false }));

    const sndBtn = ytCtrlBtn("yt-sndbtn", YT_SND_IC, () => {
        const f = box.querySelector("iframe");
        if (!f || !f.dataset.vid) return;
        f.src = ytFrameSrc(f.dataset.vid, false);
        ytSoundOn(f);
    });
    sndBtn.setAttribute("aria-label", "Nyalakan suara");

    box.append(frame, shield,
        ytCtrlBtn("yt-closebtn", YT_CLOSE_IC, () => ytStop()),
        sndBtn,
        ytCtrlBtn("yt-fsbtn", YT_FS_IC, () => ytFullToggle()));
    box.classList.remove("hidden");
    const app = document.querySelector(".app-yt");
    if (app) app.classList.add("yt-playing");

    const feed = $("ytFeed");
    if (feed) feed.scrollTop = 0;
}

const YT_SND_IC = '<svg viewBox="0 0 24 24"><path d="M4 9h4l5-4v14l-5-4H4z"/><path d="M16.5 8.5a5 5 0 0 1 0 7M19 6a8.5 8.5 0 0 1 0 12"/></svg>';

const YT_SILENCE_MS = 150;

function ytSilence(frame) {
    ytCommand(frame, "mute");
    ytCommand(frame, "setVolume", [0]);
    ytCommand(frame, "pauseVideo");
}

function ytReleasePlayer(box) {
    const old = box.querySelector("iframe");
    if (old) old.src = "about:blank";
    box.innerHTML = "";
}

function ytSoundOn(frame) {
    ytCommand(frame, "setVolume", [100]);
    ytCommand(frame, "unMute");
    ytCommand(frame, "playVideo");
}

const YT_FS_IC = '<svg viewBox="0 0 24 24"><path d="M4 9V4h5M20 9V4h-5M4 15v5h5M20 15v5h-5"/></svg>';
const YT_EXIT_IC = '<svg viewBox="0 0 24 24"><path d="M9 4v5H4M15 4v5h5M9 20v-5H4M15 20v-5h5"/></svg>';
const YT_CLOSE_IC = '<svg viewBox="0 0 24 24"><path d="M6 6l12 12M18 6L6 18"/></svg>';

function ytCtrlBtn(cls, html, fn) {
    const b = document.createElement("button");
    b.className = cls;
    b.innerHTML = html;
    b.addEventListener("click", e => { e.stopPropagation(); fn(); });
    return b;
}

function ytSetFull(on) {
    const ph = $("phone");
    if (!ph) return;
    ph.classList.toggle("yt-full", !!on);
    const b = document.querySelector(".yt-fsbtn");
    if (b) b.innerHTML = on ? YT_EXIT_IC : YT_FS_IC;
}

function ytFullToggle() {
    const ph = $("phone");
    ytSetFull(!(ph && ph.classList.contains("yt-full")));
}

function ytStop() {
    ytStoppedAt = Date.now();
    const box = $("ytPlayer");
    if (box) {
        const old = box.querySelector("iframe");
        if (old) ytSilence(old);
        box.classList.add("hidden");
    }
    const ph = $("phone");
    if (ph) ph.classList.remove("yt-vid");
    ytSetFull(false);

    setTimeout(ytRebuild, YT_SILENCE_MS);
}

function ytRebuild() {
    const c = $("appContent");
    if (!c || currentApp !== "YouTube") return;
    c.innerHTML = APPS.YouTube.render();
    ytInit();
}

function ytEl(tag, className, text) {
    const el = document.createElement(tag);
    if (className) el.className = className;
    if (text !== undefined) el.textContent = text;
    return el;
}

function ytVideoCard(item) {
    const card = ytEl("div", "yt-card");
    card.addEventListener("click", () => ytPlay(item.id));

    const thumb = ytEl("div", "yt-thumb");
    const img = ytEl("img");
    const ytThumbs = [
        `https://i.ytimg.com/vi/${item.id}/hqdefault.jpg`,
        `https://img.youtube.com/vi/${item.id}/hqdefault.jpg`,
        `https://i.ytimg.com/vi/${item.id}/mqdefault.jpg`
    ];
    let ytThumbTry = 0;
    img.referrerPolicy = "no-referrer";
    img.src = ytThumbs[0];
    img.onerror = () => {
        ytThumbTry++;
        if (ytThumbTry < ytThumbs.length) img.src = ytThumbs[ytThumbTry];
        else img.style.visibility = "hidden";
    };
    img.alt = "";
    thumb.append(img);

    if (item.live) {
        thumb.append(ytEl("span", "yt-dur yt-live", "LIVE"));
    } else if (item.duration) {
        thumb.append(ytEl("span", "yt-dur", item.duration));
    }

    const meta = ytEl("div", "yt-meta");

    const avatar = ytEl("img", "yt-avatar");
    avatar.src = item.avatar;
    avatar.alt = "";

    const parts = [item.channel];
    if (item.views !== null && item.views !== undefined) {
        parts.push(ytCount(item.views) + " x ditonton");
    }
    if (item.published) parts.push(ytAgo(item.published));

    const text = ytEl("div", "yt-text");
    text.append(ytEl("b", "", item.title), ytEl("span", "", parts.join(" · ")));

    meta.append(avatar, text, ytEl("i", "yt-dots", "⋮"));
    card.append(thumb, meta);
    return card;
}

function ytChannelRow(item) {
    const row = ytEl("div", "yt-channel");
    row.addEventListener("click", () => ytLoadChannel(item.id, item.title));

    const img = ytEl("img");
    img.src = item.thumb;
    img.alt = "";

    const text = ytEl("div", "yt-text");
    text.append(ytEl("b", "", item.title), ytEl("span", "", "Channel"));

    row.append(img, text);
    return row;
}

function ytShortsShelf(shorts) {
    const shelf = ytEl("div", "yt-shorts");
    const head = ytEl("div", "yt-shorts-head");

    head.innerHTML =
        '<svg viewBox="0 0 24 24" class="yt-shorts-ic"><rect x="5" y="2" width="14" height="20" rx="5" fill="#ff0033"/><path d="M10 8l5 4-5 4z" fill="#fff"/></svg>';
    head.append(ytEl("b", "", "Shorts"));

    const row = ytEl("div", "yt-shorts-row");

    shorts.forEach(item => {
        const c = ytEl("div", "yt-short");
        c.addEventListener("click", () => ytPlay(item.id));

        const img = ytEl("img");
        img.src = item.thumb;
        img.alt = "";

        const views = ytEl("span", "yt-short-views",
            item.views !== null ? ytCount(item.views) + " x ditonton" : "");

        c.append(img, views, ytEl("b", "", item.title));
        row.append(c);
    });

    shelf.append(head, row);
    return shelf;
}

function ytRenderFeed(items, label, withBack) {
    const list = $("ytResults");
    if (!list) return;

    list.textContent = "";

    if (label) {
        const head = ytEl("div", "yt-label");

        if (withBack) {
            const back = ytEl("button", "yt-back", "‹ Beranda");
            back.addEventListener("click", () => ytLoadHome());
            head.append(back);
        }

        head.append(ytEl("span", "", label));
        list.append(head);
    }

    const shorts = items.filter(i => i.type === "video" && i.short);
    const main = items.filter(i => !(i.type === "video" && i.short));

    if (!main.length && !shorts.length) {
        list.textContent = "Tidak ada hasil.";
        return;
    }

    main.forEach((item, idx) => {
        list.append(item.type === "channel" ? ytChannelRow(item) : ytVideoCard(item));

        if (idx === 1 && shorts.length >= 2) list.append(ytShortsShelf(shorts));
    });

    if (main.length < 2 && shorts.length >= 2) list.append(ytShortsShelf(shorts));
}

async function ytLoadHome(tab) {
    if (tab) ytTabNow = tab;

    if (!YT_API_KEY) {
        return ytMessage("Kunci YouTube belum diterima dari server. Tutup lalu buka lagi HP.");
    }

    const token = ++ytReq;
    ytMessage("Memuat...");

    try {
        const cfg = YT_TABS[ytTabNow] || {};
        let videos;

        if (cfg.live) {
            const s = await ytApi("search", {
                part: "snippet",
                type: "video",
                eventType: "live",
                videoEmbeddable: "true",
                regionCode: YT_REGION,
                order: "viewCount",
                maxResults: 20
            });
            videos = await ytFetchVideos((s.items || []).map(v => v.id.videoId));
        } else {
            const params = {
                part: "snippet,status,contentDetails,statistics",
                chart: "mostPopular",
                regionCode: YT_REGION,
                maxResults: 30
            };
            if (cfg.cat) params.videoCategoryId = cfg.cat;

            const data = await ytApi("videos", params);
            videos = data.items || [];
        }

        const items = await ytPrepare(videos);
        if (token !== ytReq) return;

        ytRenderFeed(items, "", false);
    } catch (e) {
        if (token === ytReq) ytMessage("Gagal memuat: " + e.message);
    }
}

function ytTab(tab) {
    document.querySelectorAll(".yt-tab[data-tab]").forEach(btn => {
        btn.classList.toggle("active", btn.dataset.tab === tab);
    });

    ytCloseSearch(true);
    ytLoadHome(tab);
}

function ytOpenSearch() {
    $("ytTop")?.classList.add("searching");
    $("ytInput")?.focus();
}

function ytCloseSearch(skipReload) {
    const top = $("ytTop");
    const input = $("ytInput");

    if (!top || !top.classList.contains("searching")) return;

    top.classList.remove("searching");
    if (input) input.value = "";

    if (skipReload !== true) ytLoadHome();
}

async function ytSearch() {
    const input = $("ytInput");
    const query = input ? input.value.trim() : "";

    if (!query) return;

    if (!YT_API_KEY) {
        return ytMessage("Kunci YouTube belum diterima dari server. Tutup lalu buka lagi HP.");
    }

    const token = ++ytReq;
    ytMessage("Mencari...");

    try {
        const data = await ytApi("search", {
            part: "snippet",
            type: "video,channel",
            maxResults: 20,
            q: query
        });

        const entries = (data.items || [])
            .filter(v => v.id && (v.id.videoId || v.id.channelId));

        const videos = await ytFetchVideos(
            entries.filter(v => v.id.videoId).map(v => v.id.videoId)
        );
        const prepared = await ytPrepare(videos);

        const byId = {};
        prepared.forEach(i => { byId[i.id] = i; });

        const items = entries
            .map(v => v.id.channelId ? ytChannelItem(v) : byId[v.id.videoId])
            .filter(Boolean);

        if (token !== ytReq) return;

        ytRenderFeed(items, 'Hasil untuk "' + query + '"', false);
    } catch (e) {
        if (token === ytReq) ytMessage("Gagal mencari: " + e.message);
    }
}

async function ytLoadChannel(channelId, name) {
    const token = ++ytReq;
    ytMessage("Memuat channel...");

    try {
        const data = await ytApi("search", {
            part: "snippet",
            type: "video",
            videoEmbeddable: "true",
            order: "date",
            maxResults: 20,
            channelId: channelId
        });

        const videos = await ytFetchVideos(
            (data.items || []).map(v => v.id.videoId)
        );
        const items = await ytPrepare(videos);

        if (token !== ytReq) return;

        ytRenderFeed(items, name, true);
    } catch (e) {
        if (token === ytReq) ytMessage("Gagal memuat channel: " + e.message);
    }
}

function ytInit() {
    ytTabNow = "all";
    ytLoadHome("all");
}


function formatTemp(value) {
    const n = Number(value);
    return Number.isFinite(n) ? Math.round(n) + "°" : String(value);
}

function weatherIconFor(condition) {
    const c = String(condition || "").toLowerCase();

    if (/storm|thunder/.test(c)) return "⛈️";
    if (/rain|drizzle|shower/.test(c)) return "🌧️";
    if (/snow/.test(c)) return "❄️";
    if (/fog|mist|haze|smog|sand/.test(c)) return "🌫️";
    if (/overcast|cloudy/.test(c) && !/partly|mostly/.test(c)) return "☁️";
    if (/partly|mostly|cloud/.test(c)) return "⛅";
    if (/night|moon/.test(c)) return "🌙";
    return "☀️";
}

function weatherFromId(id) {
    id = Number(id);

    if ([8, 16].includes(id)) return "Thunderstorm";
    if ([4, 7, 12, 15].includes(id)) return "Cloudy";
    if ([9].includes(id)) return "Foggy";
    if ([2, 3].includes(id)) return "Hazy";
    if ([19].includes(id)) return "Sandstorm";
    if ([1, 5, 10].includes(id)) return "Mostly Sunny";
    return "Sunny";
}

function setWeather(data) {
    if (data === null || typeof data !== "object") {
        data = { temp: data };
    }

    if (data.temp !== undefined && data.temp !== null) {
        setText("weatherTemp", formatTemp(data.temp));
    }

    if (data.condition !== undefined && data.condition !== null) {
        setText("weatherCond", String(data.condition));
        setText("weatherIcon", weatherIconFor(data.condition));
    }

    if (data.high !== undefined || data.low !== undefined) {
        const high = data.high !== undefined ? formatTemp(data.high) : "--";
        const low = data.low !== undefined ? formatTemp(data.low) : "--";
        setText("weatherHL", "H:" + high + " L:" + low);
    }
}

function setWeatherId(id, temp, high, low) {
    setWeather({ temp: temp, condition: weatherFromId(id), high: high, low: low });
}


function refresh() {
    const app = APPS[currentApp];
    const c = $("appContent");
    if (!app || !c) return;
    if (currentApp === "YouTube" && c.querySelector(".app-yt")) return;
    if (currentApp === "GPS" && c.querySelector(".gps-root")) return;
    const keep = {};
    c.querySelectorAll("input[id]").forEach(i => { keep[i.id] = i.value; });
    const focusId = document.activeElement && document.activeElement.id;
    const scrollEl = c.querySelector(".app-scroll");
    const scrollTop = scrollEl ? scrollEl.scrollTop : 0;

    c.innerHTML = app.render();

    Object.keys(keep).forEach(id => { const el = $(id); if (el) el.value = keep[id]; });
    const sc = c.querySelector(".app-scroll");
    if (sc) sc.scrollTop = scrollTop;
    if (app.after) app.after();
    const root = c.querySelector(".app");
    const sb = $("sb");
    if (sb) sb.classList.toggle("dark-text", !!(root && root.classList.contains("light")));
    if (focusId && focusId !== "appContent") {
        const f = $(focusId);
        if (f && /INPUT|TEXTAREA/.test(f.tagName)) {
            f.focus();
            try { const L = f.value.length; f.setSelectionRange(L, L); } catch (e) {}
        }
    }
}

(function bindAppEvents() {
    const c = $("appContent");
    c.addEventListener("click", e => {
        const el = e.target.closest("[data-act]");
        const app = APPS[currentApp];
        if (el && app && app.act) app.act(el.dataset.act, el, e);
    });
    c.addEventListener("input", e => {
        const app = APPS[currentApp];
        if (e.target.dataset && e.target.dataset.in && app && app.input) app.input(e.target.dataset.in, e.target, e);
    });
    c.addEventListener("keydown", e => {
        if (e.key !== "Enter") return;
        const app = APPS[currentApp];
        if (e.target.dataset && e.target.dataset.enter && app && app.act) {
            e.preventDefault();
            app.act(e.target.dataset.enter, e.target, e);
        }
    });
})();

document.addEventListener("keydown", e => {
    if (currentApp !== "Phone" || ph.call) return;
    const a = document.activeElement;
    if (a && /INPUT|TEXTAREA/.test(a.tagName)) return;
    if (/^[0-9*#]$/.test(e.key)) { if (ph.num.length < 20) ph.num += e.key; refresh(); }
    else if (e.key === "Backspace") { ph.num = ph.num.slice(0, -1); refresh(); }
    else if (e.key === "Enter") phCall(ph.num);
});

let currentApp = null;
const phoneState = { locked: true, app: null };

function updateVisibility() {
    const phone = $("phone");
    const locked = phoneState.locked;
    const appOn = !locked && !!phoneState.app;
    phone.classList.toggle("locked", locked);
    phone.classList.toggle("app-open", appOn);
    phone.classList.toggle("on-home", !locked && !appOn);
    $("lock").classList.toggle("hidden", !locked);
    $("appview").classList.toggle("hidden", !appOn);
    if (!appOn && $("sb")) $("sb").classList.remove("dark-text");
}

function openApp(name) {
    const key = ALIAS[name] || name;
    const app = APPS[key];
    if (!app) { toast("Aplikasi belum tersedia"); return; }
    if (key !== "YouTube") ytStop();
    if (key !== "GPS") gpsSetFull(false);
    phoneState.locked = false;
    phoneState.app = key;
    currentApp = key;
    $("appview").classList.toggle("yt-mode", key === "YouTube");
    $("phone").classList.toggle("cam-mode", key === "Camera");
    $("appview").classList.toggle("cam-mode", key === "Camera");
    if (app.init) app.init();
    updateVisibility();
    refresh();
    if (key === "YouTube") ytInit();
    emit("phone:appOpened", key);
}

function closeApp() {
    gl.pick = false;
    ytStop();
    ytSetFull(false);
    gpsSetFull(false);
    if (!phoneState.app) return;
    phoneState.app = null;
    currentApp = null;
    $("appContent").innerHTML = "";
    $("appview").classList.remove("yt-mode");
    $("phone").classList.remove("cam-mode");
    $("appview").classList.remove("cam-mode");
    updateVisibility();
    emit("phone:appClosed");
}

function renderLock() {
    $("lock").innerHTML = `
        <div class="lock-wall"><img class="lock-wp" src="${esc(wpSrc())}" alt=""></div>
        <div class="lock-dim"></div>
        <div class="lock-date" id="lockDate"></div>
        <div class="lock-time" id="lockTime">00:00</div>
        <div class="lock-notifs" id="lockNotifs"></div>
        <button class="lock-btn l" id="lockFlash" aria-label="Senter">${svg("bolt")}</button>
        <button class="lock-btn r" id="lockCam" aria-label="Kamera">${svg("cam")}</button>
        <div class="lock-hint" id="lockHint">Geser ke atas untuk membuka</div>`;
    renderLockNotifs();

    let y0 = null;
    const L = $("lock");
    L.addEventListener("pointerdown", e => {
        if (e.target.closest(".lock-btn")) return;
        y0 = e.clientY;
    });
    L.addEventListener("pointerup", e => {
        if (y0 === null) return;
        const dy = e.clientY - y0;
        y0 = null;
        if (dy < -30) unlockPhone();
    });
    L.addEventListener("pointercancel", () => { y0 = null; });
    L.addEventListener("click", e => {
        if (e.target.closest("#lockHint")) unlockPhone();
        if (e.target.closest("#lockFlash")) e.target.closest("#lockFlash").classList.toggle("on");
        if (e.target.closest("#lockCam")) { openApp("Camera"); }
    });
}

function renderLockNotifs() {
    const box = $("lockNotifs");
    if (!box) return;
    box.innerHTML = notifs.map(n => `<div class="notif">
        <div class="notif-ic">${svg("chat")}</div>
        <div class="notif-tx">
            <div class="notif-h"><b>${esc(n.app)}</b><span>${esc(n.t)}</span></div>
            <b class="notif-t">${esc(n.title)}</b>
            <p>${esc(n.body)}</p>
        </div></div>`).join("");
}

function unlockPhone() {
    phoneState.locked = false;
    updateVisibility();
}

function addNotif(app, title, body) {
    notifs.unshift({ app, title, body, t: nowHM() });
    notifs = notifs.slice(0, 4);
    renderLockNotifs();
    if (!phoneState.locked && currentApp !== app) showBanner(app, title, body);
}

let bannerTimer = null;
let bannerApp = null;
function showBanner(app, title, body) {
    const b = $("banner");
    if (!b) return;
    bannerApp = app;
    $("bnApp").textContent = app;
    $("bnText").textContent = title + ": " + body;
    b.classList.add("show");
    clearTimeout(bannerTimer);
    bannerTimer = setTimeout(() => b.classList.remove("show"), 3500);
}
$("banner").addEventListener("click", () => { if (bannerApp) openApp(bannerApp); $("banner").classList.remove("show"); });

function receiveMessage(name, text, num) {
    const dn = String(num || "").replace(/\D/g, "");
    if (dn && waIsBlocked(dn)) return;
    let c = (dn && chats.find(x => (x.num || "").replace(/\D/g, "") === dn)) || chats.find(x => x.name.toLowerCase() === String(name).toLowerCase());
    if (!c) {
        c = { id: "c" + Date.now(), name: String(name), num: fmtNum(num || ""), unread: 0, msgs: [] };
    } else {
        chats.splice(chats.indexOf(c), 1);
    }
    chats.unshift(c);
    c.msgs.push({ me: false, ...waMsgFrom(text), tm: nowHM() });
    c.seen = nowHM();
    const viewing = currentApp === "WhatsApp" && wa.chat === c.id;
    if (viewing) emit("phone:waRead", waDigits(c.num));
    if (!viewing) c.unread = (c.unread || 0) + 1;
    addNotif("WhatsApp", c.name, waPreview(text));
    if (currentApp === "WhatsApp") refresh();
}

function showPhone() {
    $("phone").classList.remove("hidden");
    updateVisibility();
    emit("phone:visibility", true);
}

function hidePhone() {
    closeApp();
    pPause();
    phoneState.locked = true;
    updateVisibility();
    $("phone").classList.add("hidden");
    emit("phone:close");
}

function togglePhone() {
    if ($("phone").classList.contains("hidden")) showPhone();
    else hidePhone();
}

function goHome() {
    if (phoneState.locked) unlockPhone();
    else if (phoneState.app) closeApp();
    else hidePhone();
}
$("homeBtn").addEventListener("click", goHome);

document.addEventListener("visibilitychange", () => {
    if (document.hidden) ytStop();
});

let toastTimer;
function toast(message) {
    const el = $("toast");
    if (!el) return;
    el.textContent = String(message);
    el.classList.add("show");
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => el.classList.remove("show"), 2200);
}

const DATE_LOCALE = "en-US";

let timeMode = "real";
let gameTime = { h: 0, m: 0 };
let dateOverride = null;

function updateDate() {
    let day, weekday;
    if (dateOverride) {
        day = dateOverride.day;
        weekday = dateOverride.weekday;
    } else {
        const now = new Date();
        day = now.getDate();
        weekday = now.toLocaleDateString(DATE_LOCALE, { weekday: "long" });
    }
    const wd = String(weekday || "");
    setText("calDay", wd.toUpperCase());
    setText("calDate", String(day));
    setText("lockDate", wd.charAt(0).toUpperCase() + wd.slice(1).toLowerCase() + ", " + day);
}

function updateClock() {
    let h, m;
    if (timeMode === "game") { h = gameTime.h; m = gameTime.m; }
    else { const now = new Date(); h = now.getHours(); m = now.getMinutes(); }
    const t = pad2(h) + ":" + pad2(m);
    setText("clock", t);
    setText("sbTime", t);
    setText("lockTime", t);
    updateDate();
}

function setGameTime(h, m) {
    h = Number(h);
    m = Number(m);
    if (!Number.isFinite(h) || !Number.isFinite(m)) return;
    gameTime = { h: Math.min(23, Math.max(0, Math.floor(h))), m: Math.min(59, Math.max(0, Math.floor(m))) };
    timeMode = "game";
    updateClock();
}

function useRealTime() {
    timeMode = "real";
    updateClock();
}

function setDate(day, weekday) {
    dateOverride = (day === undefined || day === null) ? null : { day, weekday: weekday || "" };
    updateDate();
}

setInterval(() => {
    const t = pTrack();
    if (player.playing && t) {
        const pos = pPos(), dur = pDur();
        if (dur > 0 && pos >= dur - 0.05) {
            if (player.repeat) pStart(0); else pNext();
        }
    }
    const id = t ? t.id : null;
    if (id !== player.lastId) {
        player.lastId = id;
        if (currentApp === "Spotify") refresh();
    }
    spUpdate();
    if (currentApp === "Phone" && ph.call && ph.call.start) setText("pcTime", mmss((Date.now() - ph.call.start) / 1000));
}, 400);

function updateBankView() {
    setText("bankBalance", "$" + bankValue.toLocaleString("en-US"));
}

window.NexvorinPhone = {
    openApp,
    closeApp,
    notify(msg) { toast(msg); },

    show: showPhone,
    hide: hidePhone,
    toggle: togglePhone,

    setTime: setGameTime,
    useRealTime,
    setDate,

    setBank(amount) {
        bankValue = Number(amount || 0);
        updateBankView();
        if (currentApp === "Bank") refresh();
    },

    setPlayerName(name) {
        me.name = String(name);
    },

    setPlayerNumber(num) {
        me.num = fmtNum(num);
        if (currentApp) refresh();
    },

    setContacts(list) {
        if (!Array.isArray(list)) return;
        contacts = list.map(c => ({ name: String(c.name), num: fmtNum(c.num) }));
        
        if (currentApp === "Contacts") refresh();
    },

    setNearby(list) {
        if (!Array.isArray(list)) return;
        nearby = list.map(x => ({ id: Number(x.id) || 0, name: String(x.name || "") }));
        if (currentApp === "AirDrop") refresh();
    },

    receiveMessage(name, text, num) { receiveMessage(name, text, num); },

    addNotification(app, title, body) { addNotif(String(app), String(title), String(body)); },

    callStatus(state) {
        if (!ph.call) return;
        if (state === "connected") {
            ph.call.status = "connected";
            ph.call.start = Date.now();
        } else {
            toast(state === "failed" ? "Panggilan gagal" : "Panggilan berakhir");
            phCallEnded();
        }
        if (currentApp === "Phone") refresh();
    },

    setWeather,
    setWeatherId
};

const digitsOf = v => String(v || "").replace(/\D/g, "");
function hhmm(stamp) {
    const d = new Date(Number(stamp) * 1000);
    return String(d.getHours()).padStart(2, "0") + ":" + String(d.getMinutes()).padStart(2, "0");
}

function ensureCallOverlay() {
    let o = $("callOverlay");
    if (o) return o;
    o = document.createElement("div");
    o.id = "callOverlay";
    o.className = "call-overlay hidden";
    o.innerHTML = '<div class="co-name"></div><div class="co-sub">Panggilan masuk...</div>' +
        '<div class="co-acts"><button class="co-btn co-no" data-co="0" aria-label="Tolak">&times;</button>' +
        '<button class="co-btn co-yes" data-co="1" aria-label="Jawab">&#10003;</button></div>';
    o.addEventListener("click", e => {
        const b = e.target.closest("[data-co]");
        if (b) emit("phone:answer", Number(b.dataset.co));
    });
    const screen = $("screen");
    if (screen) screen.appendChild(o);
    return o;
}
function updateCallOverlay() {
    const o = ensureCallOverlay();
    if (!o) return;
    if (ph.incoming) {
        o.querySelector(".co-name").textContent = ph.incoming.name;
        o.classList.remove("hidden");
    } else {
        o.classList.add("hidden");
    }
}

function bindCefEvents() {
    if (!window.cef || typeof window.cef.on !== "function") {
        console.log("[PHONE] CEF event belum tersedia.");
        return false;
    }

    const on = (name, spec, fn) => {
        const decode = decodeArgs(spec);
        window.cef.on(name, (...raw) => {
            try { fn(...decode(raw)); }
            catch (e) { console.error("[PHONE]", name, e); }
        });
    };

    on("phone:show", "", showPhone);
    on("phone:ytKeyA", "t", s => { ytKeyPart[0] = s; YT_API_KEY = ytKeyPart.join(""); });
    on("phone:ytKeyB", "t", s => { ytKeyPart[1] = s; YT_API_KEY = ytKeyPart.join(""); });
    on("phone:hide", "", hidePhone);
    on("phone:toggle", "", togglePhone);
    on("phone:openApp", "t", name => openApp(name));
    on("phone:closeApp", "", closeApp);
    on("phone:notify", "t", msg => toast(msg));

    on("phone:setTime", "i,i", (h, m) => setGameTime(h, m));
    on("phone:useRealTime", "", useRealTime);
    on("phone:setDate", "i,t", (day, weekday) => setDate(day, weekday));

    on("phone:setWeather", "i,t,i,i", (temp, condition, high, low) => setWeather({ temp, condition, high, low }));
    on("phone:setWeatherId", "i,i,i,i", (id, temp, high, low) => setWeatherId(id, temp, high, low));

    on("phone:setBank", "i", amount => window.NexvorinPhone.setBank(amount));
    on("phone:setPlayerName", "t", name => window.NexvorinPhone.setPlayerName(name));
    on("phone:setPlayerNumber", "t", num => window.NexvorinPhone.setPlayerNumber(num));
    on("phone:setShareContact", "i", v => { air.on = !!v; if (currentApp === "AirDrop") refresh(); });
    on("phone:setAirplane", "i", v => { stg.air = !!v; applyAirUI(); if (currentApp === "Settings") refresh(); });
    on("phone:receiveMessage", "t,t,t", (name, text, num) => receiveMessage(name, text, num));
    on("phone:presence", "t,i,t", (num, online, seen) => waSetPresence(num, online, seen));
    on("phone:readReceipt", "t", num => waMarkRead(num));
    on("phone:waTick", "t,i", (num, lvl) => waApplyTick(num, lvl));
    on("phone:waState", "t,i,i", (num, du, ru) => waApplyState(num, du, ru));
    on("phone:waUnread", "t,i", (num, cnt) => waApplyUnread(num, cnt));
    on("phone:waBio", "t,t", (num, bio) => { waBioMap[waDigits(num)] = bio; if (currentApp === "WhatsApp") refresh(); });
    on("phone:waAv", "t,i,i", (num, mid, big) => waAvIn(num, mid, big));
    on("phone:waHidden", "t,i", (num, hidden) => waApplyHidden(num, hidden));

    on("phone:waMeta", "i,i", (mid, parts) => {
        const m = waMediaEntry(mid);
        m.parts = parts;
        if (parts < 0) m.missing = true;
        if (parts === 0) m.data = "";
        waMaybeDone(mid);
        if (currentApp === "WhatsApp") refresh();
        else xRenderSoon();
    });
    on("phone:waChunkIn", "i,i,t", (mid, idx, text) => {
        const m = waMediaEntry(mid);
        if (!(idx in m.got)) { m.got[idx] = text; m.n++; }
        waMaybeDone(mid);
    });
    on("phone:waStatusClear", "", () => { stories.length = 0; waMyPosts.length = 0; });
    on("phone:waStatusItem", "t,i,i,i,i,i,i,i,i,i,i", (owner, pid, kind, bg, mid, capMid, likes, liked, viewers, posted, seen) => {
        const num = waDigits(owner);
        const rec = {
            pid, owner: num, num, viewed: seen > 0, type: kind === 1 ? "img" : "text", bg: WA_BGS[bg] || WA_BGS[0],
            mid, cap: capMid, likes, liked: !!liked, viewers, posted, time: hhmm(posted)
        };
        if (num === waDigits(me.num)) { waMyPosts.push({ ...rec, name: me.name || "Saya", own: true }); return; }
        stories.push({ ...rec, name: phFindName(num) || fmtNum(num) });
    });
    on("phone:waStatusCommit", "", () => {
        waMyPosts.sort((a, b) => a.posted - b.posted);
        stories.sort((a, b) => a.owner === b.owner ? a.posted - b.posted : a.owner.localeCompare(b.owner));
        if (currentApp === "WhatsApp") refresh();
    });
    on("phone:notifyApp", "t,t,t", (app, title, body) => addNotif(app, title, body));

    on("phone:xMe", "i", uid => {
        xs.me = uid;
        emit("phone:xDmList");
        if (currentApp === "X" && xs.tab === "profile" && !xs.view) xLoadProfile(uid);
    });
    on("phone:xRefresh", "", () => {
        if (currentApp === "X" && !xs.composer && !xs.view && xs.tab === "home") emit("phone:xList", xs.feed);
        if (currentApp === "X" && !xs.composer && xs.view && xs.view.t === "dm") emit("phone:xDmThread", xs.view.uid);
        if (currentApp === "X" && xs.tab === "chat") emit("phone:xDmList");
    });
    on("phone:xFeedClear", "i", scope => { xBuf[XKEY[scope]] = []; });
    on("phone:xDmClear", "", () => { xBuf.dm = []; });
    on("phone:xDmItem", "i,i,i,t", (uid, avm, lastp, name) => { xBuf.dm.push({ uid, avm, lastp, name }); });
    on("phone:xDmCommit", "", () => {
        xLive.dm = xBuf.dm; xBuf.dm = [];
        xs.hasDm = xLive.dm.length > 0;
        xRenderSoon();
    });
    on("phone:xDmHead", "i,i,i,t", (uid, avm, follow, name) => {
        xLive.dmHead = { uid, avm, follow: !!follow, name };
        xRenderSoon();
    });
    on("phone:xDmMsgClear", "i", () => { xBuf.dmMsgs = []; });
    on("phone:xDmMsg", "i,i,i,i,i", (uid, mine, tm, im, posted) => { xBuf.dmMsgs.push({ mine: !!mine, tm, im, posted }); });
    on("phone:xDmMsgCommit", "i", uid => {
        xLive.dmMsgs = xBuf.dmMsgs; xLive.dmUid = uid; xBuf.dmMsgs = [];
        xRenderSoon();
    });
    on("phone:xFeedItem", "i,i,i,i,i,i,i,i,i,t,i,i,i", (scope, pid, uid, tm, im, age, likes, comments, flags, name, avm, bgc, views) => {
        const k = XKEY[scope];
        if (!k) return;
        xBuf[k].push({ pid, uid, name, tm, im, age, likes, comments, liked: !!(flags & 1), following: !!(flags & 2), mine: !!(flags & 4), avm, bg: bgc, views });
    });
    on("phone:xFeedCommit", "i", scope => {
        const k = XKEY[scope];
        if (!k) return;
        xLive[k] = xBuf[k];
        xBuf[k] = [];
        xRenderSoon();
    });
    on("phone:xProfile", "i,i,i,i,i,t,i", (uid, followers, following, posts, flags, name, avm) => {
        xLive.profile = { uid, followers, following, posts, isMe: !!(flags & 1), isFollow: !!(flags & 2), theyFollow: !!(flags & 4), name, avm };
        xRenderSoon();
    });
    on("phone:xUserClear", "i", mode => { xBuf.users[mode] = []; });
    on("phone:xUserItem", "i,i,i,t,i", (mode, uid, flags, name, avm) => {
        if (xBuf.users[mode]) xBuf.users[mode].push({ uid, name, isFollow: !!(flags & 1), isMe: !!(flags & 2), avm });
    });
    on("phone:xUserCommit", "i", mode => {
        xLive.users[mode] = xBuf.users[mode] || [];
        xBuf.users[mode] = [];
        xRenderSoon();
    });
    on("phone:xCmtClear", "i", pid => { xBuf.cmts = []; xBuf.cmtPid = pid; });
    on("phone:xCmtItem", "i,i,i,i,i,i,t", (pid, cid, uid, tm, age, mine, name) => {
        xBuf.cmts.push({ pid, cid, uid, tm, age, mine: !!mine, name });
    });
    on("phone:xCmtCommit", "i", pid => {
        xLive.cmts = xBuf.cmts;
        xLive.cmtPid = pid;
        xBuf.cmts = [];
        xRenderSoon();
    });
    on("phone:xActClear", "", () => { xBuf.act = []; });
    on("phone:xActItem", "i,i,i,i,t", (kind, uid, pid, age, name) => {
        xBuf.act.push({ kind, uid, pid, age, name });
    });
    on("phone:xActCommit", "", () => {
        xLive.act = xBuf.act;
        xBuf.act = [];
        xRenderSoon();
    });

    on("phone:callState", "i,t,t,i", (st, name, num, elapsed) => {
        if (st === 0) {
            const inc = ph.incoming;
            ph.incoming = null;
            if (ph.call) phCallEnded();
            else if (inc) { waLogCall("miss", inc, 0); if (currentApp === "Phone") refresh(); }
        } else if (st === 1) {
            ph.call = { num, name: name || num, status: "dialing", start: 0 };
            ph.incoming = null;
        } else if (st === 2) {
            ph.incoming = { num, name: name || num };
            ph.call = null;
            const phoneEl = $("phone");
            if (phoneEl && phoneEl.classList.contains("hidden")) showPhone();
        } else if (st === 3) {
            const wasIncoming = !!ph.incoming;
            ph.incoming = null;
            ph.call = { num, name: name || num, status: "connected", start: Date.now() - elapsed * 1000, incoming: wasIncoming };
        }
        updateCallOverlay();
        if (currentApp === "Phone") refresh();
    });

    on("phone:historyClear", "", () => { chats = []; });
    on("phone:historyAdd", "i,t,t,t,i", (me, num, name, body, stamp) => {
        const d = digitsOf(num);
        let c = chats.find(x => digitsOf(x.num) === d);
        if (!c) {
            c = { id: "n" + d, name: name || num, num, unread: 0, msgs: [] };
            chats.push(c);
        }
        c.name = name || c.name;
        c.msgs.push({ me: !!me, ...waMsgFrom(body), tm: hhmm(stamp), st: me ? "sent" : undefined, ts: stamp });
    });

    on("phone:bankHistoryClear", "", () => { bankLog.length = 0; });
    on("phone:bankHistoryAdd", "i,t,i,i", (dir, name, amount, stamp) => {
        bankLog.push({ to: name, amt: amount, t: hhmm(stamp), pending: false, in: dir === 1 });
    });
    on("phone:transferResult", "i,t", (ok, msg) => {
        if (bankLog[0] && bankLog[0].pending) {
            if (ok) bankLog[0].pending = false;
            else bankLog.shift();
        }
        toast(msg);
        if (currentApp === "Bank") refresh();
    });

    on("phone:callLogClear", "", () => { callLog.length = 0; });
    on("phone:callLogAdd", "i,t,t,i,i", (type, name, num, stamp, dur) => {
        callLog.push({ name: name || num, num, type: ["out", "in", "miss"][type] || "miss", t: hhmm(stamp), stamp, dur: dur || 0 });
    });

    let ctBuf = [];
    on("phone:contactClear", "", () => { ctBuf = []; });
    on("phone:contactAdd", "t,t", (name, num) => { ctBuf.push({ name, num }); });
    on("phone:contactCommit", "", () => window.NexvorinPhone.setContacts(ctBuf));

    on("phone:jobClear", "", () => { JOBS.length = 0; });
    on("phone:jobAdd", "i,t,t", (idx, title, desc) => { JOBS.push({ id: idx, t: title, d: desc }); });
    on("phone:jobCommit", "", () => { if (currentApp === "Job Center") refresh(); });

    on("phone:gpsReset", "", () => { gpsBuf = { cats: [], places: [] }; });
    on("phone:gpsCat", "i,t", (i, name) => { gpsBuf.cats[i] = name; });
    on("phone:gpsAdd", "i,i,i,i,i,t", (id, cat, icon, x, y, name) => { gpsBuf.places.push({ id, cat, icon, x, y, name, desc: "" }); });
    on("phone:gpsDesc", "i,t", (id, desc) => { const p = gpsBuf.places.find(q => q.id === id); if (p) p.desc = desc; });
    on("phone:gpsCommit", "", () => {
        gps.cats = gpsBuf.cats.filter(c => c != null);
        gps.places = gpsBuf.places;
        if (gps.cat >= gps.cats.length) gps.cat = 0;
        if (gps.sel >= 0 && !gpsPlace(gps.sel)) gps.sel = -1;
        if (currentApp === "GPS") gpsBuild(false);
    });
    on("phone:gpsPos", "i,i,i,i,i", (x, y, a, marked, inside) => {
        const first = !gps.me;
        gps.me = { x, y, a };
        gps.inside = !!inside;
        const changed = marked !== gps.marked;
        if (changed) {
            const was = gps.marked;
            gps.marked = marked;
            if (currentApp === "GPS") gpsMarkStyle();
            if (currentApp === "GPS" && marked >= 0) { const p = gpsPlace(marked); if (p) toast("Checkpoint: " + p.name); }
            else if (currentApp === "GPS" && was !== -1 && marked === -1) toast("Checkpoint dihapus");
        }
        if (currentApp !== "GPS") return;
        gpsUpdateMe();
        if (first && !gps.inside) gpsFly(x, y, 2400, 600);
    });

    on("phone:vehClear", "", () => { vehBuf = []; });
    on("phone:vehAdd", "i,t,t,i,i,i", (slot, name, plat, locked, fuel, spawned) => {
        vehBuf.push({ slot, nama: name, plat, kunci: !!locked, bbm: fuel, spawned: !!spawned });
    });
    on("phone:vehCommit", "", () => {
        VEH = vehBuf; vehBuf = [];
        if (vh.sel !== null && !vhOf(vh.sel)) vh.sel = null;
        if (currentApp === "Vehicle") refresh();
    });

    on("phone:uberDestClear", "", () => { ubBuf = []; });
    on("phone:uberDestAdd", "i,t,i", (idx, name, fare) => { ubBuf.push({ i: idx, n: name, h: fare }); });
    on("phone:uberDestCommit", "", () => { UB_DEST = ubBuf; ubBuf = []; if (currentApp === "Trans") refresh(); });
    on("phone:uberState", "i,i", (st, online) => { ubState.st = st; ubState.online = online; if (currentApp === "Trans") refresh(); });
    on("phone:uberDriver", "t,t,i,i", (name, veh, rating, total) => { ubDrv = { name, veh, rating, total }; if (currentApp === "Trans") refresh(); });
    on("phone:uberRevClear", "", () => { ubRevBuf = []; });
    on("phone:uberRev", "i,i,t", (k, stars, author) => { ubRevBuf[k] = { stars, author, text: "" }; });
    on("phone:uberRevText", "i,i,t", (k, p, t) => { if (ubRevBuf[k]) ubRevBuf[k].text += t; });
    on("phone:uberRevCommit", "", () => { UB_REVIEWS = ubRevBuf.filter(Boolean); ubRevBuf = []; if (currentApp === "Trans") refresh(); });
    on("phone:rateAsk", "t", name => { ubRate = { name, stars: 0, text: "" }; if (currentApp === "Trans") refresh(); });
    on("phone:rateDone", "", () => { ubRate = null; if (currentApp === "Trans") refresh(); });
    on("phone:uberRole", "i", v => { ubRole = v ? 1 : 0; if (currentApp === "Trans") refresh(); });
    on("phone:uberOrderClear", "", () => { ubOrdBuf = []; });
    on("phone:uberOrderAdd", "i,t,t,t,t,i", (cust, name, num, loc, dest, cost) => { ubOrdBuf.push({ cust, name, num, loc, dest, cost }); });
    on("phone:uberOrderCommit", "", () => {
        const before = UB_ORDERS.length;
        UB_ORDERS = ubOrdBuf; ubOrdBuf = [];
        if (ubRole === 1 && UB_ORDERS.length > before) toast("Order Uber baru masuk");
        if (currentApp === "Trans") refresh();
    });
    on("phone:uberActive", "i,t,t,t,t,i", (cust, name, num, loc, dest, cost) => {
        ubActive = cust >= 0 ? { cust, name, num, loc, dest, cost } : null;
        if (currentApp === "Trans") refresh();
    });

    on("phone:adClear", "", () => { ylBuf = []; });
    on("phone:adItem", "i,t,t", (slot, issuer, num) => { ylBuf.push({ slot, issuer, num, parts: [] }); });
    on("phone:adLine", "i,i,t", (slot, part, text) => { const a = ylBuf.find(x => x.slot === slot); if (a) a.parts[part] = text; });
    on("phone:adCommit", "", () => {
        YL_LIST = ylBuf.map(a => ({ slot: a.slot, issuer: a.issuer, num: a.num, text: a.parts.join("") }));
        ylBuf = [];
        if (currentApp === "Yellow") refresh();
    });
    on("phone:adCooldown", "i", s => {
        if (s > ylCooldown) yl.draft = "";
        ylCooldown = s;
        if (currentApp === "Yellow") refresh();
    });

    let nbBuf = [];
    on("phone:nearbyClear", "", () => { nbBuf = []; });
    on("phone:nearbyAdd", "i,t", (id, name) => { nbBuf.push({ id, name }); });
    on("phone:nearbyCommit", "", () => window.NexvorinPhone.setNearby(nbBuf));

    emit("phone:ready");
    return true;
}

wpApply();
applyAirUI();
renderLock();
updateClock();
setInterval(updateClock, 1000);
updateVisibility();

if (!bindCefEvents()) {
    let tries = 0;
    const cefTimer = setInterval(() => {
        tries++;
        if (bindCefEvents() || tries >= 20) clearInterval(cefTimer);
    }, 500);
}
