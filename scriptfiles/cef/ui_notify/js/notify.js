(function () {
    'use strict';

    var SCALE = 1.90;
    var BASE_H = 1080;
    var U_MIN = 0.9;
    var U_MAX = 1.3;
    var STEPS = 10;
    var EXIT_MS = 320;
    var TAG_DEFAULT = 'SERVER';

    var TYPES = [
        { cls: 't-info',    title: 'INFORMATION', icon: 'info'    },
        { cls: 't-error',   title: 'ERROR',       icon: 'error'   },
        { cls: 't-success', title: 'SUCCESS',     icon: 'success' },
        { cls: 't-syntax',  title: 'SYNTAX',      icon: 'syntax'  },
        { cls: 't-warning', title: 'WARNING',     icon: 'warning' },
        { cls: 't-message', title: 'MESSAGE',     icon: 'message' }
    ];

    var ICONS = {
        info:
            '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">' +
            '<path d="M7 18h10.2a4.3 4.3 0 0 0 .4-8.58A6 6 0 0 0 6.1 10.7 3.6 3.6 0 0 0 7 18z"/>' +
            '<path d="M12 15.2v-4.6"/><path d="M9.9 12.6 12 10.5l2.1 2.1"/></svg>',
        success:
            '<svg viewBox="0 0 24 24">' +
            '<path d="M12 2.6l8.1 4.7v9.4L12 21.4l-8.1-4.7V7.3z" fill="currentColor"/>' +
            '<path d="M8 12.3l2.7 2.7 5.3-5.4" fill="none" stroke="#fff" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"/></svg>',
        error:
            '<svg viewBox="0 0 24 24">' +
            '<path d="M12 2.6l8.1 4.7v9.4L12 21.4l-8.1-4.7V7.3z" fill="currentColor"/>' +
            '<path d="M9 9l6 6M15 9l-6 6" fill="none" stroke="#fff" stroke-width="2.2" stroke-linecap="round"/></svg>',
        warning:
            '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">' +
            '<path d="M12 3.2l9.4 16.4H2.6z"/><path d="M12 9.6v4.4"/><path d="M12 16.9v.2"/></svg>',
        syntax:
            '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">' +
            '<rect x="3" y="4.5" width="18" height="15" rx="3"/><path d="M7.5 9.5l2.6 2.5-2.6 2.5"/><path d="M12.5 14.8h4"/></svg>',
        message:
            '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">' +
            '<path d="M5 5.5h14a1.5 1.5 0 0 1 1.5 1.5v8a1.5 1.5 0 0 1-1.5 1.5h-7.6L8 20.5v-4H5A1.5 1.5 0 0 1 3.5 15V7A1.5 1.5 0 0 1 5 5.5z"/>' +
            '<path d="M8 10h8M8 13h5"/></svg>'
    };

    var ITEM_ICON = {
        "Air": "inv_air.png",
        "Air Mineral": "inv_air_mineral.png",
        "Alat Hack": "inv_alat_hack.png",
        "Alumunium": "inv_alumunium.png",
        "Anggur": "inv_anggur.png",
        "Anggur Merah": "inv_anggur_merah.png",
        "Ayam": "inv_ayam.png",
        "Ayam Kemas": "inv_ayam_kemas.png",
        "Ayam Potong": "inv_ayam_potong.png",
        "BBQ Delicy": "inv_bbq_delicy.png",
        "Baja": "inv_baja.png",
        "Batu": "inv_batu.png",
        "Batu Cucian": "inv_batu_cucian.png",
        "Bawang": "inv_bawang.png",
        "Bawang Potong": "inv_bawang_potong.png",
        "Berlian": "inv_berlian.png",
        "Besi": "inv_besi.png",
        "Bibit Anggur": "inv_bibit_anggur.png",
        "Bibit Cabai": "inv_bibit_cabai.png",
        "Bibit Jeruk": "inv_bibit_jeruk.png",
        "Bibit Padi": "inv_bibit_padi.png",
        "Bibit Strawberry": "inv_bibit_strawberry.png",
        "Bibit Tebu": "inv_bibit_tebu.png",
        "Botol": "inv_botol.png",
        "Brewed Coffee": "inv_brewed_coffee.png",
        "Buckshot Special": "inv_buckshot_special.png",
        "Burger": "inv_burger.png",
        "Cabai": "inv_cabai.png",
        "Cangkul": "inv_cangkul.png",
        "Cereal": "inv_cereal.png",
        "Changename Card": "inv_changename_card.png",
        "Chicken BBQ": "inv_chicken_bbq.png",
        "Coca-Cola": "inv_coca_cola.png",
        "Coconut Water": "inv_coconut_water.png",
        "Coin": "inv_coin.png",
        "Cola": "inv_cola.png",
        "Daging": "inv_daging.png",
        "Daun Ganja": "inv_daun_ganja.png",
        "Disposable Phone": "inv_disposable_phone.png",
        "Donut": "inv_donut.png",
        "Efedrin": "inv_efedrin.png",
        "Elektronik Rusak": "inv_elektronik_rusak.png",
        "Emas": "inv_emas.png",
        "Ember": "inv_ember.png",
        "Ember Terisi": "inv_ember_terisi.png",
        "Es Lilin": "inv_es_lilin.png",
        "French Fries": "inv_french_fries.png",
        "Frenchy Velty": "inv_frenchy_velty.png",
        "Fresh Solar": "inv_fresh_solar.png",
        "Fried Chicken": "inv_fried_chicken.png",
        "Fried Rice": "inv_fried_rice.png",
        "Guinness": "inv_guinness.png",
        "Gula": "inv_gula.png",
        "Gulai Ayam": "inv_gulai_ayam.png",
        "Heroin": "inv_heroin.png",
        "Hiu": "inv_hiu.png",
        "Hunt Ammo": "inv_hunt_ammo.png",
        "Ikan": "inv_ikan.png",
        "Jerigen": "inv_jerigen.png",
        "Jeruk": "inv_jeruk.png",
        "Jus Timun": "inv_jus_timun.png",
        "Kaca": "inv_kaca.png",
        "Kain": "inv_kain.png",
        "Karet": "inv_karet.png",
        "Karung Goni": "inv_karung_goni.png",
        "Kayu": "inv_kayu.png",
        "Kayu Potong": "inv_kayu_potong.png",
        "Kentang": "inv_kentang.png",
        "Kentang Potong": "inv_kentang_potong.png",
        "Kertas": "inv_kertas.png",
        "Kevlar": "inv_kevlar.png",
        "Komponen": "inv_komponen.png",
        "Kubis": "inv_kubis.png",
        "Kubis Potong": "inv_kubis_potong.png",
        "Kulit": "inv_kulit.png",
        "Kunci T": "inv_kunci_t.png",
        "Linggis": "inv_linggis.png",
        "Malaya Shine": "inv_malaya_shine.png",
        "Marijuana": "inv_marijuana.png",
        "Material": "inv_material.png",
        "Medkit": "inv_medkit.png",
        "Micin": "inv_micin.png",
        "Minang Combo": "inv_minang_combo.png",
        "Minyak": "inv_minyak.png",
        "Minyak Bumi": "inv_minyak_bumi.png",
        "Minyak Saringan": "inv_minyak_saringan.png",
        "Nasi Padang": "inv_nasi_padang.png",
        "Nasi Uduk": "inv_nasi_uduk.png",
        "Obeng": "inv_obeng.png",
        "Padi": "inv_padi.png",
        "Pakaian": "inv_pakaian.png",
        "Pancingan": "inv_pancingan.png",
        "Papan": "inv_papan.png",
        "Penyu": "inv_penyu.png",
        "Perban": "inv_perban.png",
        "Pil Detox": "inv_pil_detox.png",
        "Pil Stres": "inv_pil_stres.png",
        "Pilox": "inv_pilox.png",
        "Plastik": "inv_plastik.png",
        "Purple Sweet": "inv_purple_sweet.png",
        "Ransel": "inv_ransel.png",
        "Red Velvet": "inv_red_velvet.png",
        "Rice Combo": "inv_rice_combo.png",
        "Rootbeer": "inv_rootbeer.png",
        "Roti Jala": "inv_roti_jala.png",
        "Sabu": "inv_sabu.png",
        "Sabu Kristal": "inv_sabu_kristal.png",
        "Sampah Makanan": "inv_sampah_makanan.png",
        "Senter": "inv_senter.png",
        "Sinte": "inv_sinte.png",
        "Sirup Selasih": "inv_sirup_selasih.png",
        "Skateboard": "inv_skateboard.png",
        "Smartphone": "inv_smartphone.png",
        "Snack": "inv_snack.png",
        "Softex Flash": "inv_softex_flash.png",
        "Sprunk": "inv_sprunk.png",
        "Stimulan": "inv_stimulan.png",
        "Strawberry": "inv_strawberry.png",
        "Susu": "inv_susu.png",
        "Susu Fermentasi": "inv_susu_fermentasi.png",
        "Tanduk": "inv_tanduk.png",
        "Tebu": "inv_tebu.png",
        "Tembaga": "inv_tembaga.png",
        "Teriyaki": "inv_teriyaki.png",
        "Toll Card": "inv_toll_card.png",
        "Tomat": "inv_tomat.png",
        "Tomat Potong": "inv_tomat_potong.png",
        "Toolkit": "inv_toolkit.png",
        "Tuak": "inv_tuak.png",
        "Udud": "inv_udud.png",
        "Umpan": "inv_umpan.png",
        "Vanilla Milkshake": "inv_vanilla_milkshake.png",
        "Vape": "inv_vape.png",
        "Wool": "inv_wool.png",
        "Cash": "inv_redmoney.png",
        "Uang": "inv_redmoney.png",
        "Baseball Bat": "shop/item-05-baseball-bat.png",
        "Knife": "shop/item-06-knife.png",
        "Pisau": "shop/item-06-knife.png",
        "Golf Stick": "shop/item-07-golf-stick.png",
        "Pool Cue": "shop/item-08-pool-cue.png",
        "Hunting Rifle": "shop/item-09-hunting-rifle.png",
        "Hunting Ammo": "shop/item-10-ammo.png",
        "Hoe": "shop/item-14-hoe.png",
        "Radio": "shop/radio.png",
        "Boombox": "shop/boombox.png",
        "Earphone": "shop/earphone.png"
    };
    var ICON_FALLBACK = 'inv_unknown.png';

    var stackLeft = document.getElementById('stackLeft');
    var stackItem = document.getElementById('stackItem');

    var cards = {};
    var hintParts = { 0: [], 1: [] };
    var interactionHint = document.getElementById('interactionHint');
    var interactionText = document.getElementById('interactionText');
    var interactionKey = document.getElementById('interactionKey');

    function clamp(v, lo, hi) { return v < lo ? lo : (v > hi ? hi : v); }

    function now() {
        return (window.performance && performance.now) ? performance.now() : Date.now();
    }

    function unpack(cells) {
        var out = '', i, j, v, c;
        for (i = 0; i < cells.length; i++) {
            v = cells[i] | 0;
            for (j = 0; j < 4; j++) {
                c = (v >> (j * 8)) & 0xFF;
                if (c === 0) { return out; }
                out += String.fromCharCode(c);
            }
        }
        return out;
    }

    function join(parts) {
        return parts ? parts.join('') : '';
    }

    function hasCards() {
        var k;
        for (k in cards) {
            if (cards.hasOwnProperty(k)) { return true; }
        }
        return false;
    }

    function setScale() {
        var h = window.innerHeight || BASE_H;
        var u = clamp(h / BASE_H, U_MIN, U_MAX) * SCALE * 0.72;
        document.documentElement.style.setProperty('--u', u + 'px');
    }

    window.addEventListener('resize', setScale);
    setScale();

    function makeCard(slot, type, dur) {
        var t = TYPES[clamp(type, 0, TYPES.length - 1)];
        var el = document.createElement('article');
        var dots = '', i;

        for (i = 0; i < STEPS; i++) { dots += '<i></i>'; }

        el.className = 'nt ' + t.cls + ' is-enter';
        el.innerHTML =
            '<div class="nt-row">' +
                '<div class="nt-ico">' + ICONS[t.icon] + '</div>' +
                '<div class="nt-main">' +
                    '<h4 class="nt-title"></h4>' +
                    '<p class="nt-msg"></p>' +
                '</div>' +
                '<div class="nt-side">' +
                    '<div class="nt-tagrow"><span class="nt-chip"></span><span class="nt-tag"></span></div>' +
                    '<div class="nt-dots">' + dots + '</div>' +
                '</div>' +
            '</div>' +
            '<div class="nt-bar"><div class="nt-fill"></div></div>';

        var card = {
            slot: slot,
            dur: dur,
            end: now() + dur,
            lit: -1,
            defTitle: t.title,
            parts: {},
            el: el,
            title: el.querySelector('.nt-title'),
            msg: el.querySelector('.nt-msg'),
            tag: el.querySelector('.nt-tag'),
            fill: el.querySelector('.nt-fill'),
            dots: el.querySelectorAll('.nt-dots i')
        };

        card.title.textContent = t.title;
        card.tag.textContent = TAG_DEFAULT;
        return card;
    }

    function render(card) {
        if (card.isItem) { renderItem(card); return; }

        var title = join(card.parts[0]);
        var msg = join(card.parts[1]);
        var tag = join(card.parts[2]);

        card.title.textContent = title || card.defTitle;
        card.msg.textContent = msg;
        card.tag.textContent = tag || TAG_DEFAULT;
    }

    var itemRow = null;

    function makeItemCard(slot, dur) {
        var el = document.createElement('div');
        el.className = 'ib-slot is-enter';
        el.innerHTML =
            '<div class="ib-label"></div>' +
            '<div class="ib-img-wrap"><img class="ib-img" alt=""></div>' +
            '<div class="ib-name"></div>' +
            '<div class="ib-timer"><div class="ib-fill"></div></div>';

        return {
            slot: slot, dur: dur, end: now() + dur, lit: -1,
            isItem: true, defTitle: 'ITEM', tag: null, iconKey: null,
            parts: {}, el: el, dots: [],
            title: el.querySelector('.ib-name'),
            msg: el.querySelector('.ib-label'),
            img: el.querySelector('.ib-img'),
            fill: el.querySelector('.ib-fill')
        };
    }

    function placeItem(card) {
        if (!itemRow || !itemRow.parentNode) {
            itemRow = document.createElement('div');
            itemRow.className = 'ib-group';
            stackItem.appendChild(itemRow);
        }
        itemRow.appendChild(card.el);
    }

    function actionLabel(act) {
        return (act || '')
            .replace(/^\s*received\b/i, 'ADDED')
            .replace(/^\s*removed\b/i, 'REMOVED')
            .toUpperCase();
    }

    function setIcon(card, name) {
        var file = Object.prototype.hasOwnProperty.call(ITEM_ICON, name) ? ITEM_ICON[name] : ICON_FALLBACK;
        var key = 'img/' + file;

        if (card.iconKey === key) { return; }
        card.iconKey = key;

        card.img.onerror = function () {
            if (card.img.getAttribute('data-fb')) { return; }
            card.img.setAttribute('data-fb', '1');
            card.img.src = 'img/' + ICON_FALLBACK;
        };
        card.img.setAttribute('data-fb', '');
        card.img.src = key;
    }

    function renderItem(card) {
        var name = join(card.parts[0]);
        var act = join(card.parts[1]);

        card.title.textContent = name || card.defTitle;
        card.msg.textContent = actionLabel(act);
        setIcon(card, name);
    }

    function removeEl(card) {
        var p = card.el.parentNode;
        if (!p) { return; }
        p.removeChild(card.el);
        if (card.isItem && p.className === 'ib-group' && !p.children.length && p.parentNode) {
            p.parentNode.removeChild(p);
        }
    }

    function dismiss(card) {
        if (cards[card.slot] === card) { delete cards[card.slot]; }
        card.el.classList.add('is-out');
        setTimeout(function () { removeEl(card); }, EXIT_MS);
    }

    function removeNow(card) {
        if (cards[card.slot] === card) { delete cards[card.slot]; }
        removeEl(card);
    }

    var raf = 0;

    function frame() {
        var t = now(), k, card, p, lit, i;

        for (k in cards) {
            if (!cards.hasOwnProperty(k)) { continue; }
            card = cards[k];

            p = clamp((card.end - t) / card.dur, 0, 1);
            card.fill.style.transform = 'scaleX(' + p.toFixed(4) + ')';

            lit = Math.ceil(p * STEPS);
            if (card.dots.length && lit !== card.lit) {
                card.lit = lit;
                for (i = 0; i < STEPS; i++) {
                    card.dots[i].className = (i < lit) ? 'on' : '';
                }
            }

            if (t >= card.end) { dismiss(card); }
        }

        raf = hasCards() ? requestAnimationFrame(frame) : 0;
    }

    function startTimer() {
        if (!raf) { raf = requestAnimationFrame(frame); }
    }

    function onOpen() {
        var slot = arguments[0] | 0;
        var type = arguments[1] | 0;
        var dur = Math.max(300, arguments[2] | 0);
        var channel = arguments[3] | 0;
        var card, old;

        old = cards[slot];
        if (old) { removeNow(old); }

        card = (channel === 1) ? makeItemCard(slot, dur) : makeCard(slot, type, dur);
        cards[slot] = card;

        if (channel === 1) { placeItem(card); } else { stackLeft.appendChild(card.el); }

        void card.el.offsetWidth;
        card.el.classList.remove('is-enter');

        startTimer();
    }

    function onText() {
        var card = cards[arguments[0] | 0];
        var fc, field, chunk, text;

        if (!card) { return; }

        fc = arguments[1] | 0;
        field = fc >> 4;
        chunk = fc & 15;
        text = unpack(Array.prototype.slice.call(arguments, 2));

        if (!card.parts[field]) { card.parts[field] = []; }
        card.parts[field][chunk] = text;

        render(card);
    }

    function onHintShow() {
        hintParts = { 0: [], 1: [] };
        if (!interactionHint) return;
        interactionText.textContent = '';
        interactionKey.textContent = 'ALT';
        interactionHint.classList.add('is-visible');
        interactionHint.setAttribute('aria-hidden', 'false');
    }

    function onHintField() {
        var field = arguments[0] | 0;
        var chunk = arguments[1] | 0;
        if (field < 0 || field > 1 || chunk < 0 || chunk > 3) return;
        hintParts[field][chunk] = unpack(Array.prototype.slice.call(arguments, 2));
        var value = join(hintParts[field]);
        if (field === 0 && interactionText) interactionText.textContent = value;
        if (field === 1 && interactionKey) interactionKey.textContent = value || 'ALT';
    }

    function onHintHide() {
        if (!interactionHint) return;
        interactionHint.classList.remove('is-visible');
        interactionHint.setAttribute('aria-hidden', 'true');
    }

    var handlers = {
        'notify:open': onOpen,
        'notify:text': onText,
        'notify:hint:show': onHintShow,
        'notify:hint:field': onHintField,
        'notify:hint:hide': onHintHide
    };

    function bind() {
        var c = window.cef, name;
        if (!c || typeof c.on !== 'function') { return false; }
        for (name in handlers) {
            if (handlers.hasOwnProperty(name)) { c.on(name, handlers[name]); }
        }
        return true;
    }

    function emit(name) {
        try {
            if (window.cef && typeof window.cef.emit === 'function') { window.cef.emit(name); return true; }
        } catch (e) { }
        return false;
    }

    (function announce(tries) {
        if (bind()) { emit('notify:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    window.NotifyUI = { handlers: handlers };

    var query = window.location.search || '';

    if (/[?&]preview\b/.test(query) && !window.cef) {
        document.body.classList.add('is-preview');

        var pack = function (s) {
            var out = [], i, j, v, c;
            for (i = 0; i < 6; i++) {
                v = 0;
                for (j = 0; j < 4; j++) {
                    c = s.charCodeAt(i * 4 + j) || 0;
                    v |= (c << (j * 8));
                }
                out.push(v);
            }
            return out;
        };

        var sendField = function (slot, field, text) {
            var k, chunks = Math.ceil(text.length / 24);
            for (k = 0; k < chunks; k++) {
                handlers['notify:text'].apply(null,
                    [slot, field * 16 + k].concat(pack(text.substr(k * 24, 24))));
            }
        };

        var sample = 'This is a test notification designed by cozy. These notifications are customizable.';
        var rows = [
            { type: 0, tag: 'SERVER',   text: sample },
            { type: 2, tag: 'BANK',     text: 'Transaksi berhasil dilakukan.' },
            { type: 1, tag: 'PURCHASE', text: 'Uang anda tidak cukup!' },
            { type: 4, tag: 'WARNING',  text: 'Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!' }
        ];

        if (/[?&]preview=all\b/.test(query)) {
            rows = [
                { type: 0, tag: 'SERVER',   text: sample },
                { type: 2, tag: 'BANK',     text: 'Transaksi berhasil dilakukan.' },
                { type: 1, tag: 'PURCHASE', text: 'Uang anda tidak cukup!' },
                { type: 3, tag: 'SERVER',   text: '/makektp [ID/Name]' },
                { type: 5, tag: 'SERVER',   text: 'Seseorang telah menandai lokasi di map anda.' },
                { type: 4, tag: 'WARNING',  text: 'Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!' }
            ];
        }

        setTimeout(function () {
            rows.forEach(function (r, i) {
                handlers['notify:open'](i, r.type, 9000, 0);
                sendField(i, 1, r.text);
                sendField(i, 2, r.tag);
            });
            if (/[?&]preview=all\b/.test(query)) {
                handlers['notify:open'](10, 0, 9000, 1);
                sendField(10, 0, 'Gulai Ayam');
                sendField(10, 1, 'Removed 1x');
                sendField(10, 2, 'ITEM');
                handlers['notify:open'](11, 0, 9000, 1);
                sendField(11, 0, 'Sampah Makanan');
                sendField(11, 1, 'Received 1x');
                sendField(11, 2, 'ITEM');
            }
        }, 150);
    }
})();
