(function () {
    'use strict';

    var TYPES = ['KTA', 'BPJS', 'SKS', 'SKCK', 'SKWB', 'SP', 'KTP', 'LICENSE'];

    var DOC_TITLE = {
        KTA: 'Kartu Tanda Anggota',
        BPJS: 'Kartu BPJS',
        SKS: 'Surat Keterangan Sehat',
        SKCK: 'SKCK',
        SKWB: 'Surat Warga Baru',
        SP: 'Surat Psikologi',
        KTP: 'Kartu Tanda Penduduk',
        LICENSE: 'Lisensi / SIM'
    };

    var F = {
        NAME: 0, PART1: 1, PART2: 2, ID: 3, NIK: 4, BIRTH: 5, GENDER: 6, ORIGIN: 7,
        HEIGHT: 8, WEIGHT: 9, EXPIRY: 10, ISSUE: 11, BODY: 12, OFFICER: 13, RANK: 14,
        ORG: 15, CLASS: 16, SKIN: 17,
        LIC_STAT0: 18, LIC_STAT1: 19, LIC_STAT2: 20, LIC_STAT3: 21, LIC_STAT4: 22, LIC_STAT5: 23,
        LIC_DATE0: 24, LIC_DATE1: 25, LIC_DATE2: 26, LIC_DATE3: 27, LIC_DATE4: 28, LIC_DATE5: 29
    };
    var LIC_STAT = [F.LIC_STAT0, F.LIC_STAT1, F.LIC_STAT2, F.LIC_STAT3, F.LIC_STAT4, F.LIC_STAT5];
    var LIC_DATE = [F.LIC_DATE0, F.LIC_DATE1, F.LIC_DATE2, F.LIC_DATE3, F.LIC_DATE4, F.LIC_DATE5];
    var LIC_NAMES = ['GVL-1', 'GVL-2', 'MOTORBIKE', 'BOAT', 'HELICOPTER', 'PLANE'];

    var LETTERS = {
        SKS: {
            title: 'SURAT KETERANGAN SEHAT',
            org: 'RSU. Mitra Nexvorin',
            sub: 'Pernyataan resmi dari RSU. Mitra Nexvorin',
            gender: true, officer: true,
            body: 'Menerangkan bahwa',
            legal: 'Bahwa surat ini dinyatakan sah di mata negara dan hukum.',
            stamp: 'RSU MITRA NEXVORIN'
        },
        SKCK: {
            title: 'SURAT KETERANGAN CATATAN KEPOLISIAN',
            org: 'Kepolisian Daerah Nexvorin',
            sub: 'Dengan ini Kepolisian Daerah Nexvorin telah merilis keterangan catatan kepolisian bagi yang berdata diri di bawah ini:',
            gender: false, officer: false,
            body: 'Dinyatakan bahwa yang bersangkutan',
            legal: 'Surat ini dinyatakan sah di mata negara dan hukum.',
            stamp: 'KEPOLISIAN NEXVORIN',
            footer: 'Sentra Pelayanan Kepolisian Terpadu.'
        },
        SKWB: {
            title: 'SURAT KETERANGAN WARGA BARU',
            org: 'Pemerintah Daerah Nexvorin',
            sub: 'Pernyataan resmi dari Pemerintah Daerah Nexvorin',
            gender: true, officer: true,
            body: 'Menerangkan bahwa',
            legal: 'Bahwa surat ini dinyatakan sah di mata negara dan hukum. Warga yang disebutkan di atas memiliki hak penuh untuk mendapatkan pendidikan dan keuntungan tertentu sebagaimana mestinya. Apabila warga melanggar hukum negara atau aturan kota, surat ini dapat ditarik kembali.',
            stamp: 'PEMDA NEXVORIN'
        },
        SP: {
            title: 'SURAT PSIKOLOGI',
            org: 'Paramedis Nexvorin',
            sub: 'Pernyataan resmi dari Paramedis Nexvorin',
            gender: true, officer: true,
            body: 'Menerangkan bahwa',
            legal: 'Bahwa surat ini dinyatakan sah di mata hukum dan negara.',
            stamp: 'PARAMEDIS NEXVORIN'
        }
    };

    var EMBLEM = '<svg viewBox="0 0 48 48" aria-hidden="true"><path d="M24 2 43 8.5v14c0 11-8 19.5-19 23.5C13 42 5 33.5 5 22.5v-14z" fill="currentColor"/><path d="m24 12.5 3.4 6.9 7.6 1.1-5.5 5.4 1.3 7.6L24 29.8l-6.8 3.7 1.3-7.6-5.5-5.4 7.6-1.1z" fill="#fff" opacity=".92"/></svg>';
    var SEAL = '<svg viewBox="0 0 64 64" aria-hidden="true"><circle cx="32" cy="32" r="30" fill="none" stroke="currentColor" stroke-width="2"/><circle cx="32" cy="32" r="25" fill="none" stroke="currentColor" stroke-width=".8" stroke-dasharray="2 2"/><path d="m32 14 4.6 9.4 10.4 1.5-7.5 7.3 1.8 10.3L32 37.7l-9.3 4.8 1.8-10.3-7.5-7.3 10.4-1.5z" fill="currentColor"/></svg>';
    var SIL = '<svg class="sil" viewBox="0 0 100 120" aria-hidden="true"><path d="M50 8c12 0 20 9 20 22s-8 24-20 24-20-11-20-24S38 8 50 8z" fill="currentColor"/><path d="M8 118c3-27 17-44 42-44s39 17 42 44z" fill="currentColor"/></svg>';
    var CHIP = '<svg class="chip" viewBox="0 0 40 30" aria-hidden="true"><rect x="1" y="1" width="38" height="28" rx="4" fill="#e7c25b" stroke="#a9832c"/><path d="M1 10h10M1 20h10M29 10h10M29 20h10M11 1v28M29 1v28M11 10h18v10H11z" stroke="#a9832c" fill="none"/></svg>';
    var HEART = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 21s-7.5-4.6-9.6-9.1C.9 8.6 2.9 5 6.5 5c2.1 0 3.6 1.2 4.5 2.6C11.9 6.2 13.4 5 15.5 5c3.6 0 5.6 3.6 4.1 6.9C19.5 16.4 12 21 12 21z" fill="currentColor"/></svg>';

    function esc(s) {
        return String(s === undefined || s === null ? '' : s)
            .replace(/&/g, '&amp;')
            .replace(/</g, '&lt;')
            .replace(/>/g, '&gt;')
            .replace(/"/g, '&quot;')
            .replace(/'/g, '&#39;');
    }

    function get(id) {
        return store[id] ? store[id].join('') : '';
    }

    function spaced(num) {
        var s = String(num || '');
        return /^\d+$/.test(s) ? s.replace(/(\d{4})(?=\d)/g, '$1 ') : s;
    }

    function fld(label, value, cls) {
        return '<div class="fld' + (cls ? ' ' + cls : '') + '">' +
            '<span class="lbl">' + esc(label) + '</span>' +
            '<span class="val">' + esc(value || '-') + '</span></div>';
    }

    function barcode(seed) {
        var s = String(seed || 'NEXVORIN') + 'NEXVORIN', x = 0, out = '', i, w, code;
        for (i = 0; i < 46; i++) {
            code = s.charCodeAt(i % s.length) + i * 7;
            w = 1 + (code % 3);
            if (i % 2 === 0) {
                out += '<rect x="' + x + '" y="0" width="' + w + '" height="40"/>';
            }
            x += w + 1;
        }
        return '<svg class="barcode" viewBox="0 0 ' + x + ' 40" preserveAspectRatio="none" aria-hidden="true">' + out + '</svg>';
    }

    function stampSVG(text) {
        var t = esc(text);
        return '<svg viewBox="0 0 120 120" aria-hidden="true">' +
            '<defs><path id="stampArc" d="M60 60m-43 0a43 43 0 1 1 86 0a43 43 0 1 1-86 0"/></defs>' +
            '<circle cx="60" cy="60" r="57" fill="none" stroke="currentColor" stroke-width="3.2"/>' +
            '<circle cx="60" cy="60" r="36" fill="none" stroke="currentColor" stroke-width="1.6"/>' +
            '<text font-size="10.5" font-weight="700" letter-spacing="2" fill="currentColor">' +
            '<textPath href="#stampArc">' + t + ' &#9733; ' + t + ' &#9733; </textPath></text>' +
            '<text x="60" y="58" text-anchor="middle" font-size="11" font-weight="800" fill="currentColor" letter-spacing="1">DISAHKAN</text>' +
            '<text x="60" y="73" text-anchor="middle" font-size="9" font-weight="700" fill="currentColor" letter-spacing="1">RESMI</text>' +
            '</svg>';
    }

    function renderKTA(g) {
        return '' +
            '<div class="card card-kta">' +
                '<div class="card-shine"></div>' +
                '<div class="card-head">' +
                    '<span class="emb">' + EMBLEM + '</span>' +
                    '<div><p class="sub">Nexvorin Roleplay &middot; Keanggotaan Resmi</p>' +
                    '<h2>KARTU TANDA ANGGOTA</h2></div>' +
                '</div>' +
                '<div class="card-main">' +
                    '<div class="photo">' + SIL + '<span class="tag">SKIN ' + esc(g(F.SKIN) || '-') + '</span></div>' +
                    '<div class="fields">' +
                        '<div class="name">' + esc(g(F.NAME)) + '</div>' +
                        fld('Jabatan', g(F.RANK), 'hl') +
                        fld('Instansi', g(F.ORG)) +
                        (g(F.ID) ? fld('Nomor Induk', g(F.ID), 'mono') : '') +
                    '</div>' +
                '</div>' +
                '<div class="card-foot"><p>' + esc(g(F.BODY)) + '</p>' + barcode(g(F.NAME)) + '</div>' +
            '</div>';
    }

    function renderKTP(g) {
        return '' +
            '<div class="card card-ktp">' +
                '<div class="card-shine"></div>' +
                '<div class="card-head">' +
                    '<span class="emb">' + EMBLEM + '</span>' +
                    '<div><p class="sub">PROVINSI NEXVORIN</p><h2>KARTU TANDA PENDUDUK</h2></div>' +
                    CHIP +
                '</div>' +
                '<div class="card-main">' +
                    '<div class="photo">' + SIL + '</div>' +
                    '<div class="fields">' +
                        '<div class="name">' + esc(g(F.NAME)) + '</div>' +
                        '<div class="grid2">' +
                            fld('Tanggal Lahir', g(F.BIRTH)) +
                            fld('Jenis Kelamin', g(F.GENDER)) +
                            fld('Asal', g(F.ORIGIN)) +
                            fld('Tinggi / Berat', g(F.HEIGHT) + ' / ' + g(F.WEIGHT)) +
                            fld('Berlaku Hingga', g(F.EXPIRY), 'hl wide') +
                        '</div>' +
                    '</div>' +
                '</div>' +
                '<div class="nik"><span class="lbl">NIK</span><span class="val">' + esc(spaced(g(F.NIK))) + '</span></div>' +
                '<div class="sig"><span class="script">' + esc(g(F.NAME)) + '</span><span class="lbl">Tanda tangan pemegang</span></div>' +
                '<span class="wm" aria-hidden="true">NEXVORIN.ID</span>' +
            '</div>';
    }

    function renderBPJS(g) {
        return '' +
            '<div class="card card-bpjs">' +
                '<div class="card-shine"></div>' +
                '<div class="card-head">' +
                    '<span class="heart">' + HEART + '</span>' +
                    '<div><h2>KARTU INDONESIA SEHAT</h2><p class="sub">Jaminan Kesehatan Nexvorin</p></div>' +
                    '<span class="kelas"><small>KELAS</small><b>' + esc(g(F.CLASS) || '-') + '</b></span>' +
                '</div>' +
                '<div class="bpjs-no"><span class="lbl">Nomor Kartu</span><span class="val">' + esc(g(F.ID)) + '</span></div>' +
                '<div class="grid2 bpjs-grid">' +
                    fld('Nama', g(F.NAME), 'wide') +
                    fld('Tanggal Lahir', g(F.BIRTH)) +
                    fld('NIK', spaced(g(F.NIK))) +
                    fld('Sisa Masa Berlaku', g(F.EXPIRY), 'hl wide') +
                '</div>' +
                '<div class="terms">' +
                    '<b>Syarat dan Ketentuan</b>' +
                    '<span>1. Bawa kartu ketika berobat</span>' +
                    '<span>2. Jangan salah gunakan kartu</span>' +
                    '<span>3. Jika kartu hilang segera melapor</span>' +
                '</div>' +
            '</div>';
    }

    function renderLicense(g) {
        var tiles = '';
        for (var i = 0; i < 6; i++) {
            var ok = get(LIC_STAT[i]) === 'YES';
            tiles += '<div class="lic ' + (ok ? 'ok' : 'no') + '">' +
                '<span class="lic-code">' + LIC_NAMES[i] + '</span>' +
                '<span class="lic-stat">' + (ok ? 'VALID' : 'TIDAK AKTIF') + '</span>' +
                '<span class="lic-date">' + esc(ok ? get(LIC_DATE[i]) : '-') + '</span>' +
            '</div>';
        }
        return '' +
            '<div class="card card-sim">' +
                '<div class="card-shine"></div>' +
                '<div class="card-head">' +
                    '<span class="emb">' + EMBLEM + '</span>' +
                    '<div><p class="sub">LISENSI / SIM &middot; NEXVORIN</p><h2>SURAT IZIN MENGEMUDI</h2></div>' +
                '</div>' +
                '<div class="card-main">' +
                    '<div class="photo">' + SIL + '</div>' +
                    '<div class="fields">' +
                        '<div class="name">' + esc(g(F.NAME)) + '</div>' +
                        '<div class="grid2">' +
                            fld('1. Nama Depan', g(F.PART1)) +
                            fld('2. Nama Belakang', g(F.PART2)) +
                            fld('Tanggal Lahir', g(F.BIRTH)) +
                            fld('Jenis Kelamin', g(F.GENDER)) +
                        '</div>' +
                    '</div>' +
                '</div>' +
                '<div class="lic-grid">' + tiles + '</div>' +
                '<div class="card-foot">' + barcode(g(F.NAME) + g(F.BIRTH)) + '</div>' +
            '</div>';
    }

    function cell(label, value) {
        return '<div class="cell"><span class="lbl">' + esc(label) + '</span>' +
            '<span class="val">' + esc(value || '-') + '</span></div>';
    }

    function renderLetter(t, g) {
        var c = LETTERS[t];
        var officer = g(F.OFFICER), rank = g(F.RANK);

        var petugas = c.officer
            ? '<div class="sec"><h4>PETUGAS</h4><div class="bio-row two">' +
                cell('Nama', officer) + cell('Jabatan', rank) + '</div></div>'
            : '';

        var bio = '<div class="bio-row">' +
            cell('Nama', g(F.NAME)) +
            (c.gender ? cell('Jenis Kelamin', g(F.GENDER)) : '') +
            cell('Tanggal Lahir', g(F.BIRTH)) +
            '</div>';

        return '' +
            '<article class="paper paper-' + t.toLowerCase() + '">' +
                '<header class="lh">' +
                    '<span class="seal-wrap">' + SEAL + '</span>' +
                    '<div><p class="lh-org">' + esc(c.org) + '</p>' +
                    '<p class="lh-sub">Surat resmi &middot; Nexvorin Roleplay</p></div>' +
                '</header>' +
                '<div class="rule"></div>' +
                '<h1 class="ptitle">' + esc(c.title) + '</h1>' +
                '<p class="psub">' + esc(c.sub) + '</p>' +
                petugas +
                '<div class="sec"><h4>' + (c.officer ? 'BIODATA DI BAWAH INI' : 'DATA DIRI') + '</h4>' + bio + '</div>' +
                '<div class="meta-row"><span>Tanggal Pernyataan</span><b>' + esc(g(F.ISSUE)) + '</b></div>' +
                '<div class="body-box"><span class="lbl">' + esc(c.body) + ':</span>' +
                    '<p class="body-text">' + esc(g(F.BODY)) + '</p></div>' +
                '<div class="sec"><h4>KETERANGAN &amp; TANDA TANGAN</h4>' +
                    '<p class="legal">' + esc(c.legal) + '</p>' +
                    '<p class="validity">Masa Berlaku: <b>' + esc(g(F.EXPIRY)) + '</b></p>' +
                '</div>' +
                '<div class="signature">' +
                    '<div class="stamp" aria-hidden="true">' + stampSVG(c.stamp) + '</div>' +
                    '<div class="sign-block">' +
                        '<p class="hormat">' + (c.officer ? 'Hormat kami,' : 'Hormat,') + '</p>' +
                        '<p class="sign-name">' + esc(officer) + '</p>' +
                        '<p class="sign-rank">' + esc(rank) + '</p>' +
                    '</div>' +
                '</div>' +
                (c.footer ? '<p class="pfoot">' + esc(c.footer) + '</p>' : '') +
            '</article>';
    }

    function render() {
        var t = TYPES[state.type];
        if (!t) return;

        var html;
        if (t === 'KTA') html = renderKTA(get);
        else if (t === 'BPJS') html = renderBPJS(get);
        else if (t === 'KTP') html = renderKTP(get);
        else if (t === 'LICENSE') html = renderLicense(get);
        else html = renderLetter(t, get);

        wrap.innerHTML = html;
        root.setAttribute('data-doc', t.toLowerCase());
        titleEl.textContent = DOC_TITLE[t];
        modeEl.textContent = state.own ? 'Dokumen pribadi' : 'Ditunjukkan kepada Anda';
    }

    var root = document.getElementById('stage');
    var wrap = document.getElementById('docWrap');
    var titleEl = document.getElementById('tbTitle');
    var modeEl = document.getElementById('tbMode');
    var closeBtn = document.getElementById('btnClose');

    var store = {};
    var state = { type: -1, own: true, open: false, timers: [] };

    function clearTimers() {
        while (state.timers.length) {
            clearTimeout(state.timers.pop());
        }
    }

    function show() {
        if (state.type < 0) return;
        clearTimers();
        render();
        root.classList.add('is-open');
        state.open = true;
        closeBtn.focus({ preventScroll: true });
    }

    function hide() {
        if (!state.open) return;
        state.open = false;
        clearTimers();
        root.classList.remove('is-open');
    }

    function close() {
        if (!state.open) return;
        hide();
        Bridge.emit('doc:close');
    }

    var Bridge = {
        available: function () {
            return !!(window.cef && typeof window.cef.emit === 'function');
        },
        emit: function (name) {
            try {
                if (Bridge.available()) {
                    window.cef.emit(name);
                }
            } catch (e) { }
        },
        on: function (name, fn) {
            try {
                if (window.cef && typeof window.cef.on === 'function') {
                    window.cef.on(name, fn);
                }
            } catch (e) { }
        }
    };

    function decodeCells(cells) {
        var s = '', i, b, v, code;
        for (i = 0; i < cells.length; i++) {
            v = cells[i] | 0;
            for (b = 0; b < 4; b++) {
                code = (v >> (b * 8)) & 0xFF;
                if (code === 0) {
                    return s;
                }
                s += String.fromCharCode(code);
            }
        }
        return s;
    }

    Bridge.on('doc:open', function (type, own) {
        store = {};
        state.type = type | 0;
        state.own = (own | 0) === 1;
    });

    Bridge.on('doc:text', function (field, part) {
        var cells = Array.prototype.slice.call(arguments, 2);
        var f = field | 0;
        if (!store[f]) {
            store[f] = [];
        }
        store[f][part | 0] = decodeCells(cells);
    });

    Bridge.on('doc:show', function () { show(); });
    Bridge.on('doc:hide', function () { hide(); });

    function announceReady(tries) {
        if (Bridge.available()) {
            Bridge.emit('doc:ready');
            return;
        }
        if (tries > 0) {
            setTimeout(function () { announceReady(tries - 1); }, 250);
        }
    }

    closeBtn.addEventListener('click', function (e) {
        e.stopPropagation();
        close();
    });

    root.addEventListener('click', function (e) {
        if (e.target === root || e.target === wrap) {
            close();
        }
    });

    document.addEventListener('keydown', function (e) {
        if (e.key === 'Escape' || e.key === 'Esc') {
            close();
            return;
        }
        if (!Bridge.available() && e.key >= '1' && e.key <= '8') {
            loadDemo(TYPES[(+e.key) - 1], true);
        }
    });

    var DEMO = {
        KTA: {
            NAME: 'Frans Kesten', RANK: 'Sersan Mayor', ORG: 'Kepolisian Nexvorin',
            ID: '4821', SKIN: '287',
            BODY: 'Adalah benar data di atas merupakan anggota Kepolisian Nexvorin'
        },
        BPJS: {
            ID: '1048', NAME: 'Frans Kesten', CLASS: 'II', BIRTH: '14/08/1998',
            NIK: '3174092808980001', EXPIRY: '23 Hari 4 Jam'
        },
        SKS: {
            NAME: 'Frans Kesten', GENDER: 'Laki-Laki', BIRTH: '14/08/1998',
            ISSUE: '21/11/2026', BODY: 'Layak bekerja tanpa batasan medis',
            EXPIRY: '24 Hari', OFFICER: 'dr. Rama Adiputra', RANK: 'Dokter Umum'
        },
        SKCK: {
            NAME: 'Frans Kesten', BIRTH: '14/08/1998', ISSUE: '21/11/2026',
            BODY: 'Tidak ditemukan catatan kriminal', EXPIRY: '24 Hari',
            OFFICER: 'Bripka Dimas Pratama', RANK: 'Kanit Reskrim'
        },
        SKWB: {
            NAME: 'Frans Kesten', GENDER: 'Laki-Laki', BIRTH: '14/08/1998',
            ISSUE: '21/11/2026', BODY: 'Warga baru Kota Nexvorin', EXPIRY: '7 Hari',
            OFFICER: 'Budi Santoso', RANK: 'Kepala Disdukcapil'
        },
        SP: {
            NAME: 'Frans Kesten', GENDER: 'Laki-Laki', BIRTH: '14/08/1998',
            ISSUE: '21/11/2026', BODY: 'Lulus tes psikologi dan dinyatakan layak',
            EXPIRY: '24 Hari', OFFICER: 'Dr. Sari Wulandari', RANK: 'Psikolog Klinis'
        },
        KTP: {
            NAME: 'Frans Kesten', BIRTH: '14/08/1998', GENDER: 'Laki-Laki',
            ORIGIN: 'United State', HEIGHT: '178 cm', WEIGHT: '72 kg',
            EXPIRY: '21/11/2031', NIK: '3174092808980001'
        },
        LICENSE: {
            PART1: 'Frans', PART2: 'Kesten', BIRTH: '14/08/1998', GENDER: 'Laki-Laki',
            LIC_STAT0: 'YES', LIC_DATE0: '21/11/2031',
            LIC_STAT1: 'YES', LIC_DATE1: '02/03/2029',
            LIC_STAT2: 'NO', LIC_DATE2: '-',
            LIC_STAT3: 'YES', LIC_DATE3: '18/06/2028',
            LIC_STAT4: 'NO', LIC_DATE4: '-',
            LIC_STAT5: 'NO', LIC_DATE5: '-'
        }
    };

    function loadDemo(name, own) {
        var data = DEMO[name];
        if (!data) return;
        store = {};
        Object.keys(data).forEach(function (k) {
            store[F[k]] = [String(data[k])];
        });
        state.type = TYPES.indexOf(name);
        state.own = own !== false;
        show();
    }

    if (Bridge.available()) {
        announceReady(80);
    } else {
        document.body.classList.add('preview');
        var q = new URLSearchParams(window.location.search);
        var pick = (q.get('doc') || 'KTP').toUpperCase();
        loadDemo(DEMO[pick] ? pick : 'KTP', q.get('milik') !== '0');
    }
})();
