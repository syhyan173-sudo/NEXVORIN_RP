(function () {
    'use strict';

    var root = document.getElementById('login');
    var ids = ['judul', 'nama', 'ip', 'admin', 'tanggal', 'durasi', 'alasan', 'footer'];
    var parts = {};
    var i;
    for (i = 0; i < ids.length; i++) { parts[i] = []; }

    function decode(chunks) {
        var out = '', k, a, j, v, c;
        for (k = 0; k < chunks.length; k++) {
            if (!chunks[k]) { continue; }
            for (a = 0; a < chunks[k].length; a++) {
                v = chunks[k][a];
                for (j = 0; j < 4; j++) {
                    c = (v >>> (j * 8)) & 255;
                    if (c === 0) { return out; }
                    out += String.fromCharCode(c);
                }
            }
        }
        return out;
    }

    function set(id, field) {
        document.getElementById(id).textContent = decode(parts[field]);
    }

    var handlers = {
        'banlogin:text': function (idx) {
            var n = Number(idx) || 0;
            var field = Math.floor(n / 16), chunk = n % 16;
            var cells = Array.prototype.slice.call(arguments, 1);
            if (!parts[field]) { return; }
            parts[field][chunk] = cells;
        },
        'banlogin:show': function () {
            set('judul', 0);
            set('nama', 1);
            set('ip', 2);
            set('admin', 3);
            set('tanggal', 4);
            set('durasi', 5);
            set('alasan', 6);
            set('footer', 7);
            for (var k = 0; k < ids.length; k++) { parts[k] = []; }
            root.classList.add('is-on');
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

    document.getElementById('quit').addEventListener('click', function () {
        emit('banlogin:quit');
    });

    (function announce(tries) {
        if (bind()) { emit('banlogin:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        document.getElementById('judul').textContent = 'AKUN DIBLOKIR';
        document.getElementById('nama').textContent = '(nama karakter)';
        document.getElementById('ip').textContent = '(ip)';
        document.getElementById('admin').textContent = '(nama admin)';
        document.getElementById('tanggal').textContent = '(tanggal)';
        document.getElementById('durasi').textContent = '(durasi)';
        document.getElementById('alasan').textContent = '(alasan dari admin)';
        document.getElementById('footer').textContent = '(keterangan appeal)';
        root.classList.add('is-on');
    }

    window.BanLoginUI = { handlers: handlers, decode: decode };
})();
