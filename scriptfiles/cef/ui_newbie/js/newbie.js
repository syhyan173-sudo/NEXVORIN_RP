(function () {
    'use strict';

    var TOTAL = 86400;

    var root = document.getElementById('nb');
    var tvalEl = document.getElementById('tval');
    var barEl = document.getElementById('bar');
    var ntitle = document.getElementById('ntitle');
    var ntext = document.getElementById('ntext');

    var RULE = {
        title: 'Aturan Warga Baru',
        body: 'Kamu tidak dapat menggunakan benda tajam ataupun senjata, dan tidak dapat melakukan pukulan selama masih warga baru. Pastikan kamu sudah membaca panduan warga baru di Discord.'
    };

    var state = { left: TOTAL };

    function fmt(sec) {
        sec = Math.max(0, Math.floor(sec));
        var d = Math.floor(sec / 86400);
        var h = Math.floor((sec % 86400) / 3600);
        var m = Math.floor((sec % 3600) / 60);
        var s = sec % 60;
        return d + ' Hari ' + h + ' Jam ' + m + ' Menit ' + s + ' Detik';
    }

    function render() {
        var frac = Math.min(1, Math.max(0, state.left / TOTAL));
        tvalEl.textContent = fmt(state.left);
        barEl.style.width = (frac * 100).toFixed(2) + '%';
    }

    function setSpeedo(on) {
        root.classList.toggle('speedo-on', !!on);
    }

    function setShown(on) {
        root.classList.toggle('is-on', !!on);
        root.setAttribute('aria-hidden', on ? 'false' : 'true');
    }

    ntitle.textContent = RULE.title;
    ntext.textContent = RULE.body;

    var handlers = {
        'newbie:show': function () {
            setShown(true);
        },
        'newbie:hide': function () {
            setShown(false);
        },
        'newbie:speedo': function (on) {
            setSpeedo(Number(on) === 1 || on === true);
        },
        'newbie:state': function (left) {
            state.left = Math.max(0, Number(left) || 0);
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
        if (bind()) { emit('newbie:ready'); return; }
        if (tries > 0) { setTimeout(function () { announce(tries - 1); }, 250); }
    })(80);

    if (/[?&]preview\b/.test(window.location.search || '') && !window.cef) {
        var left = 5 * 86400 + 22 * 3600 + 24 * 60 + 30;
        handlers['newbie:show']();
        handlers['newbie:state'](left);
        handlers['newbie:speedo'](/[?&]speedo\b/.test(window.location.search || '') ? 1 : 0);

        setInterval(function () {
            left = left > 0 ? left - 1 : 0;
            handlers['newbie:state'](left);
        }, 1000);
    }

    window.NewbieUI = { handlers: handlers, fmt: fmt };
})();
