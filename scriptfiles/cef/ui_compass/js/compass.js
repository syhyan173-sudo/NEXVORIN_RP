(function () {
    'use strict';

    var N = 16;
    var STEP = 360 / N;
    var PX = 34;
    var COPIES = 3;
    var BASE = N * PX;
    var PX_PER_DEG = PX / STEP;
    var NAMES = ['N', 'NNE', 'NE', 'ENE', 'E', 'ESE', 'SE', 'SSE',
                 'S', 'SSW', 'SW', 'WSW', 'W', 'WNW', 'NW', 'NNW'];

    var root = document.getElementById('compass');
    var zoneEl = document.getElementById('zone');
    var cityEl = document.getElementById('city');
    var band = document.getElementById('band');
    var track = document.getElementById('track');
    var bdLetter = document.getElementById('bdLetter');

    var lit = [];
    var litK = -1;

    function mod360(v) { return ((v % 360) + 360) % 360; }

    function buildTrack() {
        var html = '', i, k, x, cls, labels;

        for (i = 0; i < N * COPIES; i++) {
            k = i % N;
            x = i * PX;
            cls = (k % 4 === 0) ? 'major' : (k % 2 === 0 ? 'mid' : 'minor');
            html += '<i class="tk" style="left:' + x + 'px"></i>';
            html += '<i class="tk minor" style="left:' + (x + PX / 2) + 'px"></i>';
            html += '<b class="lt ' + cls + '" style="left:' + x + 'px">' + NAMES[k] + '</b>';
        }

        track.innerHTML = html;
        track.style.width = (N * COPIES * PX) + 'px';

        labels = track.getElementsByClassName('lt');
        lit = [];
        for (i = 0; i < labels.length; i++) {
            k = i % N;
            (lit[k] = lit[k] || []).push(labels[i]);
        }
    }

    var st = { cur: 0, target: 0, init: false, raf: 0 };

    var settingLayout = { x: 0, y: 0, scale: 1, rot: 0 };

    function applySettingLayout() {
        var raw = document.documentElement.style.getPropertyValue('--cs');
        var baseScale = parseFloat(raw);
        if (!baseScale || baseScale < 0.1) { baseScale = 1; }
        var baseK = baseScale * 1.05;
        var finalScale = baseK * settingLayout.scale;
        var h = root.offsetHeight || 0;
        var ty = settingLayout.y + (baseK - 1) * h / 2;
        root.style.transformOrigin = '50% 50%';
        root.style.webkitTransformOrigin = '50% 50%';
        root.style.left = (window.innerWidth / 2 + settingLayout.x) + 'px';
        root.style.transform = 'translate3d(-50%, ' + ty + 'px, 0) scale(' + finalScale + ') rotate(' + settingLayout.rot + 'deg)';
        root.style.webkitTransform = root.style.transform;
    }

    function paint(a) {
        var d = mod360(a);
        var cx = band.clientWidth / 2;
        var X = BASE + d * PX_PER_DEG;
        var k = Math.round(d / STEP) % N;
        var j, list;

        track.style.transform = 'translate3d(' + (cx - X).toFixed(2) + 'px,0,0)';

        var card = ['N', 'E', 'S', 'W'][Math.round(d / 90) % 4];
        if (bdLetter && bdLetter.textContent !== card) { bdLetter.textContent = card; }

        if (k !== litK) {
            if (litK >= 0 && lit[litK]) {
                list = lit[litK];
                for (j = 0; j < list.length; j++) { list[j].classList.remove('is-cur'); }
            }
            if (lit[k]) {
                list = lit[k];
                for (j = 0; j < list.length; j++) { list[j].classList.add('is-cur'); }
            }
            litK = k;
        }
    }

    function step() {
        var diff = st.target - st.cur;

        if (Math.abs(diff) < 0.05) {
            st.cur = st.target = mod360(st.target);
            paint(st.cur);
            st.raf = 0;
            return;
        }

        st.cur += diff * 0.3;
        paint(st.cur);
        st.raf = requestAnimationFrame(step);
    }

    function setHeading(deg) {
        deg = mod360(Number(deg) || 0);

        if (!st.init) {
            st.init = true;
            st.cur = st.target = deg;
            paint(deg);
            return;
        }

        st.target += ((deg - mod360(st.target)) % 360 + 540) % 360 - 180;

        if (!st.raf) { st.raf = requestAnimationFrame(step); }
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

    function setText(el, args, fallback) {
        var t = unpack(args);
        if (!t) { t = fallback || '-'; }
        if (el.textContent !== t) { el.textContent = t; }
    }

    var handlers = {
        'compass:mode': function (v) {
            root.classList.toggle('t2', Number(v) === 2);
        },
        'compass:vis': function (v) {
            root.classList.toggle('is-on', Number(v) === 1);
        },
        'compass:heading': function (v) {
            setHeading(Number(v) / 10);
        },
        'compass:zone': function () { setText(zoneEl, arguments, '-'); },
        'compass:city': function () { setText(cityEl, arguments, '-'); },
        'settinghud:rot': function (id, deg) {
            if ((Number(id) | 0) !== 3) return;
            settingLayout.rot = Number(deg) || 0;
            applySettingLayout();
        },
        'settinghud:layout': function (id, x, y, scale) {
            if ((Number(id) | 0) !== 3) return;
            settingLayout.x = (Number(x) || 0) / 1000 * window.innerWidth;
            settingLayout.y = (Number(y) || 0) / 1000 * window.innerHeight;
            settingLayout.scale = Math.max(0.1, (Number(scale) || 100) / 100);
            applySettingLayout();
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

    function fit() {
        var vw = window.innerWidth;
        var narrow = vw < 760;
        var bw = narrow ? 250 : 360;
        var tw = narrow ? 120 : 168;
        var gap = narrow ? 18 : 30;
        var total = tw * 2 + bw + gap * 2;
        var s = Math.max(0.55, Math.min(0.84, ((vw - 24) / total) * 0.84));
        var rs = document.documentElement.style;

        rs.setProperty('--band-w', bw + 'px');
        rs.setProperty('--zw', tw + 'px');
        rs.setProperty('--gap', gap + 'px');
        rs.setProperty('--cs', s.toFixed(3));
        applySettingLayout();

        if (st.init) { paint(st.cur); }
    }

    buildTrack();
    fit();
    window.addEventListener('resize', fit);

    (function announce(tries) {
        if (bind()) { emit('compass:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search) && !window.cef) {
        var pack = function (s) {
            var out = [], i, j, v, c;
            for (i = 0; i < 8; i++) {
                v = 0;
                for (j = 0; j < 4; j++) {
                    c = s.charCodeAt(i * 4 + j) || 0;
                    v |= (c << (j * 8));
                }
                out.push(v);
            }
            return out;
        };

        handlers['compass:vis'](1);
        handlers['compass:zone'].apply(null, pack('Elysian Island'));
        handlers['compass:city'].apply(null, pack('Los Santos'));

        var h = 0;
        setInterval(function () { h = (h + 3) % 360; setHeading(h); }, 80);
    }

    window.CompassUI = { handlers: handlers, setHeading: setHeading };
})();
