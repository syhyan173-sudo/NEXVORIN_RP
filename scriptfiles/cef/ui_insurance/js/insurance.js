(function () {
    'use strict';

    var SEGMENTS = 30;
    var URGENT_SEC = 30;

    var root = document.getElementById('ins');
    var timeEl = document.getElementById('time');
    var segsEl = document.getElementById('segs');

    var segs = [];
    var litCount = -1;
    var state = { left: 0, total: 0 };

    for (var i = 0; i < SEGMENTS; i++) {
        var s = document.createElement('i');
        s.className = 'seg';
        segsEl.appendChild(s);
        segs.push(s);
    }

    function pad(n) { return (n < 10 ? '0' : '') + n; }

    function fmt(sec) {
        sec = Math.max(0, Math.floor(sec));
        return pad(Math.floor(sec / 60)) + ':' + pad(sec % 60);
    }

    function render() {
        var p = state.total > 0 ? Math.min(1, Math.max(0, state.left / state.total)) : 0;
        var lit = Math.ceil(p * SEGMENTS);

        timeEl.textContent = fmt(state.left);
        root.classList.toggle('is-urgent', state.left > 0 && state.left <= URGENT_SEC);

        if (lit !== litCount) {
            litCount = lit;
            for (var k = 0; k < SEGMENTS; k++) {
                segs[k].className = (k < lit) ? 'seg on' : 'seg';
            }
        }
    }

    var handlers = {
        'insu:show': function () {
            root.classList.add('is-on');
        },
        'insu:hide': function () {
            root.classList.remove('is-on');
        },
        'insu:state': function (left, total) {
            state.left = Number(left) || 0;
            state.total = Number(total) || 0;
            render();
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
        if (bind()) { emit('insu:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        var total = 150, left = 150;
        handlers['insu:show']();
        handlers['insu:state'](left, total);

        setInterval(function () {
            left = left > 0 ? left - 1 : total;
            handlers['insu:state'](left, total);
        }, 1000);
    }

    window.InsuranceUI = { handlers: handlers };
})();
