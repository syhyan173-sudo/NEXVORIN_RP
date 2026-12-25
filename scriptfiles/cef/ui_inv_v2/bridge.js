(function () {
    'use strict';

    var TYPE_CODE = { hotbar: 1, player: 2, other: 3 };
    var HOTBAR_SIZE = 5;
    var PLAYER_SIZE = 32;
    var GROUND_SIZE = 50;
    var FALLBACK_ICON = 'inv_unknown.png';

    var ICON = {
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
    "Wool": "inv_wool.png"
};

    var host = window.cef || (window.cef = {});
    var hostEmit = typeof host.emit === 'function' ? host.emit.bind(host) : null;
    var hostOn = typeof host.on === 'function' ? host.on.bind(host) : null;

    var uiListeners = {};

    host.on = function (name, callback) {
        uiListeners[name] = callback;
    };

    function send() {
        if (hostEmit) hostEmit.apply(null, arguments);
    }

    function code(type) {
        return TYPE_CODE[type] || 0;
    }

    host.emit = function (name) {
        var a = Array.prototype.slice.call(arguments, 1);
        switch (name) {
            case 'inventory:move':
                var count = 0;
                if (a[2] === 'other') {
                    var input = document.getElementById('amount');
                    count = input ? Math.min(2147483647, Math.max(0, parseInt(input.value, 10) || 0)) : 0;
                }
                send(name, code(a[0]), a[1], code(a[2]), a[3], count);
                return;
            case 'inventory:use':
                send(name, code(a[0]), a[1]);
                return;
            case 'inventory:give':
                send(name, code(a[0]), a[1], a[2]);
                return;
            default:
                send.apply(null, [name].concat(a));
        }
    };

    function unpack(values) {
        var result = '';
        for (var i = 0; i < values.length; i++) {
            var value = values[i] >>> 0;
            for (var b = 0; b < 4; b++) {
                var code = (value >>> (b * 8)) & 255;
                if (code !== 0) result += String.fromCharCode(code);
            }
        }
        return result;
    }

    function nulls(n) {
        var list = [];
        for (var i = 0; i < n; i++) list.push(null);
        return list;
    }

    var pending = null;

    function fresh(mode) {
        return { mode: mode, name: 'PLAYER', maxWeight: 85, hotbar: nulls(HOTBAR_SIZE), player: nulls(PLAYER_SIZE), other: nulls(GROUND_SIZE) };
    }

    function deliver(p) {
        var payload = {
            name: p.name,
            maxWeight: p.maxWeight,
            hotbar: p.hotbar,
            player: p.player,
            other: p.other,
            otherName: 'GROUND',
            otherSub: 'Other type of inventory',
            otherMax: 85
        };
        var event = p.mode === 1 ? 'inventory:open' : 'inventory:update';
        var cb = uiListeners[event];
        if (typeof cb === 'function') cb(JSON.stringify(payload));
    }

    if (hostOn) {
        hostOn('inv:begin', function (mode) {
            pending = fresh(mode);
        });

        hostOn('inv:name', function () {
            if (pending) pending.name = unpack(Array.prototype.slice.call(arguments, 0)) || 'PLAYER';
        });

        hostOn('inv:maxweight', function (kg) {
            if (pending) pending.maxWeight = kg;
        });

        hostOn('inv:item', function (type, slot, qty, gram) {
            if (!pending) return;
            var name = unpack(Array.prototype.slice.call(arguments, 4));
            var entry = { id: name, name: name, qty: qty, weight: gram / 1000, icon: ICON[name] || FALLBACK_ICON };

            if (type === 1 && slot >= 0 && slot < HOTBAR_SIZE) {
                pending.hotbar[slot] = entry;
            } else if (type === 2 && slot >= 0 && slot < PLAYER_SIZE) {
                pending.player[slot] = entry;
            } else if (type === 3 && slot >= 0 && slot < GROUND_SIZE) {
                pending.other[slot] = entry;
            }
        });

        hostOn('inv:end', function () {
            var p = pending;
            pending = null;
            if (p) deliver(p);
        });

        hostOn('inv:close', function () {
            var cb = uiListeners['inventory:close'];
            if (typeof cb === 'function') cb();
        });
    }

    window.addEventListener('load', function () {
        setTimeout(function () { send('inventory:uiLoaded'); }, 0);
    });
})();
