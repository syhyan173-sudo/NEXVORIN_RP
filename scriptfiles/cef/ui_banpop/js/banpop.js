(function () {
    'use strict';

    var root = document.getElementById('pop');
    var reasonEl = document.getElementById('alasan');
    var adminEl = document.getElementById('admin');
    var durasiEl = document.getElementById('durasi');
    var tanggalEl = document.getElementById('tanggal');
    var fill = document.getElementById('fill');

    var parts = { 0: [], 1: [], 2: [], 3: [] };

    function decode(chunks) {
        var out = '', k, i, j, v, c;
        for (k = 0; k < chunks.length; k++) {
            if (!chunks[k]) { continue; }
            for (i = 0; i < chunks[k].length; i++) {
                v = chunks[k][i];
                for (j = 0; j < 4; j++) {
                    c = (v >>> (j * 8)) & 255;
                    if (c === 0) { return out; }
                    out += String.fromCharCode(c);
                }
            }
        }
        return out;
    }

    function show() {
        root.classList.remove('is-on');
        void root.offsetWidth;
        fill.style.animation = 'none';
        void fill.offsetWidth;
        fill.style.animation = '';
        root.classList.add('is-on');
    }

    var handlers = {
        'banpop:text': function (idx) {
            var n = Number(idx) || 0;
            var field = Math.floor(n / 16), chunk = n % 16;
            var cells = Array.prototype.slice.call(arguments, 1);
            if (!parts[field]) { return; }
            parts[field][chunk] = cells;
        },
        'banpop:show': function () {
            reasonEl.textContent = decode(parts[0]);
            adminEl.textContent = decode(parts[1]);
            durasiEl.textContent = decode(parts[2]);
            tanggalEl.textContent = decode(parts[3]);
            parts = { 0: [], 1: [], 2: [], 3: [] };
            show();
        }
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
        if (bind()) { emit('banpop:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        reasonEl.textContent = '(alasan dari admin)';
        adminEl.textContent = '(nama admin)';
        durasiEl.textContent = '(durasi)';
        tanggalEl.textContent = '(tanggal)';
        show();
    }

    window.BanPopUI = { handlers: handlers, decode: decode };
})();
