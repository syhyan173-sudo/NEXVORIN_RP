
(function () {
    'use strict';

    var NS = 'http://www.w3.org/2000/svg';

    var CX = 121;
    var CY = 104;

    var A0 = 135;
    var SWEEP = 270;
    var REDLINE_FROM = 360;

    var MAX_KMH = 320;

    var R_SPEED = 87;
    var R_FUEL = 75;
    var R_HEAL = 68;

    var C = {
        red: '#e0102c',
        speedTrack: '#0c0d0f',
        ringTrack: '#4a5153',
        fuel: '#f09a4c',
        heal: '#d45858',
        batt: '#58a6f0',
        txt: '#ebe9ea',
        unit: '#bfc2c3',
        gearTxt: '#e8242e',
        gearBox: 'rgba(12,11,11,0.88)',
        ico: '#e6eaed',
        icoWarn: '#ff3b4e',
        icoOn: '#42c5ff',
        icoDim: 'rgba(230,234,237,0.38)'
    };

    var svg = null;
    var built = false;
    var els = {};


    function clamp(v, lo, hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    function num(v) {
        var n = Number(v);
        return isNaN(n) ? 0 : n;
    }

    function pt(r, deg) {
        var a = deg * Math.PI / 180;
        return [CX + r * Math.cos(a), CY + r * Math.sin(a)];
    }

    function arcD(r, a0, a1) {
        var p0 = pt(r, a0);
        var p1 = pt(r, a1);
        var large = Math.abs(a1 - a0) > 180 ? 1 : 0;
        var sweep = a1 > a0 ? 1 : 0;

        return 'M' + p0[0].toFixed(2) + ' ' + p0[1].toFixed(2) +
            ' A' + r + ' ' + r + ' 0 ' + large + ' ' + sweep + ' ' +
            p1[0].toFixed(2) + ' ' + p1[1].toFixed(2);
    }

    function el(name, attrs, parent) {
        var e = document.createElementNS(NS, name);

        for (var k in attrs) {
            if (attrs.hasOwnProperty(k)) {
                e.setAttribute(k, attrs[k]);
            }
        }

        if (parent) {
            parent.appendChild(e);
        }

        return e;
    }

    function setFill(path, frac) {
        if (!path) return;

        var f = clamp(frac, 0, 1);

        path.style.strokeDasharray = (f * 100).toFixed(2) + ' 100';
        path.style.visibility = f > 0 ? 'visible' : 'hidden';
    }

    function paint(g, color) {
        if (g) g.style.color = color;
    }

    function text(x, y, cls, size, anchor, fill, parent) {
        var t = el('text', {
            x: x,
            y: y,
            'class': cls,
            'font-size': size,
            'text-anchor': anchor,
            fill: fill
        }, parent);

        return t;
    }

    var ICON_K = 0.8;
    var ICON_STROKE = 2.4;
    var ICON_K_STATUS = 0.76;

    var ICON_DEF = {
        fuel: 'M19.77 7.23l.01-.01-3.72-3.72L15 4.56l2.11 2.11c-.94.36-1.61 1.26-1.61 2.33 0 1.38 1.12 2.5 2.5 2.5.36 0 .69-.08 1-.21v7.21c0 .55-.45 1-1 1s-1-.45-1-1V14c0-1.1-.9-2-2-2h-1V5c0-1.1-.9-2-2-2H6c-1.1 0-2 .9-2 2v16h10v-7.5h1.5v5c0 1.38 1.12 2.5 2.5 2.5s2.5-1.12 2.5-2.5V9c0-.69-.28-1.32-.73-1.77zM12 10H6V5h6v5zm6 2c-.55 0-1-.45-1-1s.45-1 1-1 1 .45 1 1-.45 1-1 1z',
        heal: 'M18.92 6.01C18.72 5.42 18.16 5 17.5 5h-11c-.66 0-1.21.42-1.42 1.01L3 12v8c0 .55.45 1 1 1h1c.55 0 1-.45 1-1v-1h12v1c0 .55.45 1 1 1h1c.55 0 1-.45 1-1v-8l-2.08-5.99zM6.5 16c-.83 0-1.5-.67-1.5-1.5S5.67 13 6.5 13s1.5.67 1.5 1.5S7.33 16 6.5 16zm11 0c-.83 0-1.5-.67-1.5-1.5s.67-1.5 1.5-1.5 1.5.67 1.5 1.5-.67 1.5-1.5 1.5zM5 11l1.5-4.5h11L19 11H5z',
        key: [
            'M3.2 12a3.8 3.8 0 1 0 7.6 0a3.8 3.8 0 1 0 -7.6 0',
            'M11 12H21.5',
            'M17.2 12v3.2',
            'M21.5 12v2.6'
        ],
        engine: [
            'M6 9.5h12a1.2 1.2 0 0 1 1.2 1.2v6.6a1.2 1.2 0 0 1 -1.2 1.2H6a1.2 1.2 0 0 1 -1.2 -1.2v-6.6A1.2 1.2 0 0 1 6 9.5z',
            'M8 9.5V6.5h8v3',
            'M8.8 17.5v2h6.4v-2',
            'M10.5 9.5v8M13.5 9.5v8',
            'M3 12.5h3.2',
            'M19.2 12.5H21'
        ],
        lights: [
            'M3.5 9.5q0-1.5 1.5-1.5h4.5q4 0 4 4t-4 4H5q-1.5 0-1.5-1.5z',
            'M16.2 9.6H21',
            'M16.2 12H21.6',
            'M16.2 14.4H21'
        ],
        seat: [
            'M12 4.2a2.2 2.2 0 1 0 0.01 0z',
            'M8.4 9.4q0-1.4 1.4-1.4h3.6q1.4 0 1.4 1.4v5.6h4.6v5H8.4z',
            'M14.2 8.2L9.2 16.6'
        ]
    };

    function icon(kind, x, y, parent) {
        var def = ICON_DEF[kind];
        var k = (typeof def === 'string') ? ICON_K : ICON_K_STATUS;

        var g = el('g', {
            transform: 'translate(' + x + ' ' + y + ') scale(' + k + ') translate(-12 -12)'
        }, parent);

        if (typeof def === 'string') {
            el('path', { d: def, fill: 'currentColor' }, g);
        } else {
            for (var i = 0; i < def.length; i++) {
                el('path', {
                    d: def[i],
                    fill: 'none',
                    stroke: 'currentColor',
                    'stroke-width': ICON_STROKE,
                    'stroke-linecap': 'round',
                    'stroke-linejoin': 'round'
                }, g);
            }
        }

        g.style.color = C.ico;
        return g;
    }


    function build() {
        if (built) return;

        svg = document.getElementById('g2');
        if (!svg) return;

        built = true;

        function ring(r, color, key) {
            el('path', {
                d: arcD(r, A0, A0 + SWEEP),
                fill: 'none',
                stroke: C.ringTrack,
                'stroke-width': 4.2,
                'stroke-linecap': 'round',
                opacity: 0.9
            }, svg);

            els[key] = el('path', {
                d: arcD(r, A0, A0 + SWEEP),
                fill: 'none',
                stroke: color,
                'stroke-width': 4.2,
                'stroke-linecap': 'round',
                pathLength: '100'
            }, svg);
        }

        ring(R_FUEL, C.fuel, 'fuel');
        ring(R_HEAL, C.heal, 'heal');

        el('path', {
            d: arcD(R_SPEED, A0, A0 + SWEEP),
            fill: 'none',
            stroke: C.speedTrack,
            'stroke-width': 5,
            opacity: 0.92
        }, svg);

        els.spdRed = el('path', {
            d: arcD(R_SPEED, A0, A0 + SWEEP),
            fill: 'none',
            stroke: C.red,
            'stroke-width': 7.5,
            pathLength: '100'
        }, svg);

        el('path', {
            d: arcD(R_SPEED, REDLINE_FROM, A0 + SWEEP),
            fill: 'none',
            stroke: C.red,
            'stroke-width': 5
        }, svg);

        var ticks = el('g', {}, svg);
        var i;
        var deg;
        var major;
        var p1;
        var p2;

        for (i = 0; i <= 45; i++) {
            deg = A0 + i * 6;
            major = (i % 5) === 0;

            p1 = pt(major ? 83.6 : 85.6, deg);
            p2 = pt(major ? 91 : 89.2, deg);

            el('line', {
                x1: p1[0].toFixed(2),
                y1: p1[1].toFixed(2),
                x2: p2[0].toFixed(2),
                y2: p2[1].toFixed(2),
                stroke: major ? '#ffffff' : 'rgba(255,255,255,0.5)',
                'stroke-width': major ? 1.1 : 0.5,
                'stroke-linecap': 'round'
            }, ticks);
        }

        var d0 = pt(R_SPEED, A0);
        els.dot = el('circle', {
            cx: d0[0].toFixed(2),
            cy: d0[1].toFixed(2),
            r: 2.4,
            fill: '#ffffff'
        }, svg);

        els.spd = text(CX, 91, 'g2-num', 40, 'middle', C.txt, svg);
        els.spd.textContent = '0';

        var unit = text(CX, 107.6, 'g2-num', 9.6, 'middle', C.unit, svg);
        unit.textContent = 'KMH';
        unit.setAttribute('letter-spacing', '1.1');

        el('rect', {
            x: 104, y: 114, width: 35, height: 16, rx: 3.5,
            fill: C.gearBox
        }, svg);

        els.gear = text(CX + 0.5, 125.4, 'g2-num', 12.4, 'middle', C.gearTxt, svg);
        els.gear.textContent = 'P';

        els.fuelIco = icon('fuel', 88, 146, svg);
        els.fuelTxt = text(96.5, 150.2, 'g2-num', 11, 'start', C.fuel, svg);

        els.healIco = icon('heal', 133, 146, svg);
        els.healTxt = text(142.5, 150.2, 'g2-num', 11, 'start', C.heal, svg);

        els.icKey = icon('key', 80, 178, svg);
        els.icEngine = icon('engine', 101, 187, svg);
        els.icLight = icon('lights', 141, 187, svg);
        els.icSeat = icon('seat', 162, 178, svg);


    }


    function render(s) {
        if (!built) build();
        if (!built || !s) return;

        var kmh = (s.kmh !== undefined && s.kmh !== null)
            ? num(s.kmh)
            : num(s.speed) * 1.609344;
        kmh = Math.round(clamp(kmh, 0, 999));

        var f = clamp(kmh / MAX_KMH, 0, 1);

        var fuel = clamp(Math.round(num(s.fuel)), 0, 100);
        var hp = clamp(Math.round(num(s.health)), 0, 100);

        var engine = !!s.engine;
        var buckled = !!s.buckled;
        var lights = !!s.lights;
        var locked = !!s.locked;

        setFill(els.spdRed, f);

        var dp = pt(R_SPEED, A0 + SWEEP * f);
        els.dot.setAttribute('cx', dp[0].toFixed(2));
        els.dot.setAttribute('cy', dp[1].toFixed(2));

        els.spd.textContent = String(kmh);

        var gear;
        if (!engine) {
            gear = 'P';
        } else if (kmh < 1) {
            gear = 'N';
        } else {
            gear = 'D' + Math.min(6, Math.floor(kmh / 45) + 1);
        }
        els.gear.textContent = gear;

        setFill(els.fuel, fuel / 100);
        setFill(els.heal, hp / 100);

        els.fuelTxt.textContent = String(fuel);
        els.healTxt.textContent = String(hp);

        paint(els.icKey, locked ? C.icoWarn : C.ico);
        paint(els.icEngine, engine ? C.ico : C.icoWarn);
        paint(els.icLight, lights ? C.icoOn : C.ico);
        paint(els.icSeat, buckled ? C.ico : C.icoWarn);

    }


    function setMode(mode) {
        var hud = document.getElementById('hud');
        if (!hud) return;

        if (Number(mode) === 2) {
            hud.classList.add('mode2');
        } else {
            hud.classList.remove('mode2');
        }
    }

    window.Speedo2 = {
        build: build,
        render: render,
        setMode: setMode
    };

    build();

})();
