(function () {
    'use strict';

    var SHOW_MS = 7500;
    var root = document.getElementById('ann');
    var titleEl = document.getElementById('judul');
    var descEl = document.getElementById('desc');
    var fill = document.getElementById('fill');

    var parts = { 0: [], 1: [] };
    var hideTimer = null;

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

    function hide() {
        clearTimeout(hideTimer);
        root.classList.remove('is-on');
    }

    function show() {
        clearTimeout(hideTimer);
        root.classList.remove('is-on');
        void root.offsetWidth;
        fill.style.animation = 'none';
        void fill.offsetWidth;
        fill.style.animation = '';
        root.classList.add('is-on');
        hideTimer = setTimeout(hide, SHOW_MS + 300);
    }

    var handlers = {
        'announce:text': function (idx) {
            var n = Number(idx) || 0;
            var field = Math.floor(n / 16), chunk = n % 16;
            var cells = Array.prototype.slice.call(arguments, 1);
            if (!parts[field]) { return; }
            parts[field][chunk] = cells;
        },
        'announce:show': function () {
            titleEl.textContent = decode(parts[0]);
            descEl.textContent = decode(parts[1]);
            root.classList.toggle('no-title', !titleEl.textContent);
            parts = { 0: [], 1: [] };
            show();
        },
        'announce:hide': function () {
            hide();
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
        if (bind()) { emit('announce:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        var q = new URLSearchParams(window.location.search);
        titleEl.textContent = '';
        descEl.textContent = q.get('teks') ||
            'Pembagian bantuan sosial sudah dibuka. Silakan cek kantor kelurahan terdekat dengan membawa KTP.';
        root.classList.toggle('no-title', true);
        show();
    }

    window.AnnounceUI = { handlers: handlers, decode: decode };
})();
