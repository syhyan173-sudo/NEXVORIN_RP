(function () {
    'use strict';

    var Bridge = {
        available: function () {
            return !!(window.cef && typeof window.cef.emit === 'function');
        },
        emit: function () {
            try {
                var args = Array.prototype.slice.call(arguments);
                if (Bridge.available()) {
                    window.cef.emit.apply(window.cef, args);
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

    var root = document.getElementById('pb');
    var iconEl = document.getElementById('pbIcon');
    var titleEl = document.getElementById('pbTitle');
    var subEl = document.getElementById('pbSub');
    var pctEl = document.getElementById('pbPercent');
    var fillEl = document.getElementById('pbFill');
    var timeEl = document.getElementById('pbTime');

    function svg(inner) {
        return '<svg viewBox="0 0 24 24" aria-hidden="true">' + inner + '</svg>';
    }

    var ICONS = {
        food: svg('<path d="M3 3v5a3 3 0 0 0 6 0V3"/><path d="M6 11v10"/><ellipse cx="17" cy="6.5" rx="2.8" ry="3.8"/><path d="M17 10.3V21"/>'),
        drink: svg('<path d="M7 3h10l-1.2 8.2a3.8 3.8 0 0 1-7.6 0z"/><path d="M12 15.2V21"/><path d="M8.5 21h7"/>'),
        smoke: svg('<rect x="2.5" y="13" width="14" height="4" rx="1"/><path d="M16.5 13v4"/><path d="M19.5 9c-1.2-1-1.2-2 0-3s1.2-2 0-3.2"/>'),
        lock: svg('<rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/><path d="M12 15v2"/>'),
        wrench: svg('<path d="M14.7 6.3a1 1 0 0 0 0 1.4l1.6 1.6a1 1 0 0 0 1.4 0l3.77-3.77a6 6 0 0 1-7.94 7.94l-6.91 6.91a2.12 2.12 0 0 1-3-3l6.91-6.91a6 6 0 0 1 7.94-7.94l-3.76 3.76z"/>'),
        pickaxe: svg('<path d="M5 19 13 11"/><path d="M2.5 9.5C7 4 14 3 21 5.5 16 7 13 9 11.5 12.5 8 11 5 10.5 2.5 9.5Z"/>'),
        axe: svg('<path d="M6 19 15 10"/><path d="M10 4C14 2.5 19 3.5 20.5 6.5 18 7.5 16 8.5 14.5 10 12.5 8.5 11 7.5 10 4Z"/>'),
        fish: svg('<path d="M3 21 16 7"/><path d="M16 7c.5 5 0 9-2.5 12"/><circle cx="13.5" cy="19.5" r=".8"/>'),
        sprout: svg('<path d="M12 21v-9"/><path d="M12 12C12 7 8.5 4.5 4 5c0 5 3.5 7.5 8 7z"/><path d="M12 13c0-4.5 3.5-7 8-6.5-.2 4.8-3.5 6.5-8 6.5z"/>'),
        cook: svg('<circle cx="10.5" cy="13" r="6.5"/><circle cx="10.5" cy="13" r="2.2"/><path d="M15.5 9.5 21 6"/>'),
        hammer: svg('<path d="M13 4 20 11 17 14 10 7Z"/><path d="M11.5 8.5 3.5 16.5 5.5 18.5 13.5 10.5"/>'),
        needle: svg('<path d="M4 20 16 8"/><path d="M16 8l3-3 2 2-3 3"/>'),
        medic: svg('<path d="M9.5 3h5v6.5H21v5h-6.5V21h-5v-6.5H3v-5h6.5z"/>'),
        box: svg('<path d="M3.5 7.5 12 3l8.5 4.5v9L12 21l-8.5-4.5z"/><path d="M3.5 7.5 12 12l8.5-4.5M12 12v9"/>'),
        shield: svg('<path d="M12 3 20 6v6c0 4.5-3.4 7.8-8 9-4.6-1.2-8-4.5-8-9V6z"/>'),
        gear: svg('<circle cx="12" cy="12" r="3"/><path d="M12 2.8v3M12 18.2v3M2.8 12h3M18.2 12h3M5.5 5.5l2.1 2.1M16.4 16.4l2.1 2.1M5.5 18.5l2.1-2.1M16.4 7.6l2.1-2.1"/>')
    };

    var SUB = {
        food: 'Sedang menikmati makanan',
        drink: 'Sedang menikmati minuman',
        smoke: 'Sedang menikmati rokok',
        lock: 'Sedang membuka kunci',
        wrench: 'Sedang memperbaiki',
        pickaxe: 'Sedang menambang',
        axe: 'Sedang menebang kayu',
        fish: 'Sedang memancing',
        sprout: 'Sedang memanen',
        cook: 'Sedang memasak',
        hammer: 'Sedang merakit barang',
        needle: 'Sedang menjahit',
        medic: 'Sedang mengobati',
        box: 'Sedang memuat barang',
        shield: 'Sedang memakai perlengkapan',
        gear: 'Harap tunggu sampai selesai'
    };

    function unpack(ints) {
        var s = '';
        for (var k = 0; k < ints.length; k++) {
            var v = ints[k] | 0;
            for (var b = 0; b < 4; b++) {
                var c = (v >> (8 * b)) & 255;
                if (!c) { return s; }
                s += String.fromCharCode(c);
            }
        }
        return s;
    }

    function render(title, key, pct, left, sub) {
        var k = ICONS[key] ? key : 'gear';
        iconEl.innerHTML = ICONS[k];
        titleEl.textContent = title || 'Aktivitas';
        subEl.textContent = sub || SUB[k];
        pctEl.textContent = pct + '%';
        timeEl.textContent = left > 0 ? left + 's' : '';
        setFill(pct);
    }

    function setFill(pct) {
        if (!root.classList.contains('is-on')) {
            fillEl.style.transition = 'none';
            fillEl.style.width = pct + '%';
            void fillEl.offsetWidth;
            fillEl.style.transition = '';
        } else {
            fillEl.style.width = pct + '%';
        }
    }

    Bridge.on('pb:state', function () {
        var a = Array.prototype.slice.call(arguments);
        var title = unpack(a.slice(0, 8));
        var key = unpack(a.slice(8, 11));
        var pct = Math.max(0, Math.min(100, a[11] | 0));
        var left = Math.max(0, a[12] | 0);
        var sub = unpack(a.slice(13, 21));
        render(title, key, pct, left, sub);
    });

    Bridge.on('pb:show', function () {
        root.classList.add('is-on');
    });

    Bridge.on('pb:hide', function () {
        root.classList.remove('is-on');
    });

    (function announceReady() {
        if (Bridge.available()) {
            Bridge.emit('pb:ready');
            return;
        }
        setTimeout(announceReady, 100);
    })();
})();
