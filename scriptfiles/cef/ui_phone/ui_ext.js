
const UB_FREE_FARE = 250;
const ub2 = { dest: "", pending: null };
let ubDrv = null;
let ylSheet = null;
let ubRevBuf = [];
let UB_REVIEWS = [];
let ubRate = null;

function waApplyTick(num, lvl) {
    const d = digitsOf(num);
    const c = chats.find(x => digitsOf(x.num) === d);
    if (!c) return;
    c.msgs.forEach(m => {
        if (!m.me) return;
        if (lvl >= 3) m.st = "read";
        else if (lvl >= 2 && m.st === "sent") m.st = "delivered";
    });
    if (currentApp === "WhatsApp") refresh();
}
const YL_TONES = ["#FFFBEA", "#FFF4CC", "#FFFFFF", "#FFF8DC", "#FDF6E3", "#FFFAE6", "#FEF3D0"];
const ylToneOf = s => YL_TONES[[...String(s)].reduce((a, c) => a + c.charCodeAt(0), 0) % YL_TONES.length];
const ub2Digits = s => String(s || "").replace(/\D/g, "");
const ub2Clean = s => String(s || "").replace(/[{}%]/g, " ").replace(/\s+/g, " ").trim().slice(0, 32);


function ub2ConfirmHTML() {
    const p = ub2.pending;
    return `<div class="ub-card">
        <small>Konfirmasi pesanan</small>
        <div class="ub-cf-to"><span class="ub-dot"></span><b>${esc(p.n)}</b></div>
        <div class="ub-cf-row"><span>Tarif</span><b>${trRp(p.h)}</b></div>
        <div class="ub-cf-row"><span>Pembayaran</span><b>Saldo bank</b></div>
        <button class="ub-go" data-act="ub2-order">Pesan Uber</button>
        <button class="ub-ghost" data-act="ub2-cancel">Batal</button>
    </div>`;
}

function ub2WaitHTML() {
    return `<div class="ub-card ub-wait">
        <div class="ub-spin"></div>
        <b>Mencari driver...</b>
        <small>Driver Uber yang sedang on duty akan melihat pesanan Anda.</small>
        <button class="ub-ghost" data-act="tr-cancel">Batalkan pesanan</button>
    </div>`;
}

function ub2DriverCardHTML() {
    const d = ubDrv || { name: "Driver Uber", veh: "Mobil Uber", rating: 0, total: 0 };
    const rate = d.rating ? (d.rating / 10).toFixed(1) : "Baru";
    const revs = UB_REVIEWS.length
        ? UB_REVIEWS.map(r => `<div class="ub-rev">
            <div class="ub-rev-top"><div class="ub-rev-av">${esc(initials(r.author))}</div>
                <div class="ub-grow"><b>${esc(r.author)}</b>
                <small class="ub-rev-st">${"★".repeat(r.stars)}${"☆".repeat(5 - r.stars)}</small></div></div>
            ${r.text ? `<p>${esc(r.text)}</p>` : ""}
        </div>`).join("")
        : `<div class="ub-empty">Belum ada ulasan untuk driver ini.</div>`;
    return `<div class="ub-card ub-drv">
        <div class="ub-drv-top">${av(d.name, "big")}<div><b>${esc(d.name)}</b><small>${esc(d.veh)}</small></div></div>
        <div class="ub-stat">
            <div><b>★ ${rate}</b><small>Rating</small></div>
            <div><b>${d.total || 0}</b><small>Ulasan</small></div>
            <div><b>Uber</b><small>Layanan</small></div>
        </div>
        <div class="ub-sec" style="margin-top:0">Ulasan terbaru</div>
        ${revs}
        <div class="ub-live"><span class="ub-pulse"></span>Driver menuju lokasi Anda. Tunggu di titik penjemputan.</div>
    </div>`;
}

function ub2RateHTML() {
    const r = ubRate;
    const stars = [1, 2, 3, 4, 5].map(n => `<button class="ub-star${n <= r.stars ? " on" : ""}" data-act="rt-star" data-n="${n}">★</button>`).join("");
    const label = ["Ketuk bintang untuk menilai", "Sangat buruk", "Kurang", "Cukup", "Bagus", "Sangat bagus"][r.stars];
    return `<div class="ub-card ub-rate">
        <small>Perjalanan selesai</small>
        <b>Beri rating untuk ${esc(r.name)}</b>
        <div class="ub-stars">${stars}</div>
        <div class="ub-star-lbl">${label}</div>
        <textarea class="ub-rt" data-in="rt-text" maxlength="128" rows="3" placeholder="Tulis ulasan (opsional)">${esc(r.text)}</textarea>
        <button class="ub-go" data-act="rt-send">Kirim rating</button>
        <button class="ub-ghost" data-act="rt-skip">Lewati</button>
    </div>`;
}

function ub2DriverListHTML() {
    const active = ubActive ? `<div class="ub-sec">Pesanan aktif</div>
        <div class="ub-card">
            <b>${esc(ubActive.name)}</b>
            <small>${esc(ubActive.loc)} → ${esc(ubActive.dest)}</small>
            <div class="ub-cf-row"><span>Tarif</span><b>${trRp(ubActive.cost)}</b></div>
            <button class="ub-go" data-act="ub-done">Selesaikan pesanan</button>
        </div>` : "";
    const list = UB_ORDERS.length
        ? UB_ORDERS.map(o => `<div class="ub-card">
            <div class="ub-cf-row"><b>${esc(o.name)}</b><b>${trRp(o.cost)}</b></div>
            <small>${esc(o.loc)} → ${esc(o.dest)}</small>
            <button class="ub-go" data-act="ub-accept" data-id="${o.cust}">Terima order</button>
        </div>`).join("")
        : `<div class="ub-empty"><span class="ub-pulse"></span>Belum ada order masuk. Order baru akan muncul di sini.</div>`;
    return `${active}<div class="ub-sec">Order masuk (${UB_ORDERS.length})</div>${list}`;
}

APPS.Trans = {
    title: "Uber",
    init() { emit("phone:uberSync"); },
    render() {
        const driver = ubRole === 1;
        const q = ub2.dest.trim().toLowerCase();
        let body;
        if (driver) body = ub2DriverListHTML();
        else if (ubState.st === 1) body = ub2WaitHTML();
        else if (ubState.st === 2) body = ub2DriverCardHTML();
        else if (ub2.pending) body = ub2ConfirmHTML();
        else {
            const list = UB_DEST.filter(x => !q || x.n.toLowerCase().includes(q));
            const free = q.length >= 3
                ? `<div class="ub-free" data-act="ub2-free">
                    <span class="ub-pin dark">${svg("pin")}</span>
                    <div class="ub-grow"><b>Cari driver ke "${esc(ub2Clean(ub2.dest))}"</b><small>Tarif dihitung setelah perjalanan</small></div>
                    ${svg("chev", "chev")}</div>`
                : "";
            const rows = list.map(x => `<div class="ub-row" data-act="ub2-pick" data-i="${x.i}">
                <span class="ub-pin">${svg("pin")}</span>
                <div class="ub-grow"><b>${esc(x.n)}</b><small>Tarif ${trRp(x.h)}</small></div>
                ${svg("chev", "chev")}</div>`).join("");
            body = `<div class="ub-sec">${q ? "Hasil" : "Tujuan populer"}</div>${free}
                <div class="ub-card ub-list">${rows || `<div class="ub-empty">Pilih tujuan bebas dengan mengetik di atas.</div>`}</div>`;
        }
        return `<div class="app ub-app">
            <div class="ub-head">
                <div class="ub-logo">Uber</div>
                <div class="ub-bal"><small>Saldo bank</small><b>${trRp(bankValue)}</b></div>
            </div>
            <div class="ub-search">${svg("search")}<input id="ub2In" data-in="ub2-dest" maxlength="32" placeholder="Mau ke mana? contoh: Bandara" value="${esc(ub2.dest)}"></div>
            <div class="app-scroll ub-scroll">${!driver && ubRate ? ub2RateHTML() : ""}${body}</div>
        </div>`;
    },
    act(a, el) {
        switch (a) {
            case "ub2-pick": {
                const d = UB_DEST.find(x => x.i === Number(el.dataset.i));
                if (d) ub2.pending = { n: d.n, h: d.h, i: d.i };
                break;
            }
            case "ub2-free": {
                const t = ub2Clean(ub2.dest);
                if (t.length < 3) { toast("Tulis tujuan minimal 3 huruf"); return; }
                emit("phone:uberOrderFree", t);
                ub2.dest = "";
                break;
            }
            case "ub2-cancel": ub2.pending = null; break;
            case "ub2-order": {
                const p = ub2.pending;
                if (!p) return;
                if (p.i !== null) emit("phone:uberOrder", p.i);
                else emit("phone:uberOrderFree", p.n);
                ub2.pending = null;
                ub2.dest = "";
                break;
            }
            case "rt-star": if (ubRate) ubRate.stars = Number(el.dataset.n); break;
            case "rt-send": {
                if (!ubRate) break;
                if (!ubRate.stars) { toast("Pilih bintang dulu"); return; }
                const text = String(ubRate.text || "").replace(/[{}%]/g, " ").replace(/\s+/g, " ").trim().slice(0, 128);
                for (let p = 0; p === 0 || p * 32 < text.length; p++) emit("phone:ratePart", p, text.slice(p * 32, p * 32 + 32));
                emit("phone:rateSubmit", ubRate.stars);
                return;
            }
            case "rt-skip": emit("phone:rateSkip"); ubRate = null; break;
            case "tr-cancel": emit("phone:uberCancel"); break;
            case "ub-accept": emit("phone:uberAccept", Number(el.dataset.id)); break;
            case "ub-done": emit("phone:uberComplete"); break;
        }
        refresh();
    },
    input(k, el) {
        if (k === "ub2-dest") { ub2.dest = el.value; refresh(); }
        if (k === "rt-text") { if (ubRate) ubRate.text = el.value; }
    }
};


function yl2ListHTML() {
    if (!YL_LIST.length) return `<div class="yl-empty">Belum ada iklan yang antre atau tayang.</div>`;
    return YL_LIST.map((a, i) => `<div class="yl-card" style="background:${ylToneOf(a.issuer)}" data-act="yl-open" data-i="${i}">
        <div class="yl-top">${av(a.issuer)}
            <div class="yl-who"><b>${esc(a.issuer)}</b><small>Ph ${esc(a.num)}</small></div>
            <span class="yl-seq">${i + 1}</span>
        </div>
        <p>${esc(a.text)}</p>
        <div class="yl-hint">Ketuk untuk hubungi penjual</div>
    </div>`).join("") + `<div class="yl-foot">Iklan tayang berurutan sekitar 2 menit sekali dan muncul di chat semua pemain.</div>`;
}

function yl2FormHTML() {
    return `<div class="yl-card yl-write">
        <textarea data-in="yl-draft" maxlength="${YL_MAX_LEN}" rows="4" placeholder="Tulis iklan Anda...">${esc(yl.draft)}</textarea>
        <div class="yl-count" id="ylCount">${yl.draft.length}/${YL_MAX_LEN}</div>
    </div>
    <div class="yl-sec">Pratinjau</div>
    <div class="yl-card" style="background:${ylToneOf(me.name || "x")}"><p id="ylPrev">${esc(ylPreview(yl.draft))}</p></div>
    <div class="yl-foot" id="ylCd">${ylCdText()}</div>
    <button class="yl-submit" data-act="yl-submit" ${ylCooldown > 0 ? "disabled" : ""}>Pasang iklan</button>`;
}

function yl2SheetHTML() {
    if (!ylSheet) return "";
    const s = ylSheet;
    return `<div class="yl-scrim" data-act="yl-close"></div>
    <div class="yl-sheet">
        <div class="yl-grab"></div>
        <div class="yl-sh-top">${av(s.issuer, "big")}<div><b>${esc(s.issuer)}</b><small>Ph ${esc(s.num)}</small></div></div>
        <p class="yl-sh-text">${esc(s.text)}</p>
        <button class="yl-act" data-act="yl-save"><span class="yl-circ">${svg("plus")}</span>Tambah kontak</button>
        <button class="yl-act" data-act="yl-wa"><span class="yl-circ wa">${svg("chat")}</span>Chat WhatsApp</button>
        <button class="yl-act" data-act="yl-call"><span class="yl-circ call">${svg("phone")}</span>Telepon</button>
        <button class="yl-cancel" data-act="yl-close">Batal</button>
    </div>`;
}

APPS.Yellow = {
    title: "Yellow",
    init() { emit("phone:adSync"); },
    render() {
        const tab = (t, label) => `<button class="yl-tab${yl.tab === t ? " on" : ""}" data-act="yl-tab" data-t="${t}">${label}</button>`;
        return `<div class="app yl-app">
            <div class="yl-head"><div class="yl-title">Yellow</div><div class="yl-sub">Iklan jual beli warga</div></div>
            <div class="yl-tabs">${tab("pasang", "Pasang iklan")}${tab("iklan", "Iklan")}</div>
            <div class="app-scroll yl-scroll">${yl.tab === "iklan" ? yl2ListHTML() : yl2FormHTML()}</div>
            ${yl2SheetHTML()}
        </div>`;
    },
    act(a, el) {
        switch (a) {
            case "yl-tab": yl.tab = el.dataset.t; break;
            case "yl-open": ylSheet = YL_LIST[Number(el.dataset.i)] || null; break;
            case "yl-close": ylSheet = null; break;
            case "yl-save": {
                const s = ylSheet; ylSheet = null;
                if (!s) break;
                ct.view = "add"; ct.sel = null;
                ct.pre = ub2Digits(s.num);
                ct.preName = s.issuer;
                openApp("Contacts");
                return;
            }
            case "yl-wa": {
                const s = ylSheet; ylSheet = null;
                if (!s) break;
                const num = fmtNum(ub2Digits(s.num));
                let chat = chats.find(x => x.num === num);
                if (!chat) { chat = { id: "c" + Date.now(), name: s.issuer, num, unread: 0, msgs: [] }; chats.unshift(chat); }
                Object.assign(wa, { tab: "chats", chat: chat.id, gid: null, view: null, menu: false });
                openApp("WhatsApp");
                return;
            }
            case "yl-call": {
                const s = ylSheet; ylSheet = null;
                if (!s) break;
                ph.num = ub2Digits(s.num);
                ph.tab = "keypad"; ph.call = null; ph.origin = null;
                openApp("Phone");
                return;
            }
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


const phKeypadOrig = window.phKeypadHTML;
window.phKeypadHTML = function () {
    const h = phKeypadOrig();
    if (ph.num.length >= 3 && !phFindName(ph.num)) {
        return h.replace('<div class="ph-name"></div>',
            `<button class="ph-save" data-act="ph-save">${svg("plus")}<span>Simpan kontak</span></button>`);
    }
    return h;
};

const phActOrig = APPS.Phone.act;
APPS.Phone.act = function (a, el, e) {
    if (a === "ph-save") {
        ct.view = "add"; ct.sel = null;
        ct.pre = ub2Digits(ph.num);
        ct.preName = "";
        openApp("Contacts");
        return;
    }
    return phActOrig.call(this, a, el, e);
};

const ctAddOrig = window.ctAddHTML;
window.ctAddHTML = function () {
    const n = ct.preName || "";
    ct.preName = "";
    return ctAddOrig().replace('placeholder="Nama">', `placeholder="Nama" value="${esc(n)}">`);
};

(function () {
    document.querySelectorAll(".hicon").forEach(h => {
        const l = h.querySelector(".lbl");
        if (!l || l.textContent !== "Trans") return;
        l.textContent = "Uber";
        const svgEl = h.querySelector(".ico svg");
        if (svgEl) svgEl.innerHTML = '<rect width="60" height="60" fill="#000"/><text x="30" y="36" text-anchor="middle" font-family="Arial, Helvetica, sans-serif" font-weight="700" font-size="14" fill="#fff">Uber</text>';
    });
})();

function waApplyState(num, du, ru) {
    const c = chats.find(x => digitsOf(x.num) === digitsOf(num));
    if (!c) return;
    c.msgs.forEach(m => {
        if (!m.me || !m.ts) return;
        if (m.ts <= ru) m.st = "read";
        else if (m.ts <= du && m.st !== "read") m.st = "delivered";
    });
    if (currentApp === "WhatsApp") refresh();
}

function waApplyHidden(num, hidden) {
    const c = chats.find(x => digitsOf(x.num) === digitsOf(num));
    if (!c) return;
    c.msgs = c.msgs.filter(m => !m.ts || m.ts > hidden);
    if (!c.msgs.length) chats.splice(chats.indexOf(c), 1);
    if (currentApp === "WhatsApp") refresh();
}

function waFmtSeen(v) {
    const ts = Number(v);
    if (!ts) return "";
    const d = new Date(ts * 1000), now = new Date();
    const same = (a, b) => a.getFullYear() === b.getFullYear() && a.getMonth() === b.getMonth() && a.getDate() === b.getDate();
    const yest = new Date(now); yest.setDate(now.getDate() - 1);
    if (same(d, now)) return String(d.getHours()).padStart(2, "0") + ":" + String(d.getMinutes()).padStart(2, "0");
    if (same(d, yest)) return "kemarin";
    return String(d.getDate()).padStart(2, "0") + "/" + String(d.getMonth() + 1).padStart(2, "0") + "/" + d.getFullYear();
}

function waApplyUnread(num, cnt) {
    const c = chats.find(x => digitsOf(x.num) === digitsOf(num));
    if (!c) return;
    if (!(currentApp === "WhatsApp" && wa.chat === c.id)) c.unread = Number(cnt) || 0;
    if (currentApp === "WhatsApp") refresh();
}

const waBioMap = {};
const waBioOf = num => waBioMap[waDigits(num)] || "";

function waRingOf(num) {
    const d = waDigits(num);
    const its = stories.filter(s => s.owner === d);
    if (!its.length) return "";
    return its.some(s => !s.viewed) ? "new" : "seen";
}
function waRingHTML(num, name) {
    const r = waRingOf(num);
    if (!r) return waAv(num, name);
    return `<span class="wa-ringwrap ${r}" data-act="wa-ringopen" data-owner="${esc(waDigits(num))}">${waAv(num, name)}</span>`;
}

const waOpenStoryOrig = window.waOpenStory;
window.waOpenStory = function (pid) {
    const s = stories.find(x => x.pid === pid);
    if (s) s.viewed = true;
    return waOpenStoryOrig(pid);
};

const waInitOrig = APPS.WhatsApp.init;
APPS.WhatsApp.init = function () {
    if (waInitOrig) waInitOrig.call(this);
    waAvAsked.clear();
    emit("phone:waStatusList");
};

function waBioHTML() {
    const cur = waBioOf(me.num);
    return `<div class="app wa">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Bio</b><button class="wa-hbtn" data-act="wa-biosave">Simpan</button></div>
        <div class="wa-biobox"><input id="waBioIn" maxlength="32" placeholder="Tulis bio Anda" value="${esc(cur)}"></div>
        <div class="wa-bioh">Maksimal 32 karakter. Bio terlihat oleh kontak Anda.</div>
    </div>`;
}

const WA_AV_THUMB = 112;
const WA_AV_BIG = 320;
const waAvMap = {};
const waAvAsked = new Set();
const waAvAskQ = [];
let waAvAskTimer = null;
const waAvFetchQ = [];
const waAvFetching = new Map();
let waAvPump = null;

function waAvAsk(d) {
    if (!d || waAvAsked.has(d)) return;
    waAvAsked.add(d);
    waAvAskQ.push(d);
    if (waAvAskTimer) return;
    waAvAskTimer = setInterval(() => {
        const n = waAvAskQ.shift();
        if (!n) { clearInterval(waAvAskTimer); waAvAskTimer = null; return; }
        emit("phone:waAvReq", n);
    }, 60);
}

function waAvFetch(mid) {
    if (!mid) return;
    const m = waMediaEntry(mid);
    if (m.data !== null || m.asked || waAvFetching.has(mid) || waAvFetchQ.includes(mid)) return;
    waAvFetchQ.push(mid);
    if (waAvPump) return;
    waAvPump = setInterval(() => {
        for (const [id, t0] of waAvFetching) {
            const x = waMedia[id];
            if (!x || x.data !== null || x.missing) waAvFetching.delete(id);
            else if (Date.now() - t0 > 20000) { x.asked = false; waAvFetching.delete(id); }
        }
        while (waAvFetching.size < 3 && waAvFetchQ.length) {
            const id = waAvFetchQ.shift();
            waAvFetching.set(id, Date.now());
            waFetchMedia(id);
        }
        if (!waAvFetching.size && !waAvFetchQ.length) { clearInterval(waAvPump); waAvPump = null; }
    }, 300);
}

function waAv(num, name, cls = "") {
    const d = waDigits(num);
    waAvAsk(d);
    const rec = waAvMap[d];
    if (rec && rec.mid) {
        const m = waMedia[rec.mid];
        if (m && m.data) return `<div class="av ${cls} av-photo"><img src="data:image/jpeg;base64,${m.data}" alt=""></div>`;
        waAvFetch(rec.mid);
    }
    return av(name, cls);
}

function waAvBig(num, name) {
    const d = waDigits(num);
    const html = waAv(num, name, "big");
    const rec = waAvMap[d];
    return rec && rec.big ? `<span class="wa-avtap" data-act="wa-avview" data-n="${esc(d)}">${html}</span>` : html;
}

function waAvIn(num, mid, big) {
    const d = waDigits(num);
    const old = waAvMap[d];
    waAvMap[d] = { mid, big };
    if (mid) waAvFetch(mid);
    if (currentApp === "WhatsApp" && (!old || old.mid !== mid)) refresh();
}

function waAvB64(src, sides, quals) {
    return new Promise(resolve => {
        const img = new Image();
        img.onload = () => {
            const crop = Math.min(img.width, img.height);
            const sx = (img.width - crop) / 2, sy = (img.height - crop) / 2;
            for (const side of sides) {
                for (const q of quals) {
                    const cv = document.createElement("canvas");
                    cv.width = side; cv.height = side;
                    cv.getContext("2d").drawImage(img, sx, sy, crop, crop, 0, 0, side, side);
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

function waAvPut(mid, b64) {
    waMedia[mid] = { parts: 0, got: {}, n: 0, data: b64, asked: true, missing: false };
}

function waAvSetFrom(src) {
    toast("Mengunggah foto profil...");
    Promise.all([
        waAvB64(src, [WA_AV_THUMB, 88, 64], [0.78, 0.62]),
        waAvB64(src, [WA_AV_BIG, 256, 200], [0.82, 0.7, 0.55])
    ]).then(([t, b]) => {
        if (!t || !b) { toast("Foto tidak bisa dipakai"); return; }
        waUpload(t, 2, tMid => {
            waUpload(b, 2, bMid => {
                emit("phone:waAvSet", tMid, bMid);
                waAvPut(tMid, t);
                waAvPut(bMid, b);
                waAvMap[waDigits(me.num)] = { mid: tMid, big: bMid };
                toast("Foto profil diperbarui");
                if (currentApp === "WhatsApp") refresh();
            });
        });
    });
}

function waAvClear() {
    emit("phone:waAvSet", 0, 0);
    waAvMap[waDigits(me.num)] = { mid: 0, big: 0 };
    toast("Foto profil dihapus");
}

function waAvViewHTML() {
    const d = wa.avbig;
    const rec = waAvMap[d] || { mid: 0, big: 0 };
    const own = d === waDigits(me.num);
    const c = chats.find(x => waDigits(x.num) === d);
    const name = own ? (me.name || "Anda") : (c ? waHeadTitle(c) : (phFindName(d) || fmtNum(d)));
    const tm = rec.mid ? waMedia[rec.mid] : null;
    const bm = rec.big ? waMedia[rec.big] : null;
    let src = "", loading = false;
    if (bm && bm.data) src = "data:image/jpeg;base64," + bm.data;
    else {
        if (rec.big) waFetchMedia(rec.big);
        if (tm && tm.data) src = "data:image/jpeg;base64," + tm.data;
        loading = !!rec.big && !(bm && bm.missing);
    }
    return `<div class="app wa-viewer wa-pv wa-av-pv">
        <div class="wa-pv-img" data-act="wa-avclose">${src ? `<img src="${src}" alt="">` : ""}</div>
        <div class="wa-pv-top"><span class="wa-cbtnc" data-act="wa-avclose">${svg("x")}</span><b>${esc(name)}</b></div>
        ${loading ? `<div class="wa-av-load">Memuat foto...</div>` : ""}
    </div>`;
}

function waAvEditHTML() {
    const d = waDigits(me.num);
    const has = !!(waAvMap[d] && waAvMap[d].mid);
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Foto profil</b></div>
        <div class="app-scroll">
            <div class="wa-pbig">${waAvBig(me.num, me.name || "Saya")}<small>Pilih foto dari aplikasi Galeri</small></div>
            ${has ? `<div class="wa-grp"><div class="wa-row2 danger" data-act="wa-avdel">Hapus foto profil</div></div>` : ""}
            <div class="sec-h">Galeri</div>
            ${waPickGridHTML("wa-avsel")}
        </div>
    </div>`;
}

function waAvPrevHTML() {
    const p = photos[wa.avSel];
    if (!p) { wa.view = "avedit"; return waAvEditHTML(); }
    return `<div class="app wa wa-prof">
        <div class="wa-chead"><span class="ibtn" data-act="wa-back">${svg("back")}</span><b class="wa-htitle">Pratinjau</b><button class="wa-hbtn" data-act="wa-avsave">Simpan</button></div>
        <div class="wa-avprev"><img src="${p.src}" alt=""><small>Foto dipotong persegi dan bisa dilihat oleh orang lain.</small></div>
    </div>`;
}
