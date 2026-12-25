(function () {
    'use strict';

    var MAX_KMH = 320;

    var ICONS = {
        engine: '<path d="M4 17a8 8 0 0 1 16 0"/><path d="M12 17 16.2 11.6"/><circle cx="12" cy="17" r="1.6"/><path d="M4 17h16"/>',
        car: '<path d="M5.5 9.5h13a2.6 2.6 0 0 1 2.6 2.6v4.4H2.9v-4.4A2.6 2.6 0 0 1 5.5 9.5z"/><path d="M3 13.8h18M7 17.2v1.8M17 17.2v1.8"/>',
        light: '<path d="M3.5 8.2c3.2 0 5.3 1.6 5.3 3.8s-2.1 3.8-5.3 3.8"/><path d="M12.6 8.8h8.4M12.6 12h8.4M12.6 15.2h8.4"/>',
        fuel: '<path d="M12 3.5c3.2 4.2 5.5 7.2 5.5 10.2a5.5 5.5 0 0 1-11 0c0-3 2.3-6 5.5-10.2z"/><path d="M9.2 14.2a2.9 2.9 0 0 0 2.8 2.6"/>',
        belt: '<rect x="2.5" y="10.8" width="19" height="2.8" rx="1" transform="rotate(-45 12 12)"/><rect x="10" y="8.8" width="4" height="6.4" rx="1" transform="rotate(-45 12 12)"/>',
        lock: '<rect x="5.5" y="11" width="13" height="9.5" rx="2"/><path d="M8.5 11V8a3.5 3.5 0 0 1 7 0v3" fill="none"/>'
    };

    function $(id) { return document.getElementById(id); }

    function clamp(v, lo, hi) { return v < lo ? lo : (v > hi ? hi : v); }

    function num(v) { return Number(v) || 0; }

    function tog(el, cls, on) {
        if (el) { el.classList.toggle(cls, !!on); }
    }

    function buildIcons() {
        var slots = document.querySelectorAll('#s3 [data-ico]'), i, key;
        for (i = 0; i < slots.length; i++) {
            key = slots[i].getAttribute('data-ico');
            var ico = slots[i].querySelector('.ico');
            if (ico && ICONS[key]) {
                ico.innerHTML = '<svg viewBox="0 0 24 24">' + ICONS[key] + '</svg>';
            }
        }
    }

    var el = {
        spd: $('s3Spd'),
        fill: $('s3Fill'),
        eng: $('s3Eng'),
        car: $('s3Car'),
        light: $('s3Light'),
        fuel: $('s3Fuel'),
        fuelBar: $('s3FuelBar'),
        healBar: $('s3Heal'),
        belt: $('s3Belt'),
        lock: $('s3Lock')
    };

    function render(s) {
        if (!s) { return; }

        var kmh = (s.kmh !== undefined && s.kmh !== null)
            ? num(s.kmh)
            : num(s.speed) * 1.609344;
        kmh = Math.round(clamp(kmh, 0, 999));

        var f = clamp(kmh / MAX_KMH, 0, 1);
        var hp = clamp(Math.round(num(s.health)), 0, 100);
        var fuel = clamp(Math.round(num(s.fuel)), 0, 100);

        if (el.spd) { el.spd.textContent = String(kmh); }
        if (el.fill) { el.fill.style.width = (f * 100).toFixed(2) + '%'; }
        if (el.fill) { tog(el.fill.parentNode, 'full', f >= 0.95); }
        if (el.healBar) { el.healBar.style.width = hp + '%'; }
        if (el.fuelBar) { el.fuelBar.style.width = fuel + '%'; }

        tog(el.car, 'off', !!s.totaled);
        tog(el.car, 'warn', !s.totaled && hp > 0 && hp <= 40);
        tog(el.eng, 'eng-on', !!s.engine);
        tog(el.eng, 'eng-off', !s.engine);

        tog(el.light, 'off', !s.lights);
        tog(el.fuel, 'warn', fuel <= 15);
        tog(el.belt, 'warn', !s.buckled);
        tog(el.lock, 'warn', !!s.locked);
    }

    buildIcons();

    window.Speedo3 = { render: render };
})();
