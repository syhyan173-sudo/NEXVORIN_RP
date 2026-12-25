

(function () {
    'use strict';

    var NS = 'http://www.w3.org/2000/svg';

    var MAX_MPH = 200;
    var HOT_MPH = 120;

    var A0 = 135;
    var SWEEP = 270;

    var CX = 50;
    var CY = 47;

    var R_BAR = 35.4;
    var R_SIDE = 43;
    var R_NUM = 23.6;

    var hud = document.getElementById('hud');
    var needle = document.getElementById('needle');
    var sbar = document.getElementById('sbar');

    var healFill = document.getElementById('healFill');
    var fuelFill = document.getElementById('fuelFill');

    var spdEl = document.getElementById('spd');
    var fuelTxt = document.getElementById('fuelTxt');

    var icHeal = document.getElementById('icHeal');
    var icEngine = document.getElementById('icEngine');
    var icLight = document.getElementById('icLight');
    var icKey = document.getElementById('icKey');
    var icFuel = document.getElementById('icFuel');

    var sbarFlow = null;
    var sbarFlowMask = null;


    var Bridge = {
        available: function () {
            return !!(
                window.cef &&
                typeof window.cef.emit === 'function'
            );
        },

        emit: function (name) {
            try {
                if (Bridge.available()) {
                    window.cef.emit(name);
                }
            } catch (e) {}
        },

        on: function (name, fn) {
            try {
                if (
                    window.cef &&
                    typeof window.cef.on === 'function'
                ) {
                    window.cef.on(name, fn);
                }
            } catch (e) {}
        }
    };


    function clamp(v, lo, hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    function num(v) {
        var n = Number(v);
        return isNaN(n) ? 0 : n;
    }

    function polar(r, deg) {
        var a = deg * Math.PI / 180;

        return [
            CX + r * Math.cos(a),
            CY + r * Math.sin(a)
        ];
    }

    function arc(r, a0, a1) {
        var p0 = polar(r, a0);
        var p1 = polar(r, a1);

        var large = Math.abs(a1 - a0) > 180 ? 1 : 0;
        var sweep = a1 > a0 ? 1 : 0;

        return 'M' + p0[0].toFixed(2) + ' ' + p0[1].toFixed(2) +
            ' A' + r + ' ' + r + ' 0 ' + large + ' ' + sweep + ' ' +
            p1[0].toFixed(2) + ' ' + p1[1].toFixed(2);
    }

    function svgEl(name, attrs, parent) {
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
        if (!path) {
            return;
        }

        path.style.strokeDasharray =
            (clamp(frac, 0, 1) * 100).toFixed(2) + ' 100';
    }

    function toggle(el, cls, on) {
        if (!el) {
            return;
        }

        if (on) {
            el.classList.add(cls);
        } else {
            el.classList.remove(cls);
        }
    }


    function createSpeedFlow(pathData) {
        if (!sbar) {
            return;
        }

        var svg = sbar.ownerSVGElement;

        if (!svg) {
            return;
        }


        var defs = svg.querySelector('defs');

        if (!defs) {
            defs = svgEl('defs', {}, svg);
        }

        var mask = svgEl('mask', {
            id: 'sbarFlowMask',
            maskUnits: 'userSpaceOnUse',
            maskContentUnits: 'userSpaceOnUse',
            x: '0',
            y: '0',
            width: '100',
            height: '100'
        }, defs);

        sbarFlowMask = svgEl('path', {
            d: pathData,
            fill: 'none',
            stroke: '#ffffff',
            'stroke-width': '8',
            'stroke-linecap': 'round',
            'stroke-linejoin': 'round',
            pathLength: '100'
        }, mask);


        sbarFlow = svgEl('path', {
            d: pathData,
            'class': 'sbar-flow',
            fill: 'none',
            'stroke-linecap': 'butt',
            'stroke-linejoin': 'round',
            'stroke-width': '1.15',
            'mask': 'url(#sbarFlowMask)',
            'pointer-events': 'none'
        }, sbar.parentNode);

        setFill(sbarFlowMask, 0);
    }


    function buildDial() {
        var ticks = document.getElementById('ticks');
        var nums = document.getElementById('nums');

        var mph;
        var deg;
        var major;
        var hot;
        var p1;
        var p2;
        var pn;
        var t;

        for (mph = 0; mph <= MAX_MPH; mph += 10) {
            deg = A0 + (mph / MAX_MPH) * SWEEP;

            major = (mph % 20) === 0;
            hot = mph >= HOT_MPH;

            p1 = polar(33.6, deg);
            p2 = polar(major ? 29.4 : 31.4, deg);

            svgEl('line', {
                x1: p1[0].toFixed(2),
                y1: p1[1].toFixed(2),
                x2: p2[0].toFixed(2),
                y2: p2[1].toFixed(2),
                'class': 'tick' +
                    (major ? ' major' : '') +
                    (hot ? ' red' : '')
            }, ticks);

            if (major) {
                pn = polar(R_NUM, deg);

                t = svgEl('text', {
                    x: pn[0].toFixed(2),
                    y: pn[1].toFixed(2),
                    'class': 'num' + (hot ? ' red' : '')
                }, nums);

                t.textContent = String(mph);
            }
        }

        var speedPath = arc(
            R_BAR,
            A0,
            A0 + SWEEP
        );

        document.getElementById('sbarTrack').setAttribute(
            'd',
            speedPath
        );

        sbar.setAttribute('d', speedPath);

        createSpeedFlow(speedPath);

        var healPath = arc(R_SIDE, 135, 225);

        document.getElementById('healTrack').setAttribute(
            'd',
            healPath
        );

        healFill.setAttribute('d', healPath);

        var fuelPath = arc(R_SIDE, 45, -45);

        document.getElementById('fuelTrack').setAttribute(
            'd',
            fuelPath
        );

        fuelFill.setAttribute('d', fuelPath);
    }


    function render(s) {
        if (!s) {
            return;
        }

        var mph = clamp(
            Math.round(num(s.speed)),
            0,
            999
        );

        var fuel = clamp(
            Math.round(num(s.fuel)),
            0,
            100
        );

        var hp = clamp(
            Math.round(num(s.health)),
            0,
            100
        );

        var f = clamp(
            mph / MAX_MPH,
            0,
            1
        );

        var engine = !!s.engine;
        var lights = !!s.lights;
        var locked = !!s.locked;
        var totaled = !!s.totaled;

        needle.style.transform =
            'rotate(' + (f * SWEEP - SWEEP / 2) + 'deg)';

        setFill(sbar, f);

        setFill(sbarFlowMask, f);

        toggle(sbar, 'hot', mph >= HOT_MPH);
        toggle(sbarFlow, 'hot', mph >= HOT_MPH);

        spdEl.textContent = String(mph);

        if (fuelTxt) {
            fuelTxt.textContent = fuel + '/100';
        }

        setFill(healFill, hp / 100);
        setFill(fuelFill, fuel / 100);

        toggle(icHeal, 'totaled', totaled);

        toggle(icEngine, 'on', engine);
        toggle(icEngine, 'off', !engine);

        toggle(icLight, 'on', lights);
        toggle(icLight, 'off', !lights);

        toggle(icKey, 'locked', locked);
        toggle(icKey, 'unlocked', !locked);

        toggle(icFuel, 'low', fuel <= 15);

        if (window.Speedo2) {
            Speedo2.render(s);
        }

        if (window.Speedo3) {
            Speedo3.render(s);
        }

        if (window.Speedo4) {
            Speedo4.render(s);
        }
    }


    function replayShow() {
        if (!hud) {
            return;
        }

        hud.classList.remove('is-on');

        void hud.offsetWidth;

        hud.classList.add('is-on');
    }


    Bridge.on(
        'speedo:update',
        function (
            mph,
            fuel,
            health,
            engine,
            lights,
            locked,
            totaled,
            kmh,
            battery,
            buckled
        ) {
            render({
                speed: mph,
                kmh: kmh,
                battery: battery,
                buckled: buckled,
                fuel: fuel,
                health: health,
                engine: engine,
                lights: lights,
                locked: locked,
                totaled: totaled
            });
        }
    );

    Bridge.on('speedo:mode', function (mode) {
        if (window.Speedo2) {
            Speedo2.setMode(mode);
        }

        if (hud) {
            hud.classList.toggle('mode3', Number(mode) === 3);
            hud.classList.toggle('mode4', Number(mode) === 4);
        }
    });

    function unpackText(args, from) {
        var s = '', ended = false, c, b, v, code;
        for (c = 0; c < 8; c++) {
            v = (Number(args[from + c]) || 0) | 0;
            for (b = 0; b < 4; b++) {
                code = (v >> (b * 8)) & 0xFF;
                if (code === 0) ended = true;
                if (!ended) s += String.fromCharCode(code);
            }
        }
        return s;
    }

    Bridge.on('speedo:info', function () {
        if (window.Speedo4) {
            Speedo4.info(unpackText(arguments, 0), unpackText(arguments, 8));
        }
    });

    Bridge.on('speedo:show', function () {
        replayShow();
    });

    Bridge.on('settinghud:rot', function (id, deg) {
        if (!hud) return;
        if ((Number(id) | 0) !== 4) return;
        hud.style.setProperty('--setting-rot', (Number(deg) || 0) + 'deg');
    });

    Bridge.on('settinghud:layout', function (id, x, y, scale) {
        if (!hud) return;
        if ((Number(id) | 0) !== 4) return;
        hud.style.setProperty('--setting-x', ((Number(x) || 0) / 1000 * window.innerWidth) + 'px');
        hud.style.setProperty('--setting-y', ((Number(y) || 0) / 1000 * window.innerHeight) + 'px');
        hud.style.setProperty('--setting-scale', String(Math.max(0.1, (Number(scale) || 100) / 100)));
    });

    function speedoAngle() {
        var v = getComputedStyle(document.documentElement).getPropertyValue('--tilt').trim();
        var n = parseFloat(v) || 0;
        return /rad$/.test(v) ? n : n * Math.PI / 180;
    }
    function updateSpeedoComp() {
        if (!hud) return;
        var w = hud.offsetWidth || 0, h = hud.offsetHeight || 0;
        var theta = speedoAngle();
        var c = Math.cos(theta), s = Math.sin(theta);
        var ax = 0.5 * w, ay = 0.5 * h;
        var x = (1 - c) * ax + s * ay;
        var y = -s * ax + (1 - c) * ay;
        var key = x.toFixed(2) + ',' + y.toFixed(2);
        if (hud._compKey === key) return;
        hud._compKey = key;
        hud.style.setProperty('--comp-x', x.toFixed(2) + 'px');
        hud.style.setProperty('--comp-y', y.toFixed(2) + 'px');
    }
    updateSpeedoComp();
    setInterval(updateSpeedoComp, 400);
    window.addEventListener('resize', updateSpeedoComp);


    function announceReady(tries) {
        if (Bridge.available()) {
            Bridge.emit('speedo:ready');
            return;
        }

        if (tries > 0) {
            setTimeout(function () {
                announceReady(tries - 1);
            }, 250);
        }
    }


    buildDial();
    announceReady(80);


    function qs(name) {
        var m = new RegExp(
            '[?&]' + name + '(?:=([^&]*))?'
        ).exec(window.location.search);

        if (!m) {
            return null;
        }

        return m[1] === undefined
            ? ''
            : decodeURIComponent(m[1]);
    }

    if (
        !Bridge.available() &&
        qs('preview') !== null
    ) {
        document.body.classList.add('preview-bg');

        if (window.Speedo2) {
            Speedo2.setMode(qs('mode'));
        }

        replayShow();

        if (qs('speed') !== null || qs('kmh') !== null) {
            render({
                speed: qs('speed'),
                kmh: qs('kmh') === null ? undefined : qs('kmh'),
                battery: qs('battery'),
                buckled: qs('buckled') === '1',
                fuel: qs('fuel'),
                health: qs('health'),
                engine: qs('engine') === '1',
                lights: qs('lights') === '1',
                locked: qs('locked') === '1',
                totaled: qs('totaled') === '1'
            });
        } else {
            var t = 0;

            setInterval(function () {
                t += 0.05;

                render({
                    speed: 100 + 100 * Math.sin(t),
                    kmh: (100 + 100 * Math.sin(t)) * 1.609344,
                    battery: 60 + 40 * Math.sin(t / 2),
                    buckled: Math.sin(t / 3) > 0,
                    fuel: 60 + 40 * Math.cos(t / 3),
                    health: 55 + 45 * Math.sin(t / 2),
                    engine: true,
                    lights: Math.sin(t / 4) > 0,
                    locked: Math.sin(t / 5) > 0,
                    totaled: false
                });
            }, 120);
        }
    }


    window.SpeedoUI = {
        render: render
    };

})();
