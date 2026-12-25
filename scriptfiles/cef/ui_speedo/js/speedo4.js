(function () {
    'use strict';

    var NS = 'http://www.w3.org/2000/svg';
    var SLANT = 0.41;
    var GEAR_TOP = [0, 22, 42, 62, 85, 110, 150];

    var ICONS = {
        belt: '<circle class="f" cx="12" cy="4.6" r="2.4"/><path d="M8.2 21v-6.4a3.8 3.8 0 0 1 7.6 0V21"/><path d="M7.4 10.4 16.6 17.8"/>',
        light: '<path d="M3.5 8.2c3.2 0 5.3 1.6 5.3 3.8s-2.1 3.8-5.3 3.8"/><path d="M12.6 8.8h8.4M12.6 12h8.4M12.6 15.2h8.4"/>',
        engine: '<path d="M4 17a8 8 0 0 1 16 0"/><path d="M12 17 16.2 11.6"/><circle class="f" cx="12" cy="17" r="1.6"/><path d="M4 17h16"/>',
        door: '<rect x="5.5" y="3.5" width="13" height="17" rx="2.2"/><path d="M5.5 12h13"/><path d="M14.5 15.6h2.4"/>',
        car: '<path d="M5.5 9.5h13a2.6 2.6 0 0 1 2.6 2.6v4.4H2.9v-4.4A2.6 2.6 0 0 1 5.5 9.5z"/><path d="M3 13.8h18M7 17.2v1.8M17 17.2v1.8"/>',
        fuel: '<rect x="3.5" y="4" width="10.5" height="16.5" rx="1.8"/><path d="M14 9.5h2.2l2.3 2.3V18a1.3 1.3 0 0 0 2.6 0V8.6L18.6 5.8"/><path d="M6.8 8h4"/>',
        battery: '<rect x="2.8" y="7.2" width="15.6" height="10" rx="2"/><path d="M21.2 10.4v3.2"/><path d="M10.4 9.4 8.6 12.6h3.2l-1.8 3"/>'
    };

    var el = { segs: [], built: false };

    function clamp(v, lo, hi) { return v < lo ? lo : (v > hi ? hi : v); }
    function num(v) { return Number(v) || 0; }

    function svgEl(name, attrs, parent) {
        var n = document.createElementNS(NS, name), k;
        for (k in attrs) {
            if (attrs.hasOwnProperty(k)) { n.setAttribute(k, attrs[k]); }
        }
        if (parent) { parent.appendChild(n); }
        return n;
    }

    function iconSvg(parent, id, key, x, y, size) {
        var n = svgEl('svg', { id: id, x: x, y: y, width: size, height: size, viewBox: '0 0 24 24', 'class': 'ico' }, parent);
        n.innerHTML = ICONS[key];
        return n;
    }

    function setText(node, text) {
        if (node && node.textContent !== text) { node.textContent = text; }
    }

    function setIcon(node, state, pulse) {
        if (!node) { return; }
        node.setAttribute('class', 'ico' + (state ? ' ' + state : '') + (pulse ? ' pulse' : ''));
    }

    function setFuelLow(low) {
        if (el.fuelFill) { el.fuelFill.setAttribute('class', low ? 'fuel-fill low' : 'fuel-fill'); }
    }

    function setDash(path, pct) {
        if (path) { path.setAttribute('stroke-dasharray', clamp(Math.round(pct), 0, 100) + ' 100'); }
    }

    function estimateRpmGear(mph, engine) {
        if (!engine) { return { rpm: 0, gear: 'N' }; }
        if (!(mph > 0)) { return { rpm: 1.0, gear: 'N' }; }
        var g = 1;
        while (g < 6 && mph > GEAR_TOP[g]) { g++; }
        var lo = GEAR_TOP[g - 1], hi = GEAR_TOP[g];
        var f = clamp((mph - lo) / (hi - lo), 0, 1);
        return { rpm: 1.0 + f * 6.6, gear: String(g) };
    }

    function paintRpm(rpm) {
        var i, sg, on, part;
        for (i = 0; i < el.segs.length; i++) {
            sg = el.segs[i];
            on = rpm >= sg.hi - 1e-6;
            part = !on && rpm > sg.lo;
            sg.node.setAttribute('class', 'seg' + (sg.red ? ' red' : '') + (on ? ' on' : (part ? ' part' : '')));
        }
    }

    function paintGears(gear) {
        var v, n;
        for (v = 0; v <= 8; v++) {
            n = el.num && el.num[v];
            if (n) {
                n.setAttribute('class', 's4-num' + (v >= 7 ? ' red' : '') + (v <= gear ? ' ok' : ''));
            }
        }
    }

    function build() {
        var svg = document.getElementById('s4svg');
        if (!svg) { return; }
        var gL, gT, i, k, lo, hi, yt, yb, xbl, W = 36, H = 25, pts, node;

        gL = svgEl('g', { 'class': 'rpm-left' }, svg);
        for (i = 0; i < 7; i++) {
            yt = 100 + (6 - i) * 29;
            yb = yt + H;
            xbl = 183 - (6 - i) * 29 * SLANT;
            pts = [
                [xbl, yb], [xbl + W, yb],
                [xbl + W + SLANT * H, yt], [xbl + SLANT * H, yt]
            ].map(function (p) { return p[0].toFixed(1) + ',' + p[1].toFixed(1); }).join(' ');
            node = svgEl('polygon', { points: pts, 'class': 'seg' }, gL);
            el.segs.push({ node: node, lo: 2 * i / 7, hi: 2 * (i + 1) / 7, red: false });
        }

        gT = svgEl('g', { 'class': 'rpm-top' }, svg);
        var X0 = 236, X1 = 562, PITCH = (X1 - X0) / 16, SEGW = 15;
        for (k = 0; k < 16; k++) {
            lo = 2 + k * 0.375;
            hi = lo + 0.375;
            node = svgEl('rect', {
                x: (X0 + k * PITCH).toFixed(1), y: 100, width: SEGW, height: H,
                'class': 'seg' + (lo >= 6 - 1e-6 ? ' red' : '')
            }, gT);
            el.segs.push({ node: node, lo: lo, hi: hi, red: lo >= 6 - 1e-6 });
        }

        el.num = {};
        el.num[2] = svgEl('text', { x: 200, y: 86, 'class': 's4-num', 'text-anchor': 'middle' }, svg);
        el.num[2].textContent = '2';
        for (i = 3; i <= 8; i++) {
            el.num[i] = svgEl('text', {
                x: (X0 + (i - 2) * (X1 - X0) / 6).toFixed(1), y: 86,
                'class': 's4-num' + (i >= 7 ? ' red' : ''), 'text-anchor': 'middle'
            }, svg);
            el.num[i].textContent = String(i);
        }
        el.num[0] = svgEl('text', { x: 88, y: 296, 'class': 's4-num', 'text-anchor': 'middle' }, svg);
        el.num[0].textContent = '0';
        el.num[1] = svgEl('text', { x: 124, y: 208, 'class': 's4-num', 'text-anchor': 'middle' }, svg);
        el.num[1].textContent = '1';

        svgEl('path', { d: 'M168 300 L226 140', 'class': 'track' }, svg);
        el.fuelFill = svgEl('path', { d: 'M168 300 L226 140', 'class': 'fuel-fill', pathLength: 100, 'stroke-dasharray': '0 100' }, svg);
        svgEl('path', { d: 'M186 300 L234 170', 'class': 'track' }, svg);
        el.hpFill = svgEl('path', { d: 'M186 300 L234 170', 'class': 'hp-fill', pathLength: 100, 'stroke-dasharray': '0 100' }, svg);

        el.fuelIco = iconSvg(svg, 's4Fuel', 'fuel', 206, 266, 32);
        el.vehIco2 = iconSvg(svg, 's4VehBottom', 'car', 246, 266, 32);

        svgEl('text', { x: 262, y: 158, 'class': 'lbl' }, svg).textContent = 'GEAR';
        el.gear = svgEl('text', { x: 262, y: 224, 'class': 'gear' }, svg);
        el.gear.textContent = 'N';

        el.spd = svgEl('text', { x: 520, y: 221, 'class': 's4-spd', 'text-anchor': 'end' }, svg);
        el.spd.textContent = '0';
        svgEl('text', { transform: 'translate(577 183) rotate(-90)', 'class': 's4-unit', 'text-anchor': 'middle' }, svg).textContent = 'MPH';

        el.belt = iconSvg(svg, 's4Belt', 'belt', 352, 244, 32);
        el.light = iconSvg(svg, 's4Light', 'light', 400, 244, 32);
        el.eng = iconSvg(svg, 's4Eng', 'engine', 448, 244, 32);
        el.door = iconSvg(svg, 's4Door', 'door', 496, 244, 32);
        el.car = iconSvg(svg, 's4Car', 'car', 544, 244, 32);

        el.vehName = svgEl('text', { x: 352, y: 299, 'class': 's4-name', 'dominant-baseline': 'central' }, svg);
        el.vehName.textContent = 'KENDARAAN';
        el.plate = svgEl('text', { x: 576, y: 299, 'class': 'odo', 'text-anchor': 'end', 'dominant-baseline': 'central' }, svg);
        el.plate.textContent = 'No plate';

        el.built = true;
    }

    function info(name, plate) {
        if (!el.built) { return; }
        setText(el.vehName, String(name || 'KENDARAAN').toUpperCase());
        setText(el.plate, String(plate || 'No plate'));
    }

    function render(s) {
        if (!s || !el.built) { return; }

        var mph = clamp(Math.round(num(s.speed)), 0, 999);
        var fuel = clamp(Math.round(num(s.fuel)), 0, 100);
        var hp = clamp(Math.round(num(s.health)), 0, 100);
        var est = estimateRpmGear(mph, !!s.engine);

        var buckled = !!s.buckled, lights = !!s.lights, engine = !!s.engine;
        var locked = !!s.locked, totaled = !!s.totaled;

        setText(el.spd, String(mph));
        setText(el.gear, est.gear);
        paintGears(parseInt(est.gear, 10) || 0);

        paintRpm(est.rpm);
        setDash(el.fuelFill, fuel);
        setFuelLow(fuel <= 15);
        setDash(el.hpFill, hp);

        setIcon(el.belt, buckled ? 'on' : 'warn', !buckled);
        setIcon(el.light, lights ? 'on' : '', false);
        setIcon(el.eng, engine ? 'on' : '', false);
        setIcon(el.door, locked ? 'on' : 'warn', false);
        setIcon(el.car, totaled ? 'warn' : '', false);
        setIcon(el.fuelIco, fuel <= 15 ? 'warn' : 'fuel-on', false);
        setIcon(el.vehIco2, hp > 0 ? 'hp-on' : '', false);
    }

    build();

    window.Speedo4 = { render: render, info: info, estimateRpmGear: estimateRpmGear };
})();
