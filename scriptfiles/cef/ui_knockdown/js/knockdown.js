(function () {
    'use strict';

    var root = document.getElementById('kd');
    var clipRect = document.getElementById('clipRect');
    var headEl = document.getElementById('head');
    var timeEl = document.getElementById('time');

    var MON_W = 380;

    var state = { left: 0, total: 0 };
    var URGENT_SEC = 30;

    function pad(n) { return (n < 10 ? '0' : '') + n; }

    function fmt(sec) {
        sec = Math.max(0, Math.floor(sec));
        return pad(Math.floor(sec / 60)) + ':' + pad(sec % 60);
    }

    function render() {
        var p = state.total > 0 ? Math.min(1, Math.max(0, state.left / state.total)) : 0;
        var x = p * MON_W;

        clipRect.style.width = x.toFixed(1) + 'px';
        headEl.style.transform = 'translateX(' + (x - MON_W).toFixed(1) + 'px)';
        headEl.style.opacity = state.left > 0 ? '1' : '0';

        timeEl.textContent = fmt(state.left);
        root.classList.toggle('is-urgent', state.left > 0 && state.left <= URGENT_SEC);
    }

    var handlers = {
        'knock:show': function () {
            root.classList.add('is-on');
        },
        'knock:hide': function () {
            root.classList.remove('is-on');
        },
        'knock:state': function (left, total) {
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
        if (bind()) { emit('knock:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        var total = 3600, left = 2400;
        handlers['knock:show']();
        handlers['knock:state'](left, total);

        if (!/[?&]preview=static\b/.test(window.location.search || '')) {
            setInterval(function () {
                left = left > 0 ? left - 1 : total;
                handlers['knock:state'](left, total);
            }, 1000);
        }
    }

    window.KnockdownUI = { handlers: handlers };
})();
