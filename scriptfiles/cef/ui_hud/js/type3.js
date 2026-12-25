(function () {
    'use strict';

    var ICONS = {
        mic: '<rect x="8.5" y="3" width="7" height="11" rx="3.5"/><path d="M5.5 11.5a6.5 6.5 0 0 0 13 0M12 18v2.5"/>',
        thirst: '<path d="M5.5 8.5h13l-1.6 11.5H7.1z"/><path d="M13.5 8.5 14.6 5.2h2.2"/><path d="M8 13.2h8"/>',
        stress: '<path d="M9.5 21v-2.6c-2.6-.6-4.5-2.9-4.5-5.7 0-.9.2-1.8.6-2.6A5 5 0 0 1 9 3.6c1.4-.9 3.5-.9 4.9 0 1.6-.4 3.1.1 4 1.3 1.6.7 2.6 2.3 2.6 4.1 0 .9-.2 1.8-.6 2.6l1.2 2.2-2.3.5c-.5 1.4-1.8 2.3-3.4 2.3V21"/><path d="M4.5 12.5h2l1.2-2.2 1.6 4.4 1.4-2.8 1.2 1.2h1.6"/>',
        hunger: '<path d="M5 19 7 5.5C13 4.5 18.5 6 19.5 10.5z"/><path d="M9 11.5c3-1 5-.5 6-2"/><circle cx="10" cy="15" r=".8"/><circle cx="13.5" cy="12.3" r=".8"/>',
        moon: '<path d="M20 14.5A8 8 0 0 1 9.5 4a8 8 0 1 0 10.5 10.5z"/>',
        sun: '<circle cx="12" cy="12" r="4"/><path d="M12 2.5v2.2M12 19.3v2.2M2.5 12h2.2M19.3 12h2.2M5.3 5.3l1.6 1.6M17.1 17.1l1.6 1.6M5.3 18.7l1.6-1.6M17.1 6.9l1.6-1.6"/>',
        calendar: '<rect x="3.5" y="5" width="17" height="15.5" rx="2.5"/><path d="M3.5 10h17M8 3v4M16 3v4"/>',
        alt: '<path d="M3 17h18M7 17a5 5 0 0 1 10 0M12 4v4M5.6 9.6l1.8 1.8M18.4 9.6l-1.8 1.8"/>'
    };

    function $(id) { return document.getElementById(id); }

    function clamp(v, lo, hi) { return v < lo ? lo : (v > hi ? hi : v); }

    function num(v) { return Number(v) || 0; }

    function pct(v) { return clamp(Math.round(num(v)), 0, 100) + '%'; }

    function svg(inner) {
        return '<svg viewBox="0 0 24 24">' + inner + '</svg>';
    }

    function unpack(args) {
        var out = '', i, j, v, c;
        for (i = 0; i < args.length; i++) {
            v = args[i] | 0;
            for (j = 0; j < 4; j++) {
                c = (v >> (j * 8)) & 0xFF;
                if (c === 0) { return out; }
                out += String.fromCharCode(c);
            }
        }
        return out;
    }

    function pad2(n) { n = Math.abs(num(n)) % 100; return (n < 10 ? '0' : '') + n; }

    var DIRS = ['North', 'North East', 'East', 'South East', 'South', 'South West', 'West', 'North West'];

    var Type3 = {};
    var lastHour = 12;

    function applySun() {
        var el = $('envSunIco');
        if (!el) { return; }
        var night = lastHour >= 18 || lastHour < 6;
        var want = night ? '1' : '0';
        if (el.getAttribute('data-night') !== want) {
            el.setAttribute('data-night', want);
            el.innerHTML = svg(ICONS[night ? 'moon' : 'sun']);
        }
    }


    Type3.icons = function () {
        var slots = document.querySelectorAll('#hbe3 .h3-ic .ico, #hbe3 .h3-mic .ico'), i, key;
        for (i = 0; i < slots.length; i++) {
            key = slots[i].parentNode.getAttribute('data-k');
            slots[i].innerHTML = svg(ICONS[key] || '');
        }
        var env = { envWindIco: 'calendar', envAltIco: 'alt' };
        for (var id in env) {
            var el = $(id);
            if (el) { el.innerHTML = svg(ICONS[env[id]]); }
        }
        applySun();
    };


    Type3.clock = function (h, m) {
        var el = $('envTime');
        if (el) { el.textContent = pad2(h) + ':' + pad2(m); }
        lastHour = Math.abs(num(h)) % 24;
        applySun();
    };

    Type3.weather = function (args) {
        var el = $('envWeather');
        if (el) { el.textContent = unpack(args) || '-'; }
    };

    var DAYS = ['Minggu', 'Senin', 'Selasa', 'Rabu', 'Kamis', 'Jumat', 'Sabtu'];

    Type3.date = function (y, m, d) {
        var w = $('envWind'), s = $('envSpeed');
        if (w) { w.textContent = pad2(m) + '/' + pad2(d) + '/' + num(y); }
        if (s) { s.textContent = DAYS[new Date(num(y), num(m) - 1, num(d)).getDay()]; }
    };

    Type3.wind = function (deg, kmh, alt) {
        var a = $('envAlt');
        if (a) { a.innerHTML = Math.round(num(alt)) + '<sup>M</sup>'; }
    };


    Type3.hbe = function (health, armor, hunger, thirst, stress, mic) {
        var a = clamp(num(armor), 0, 100), segs, i, f, lvl, on, icon;

        segs = document.querySelectorAll('#hbe3 .h3-seg b');
        for (i = 0; i < segs.length; i++) {
            f = clamp(a / 25 - i, 0, 1);
            segs[i].style.setProperty('--f', f.toFixed(3));
        }

        var hp = $('h3Hp');
        if (hp) { hp.style.width = pct(health); }

        var th = $('h3v_thirst'), hu = $('h3v_hunger'), st = $('h3v_stress');
        if (th) { th.style.width = pct(thirst); }
        if (hu) { hu.style.width = pct(hunger); }
        if (st) { st.style.width = pct(stress); }

        lvl = Math.ceil(clamp(num(mic), 0, 100) / 34);
        var bars = document.querySelectorAll('#hbe3 .h3-lvl i');
        for (i = 0; i < bars.length; i++) {
            bars[i].classList.toggle('on', i < lvl);
        }

        icon = document.querySelector('#hbe3 .h3-ic[data-k="thirst"]');
        if (icon) { icon.classList.toggle('off', num(thirst) <= 0); }
        icon = document.querySelector('#hbe3 .h3-ic[data-k="stress"]');
        if (icon) { icon.classList.toggle('off', num(stress) <= 0); }
        icon = document.querySelector('#hbe3 .h3-ic[data-k="hunger"]');
        if (icon) { icon.classList.toggle('off', num(hunger) <= 0); }
    };

    window.Type3 = Type3;
})();
