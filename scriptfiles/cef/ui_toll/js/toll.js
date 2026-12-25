(function () {
    'use strict';

    var NOTICES = {
        1: 'Saldo E-Toll tidak cukup. Isi saldo atau bayar tunai.',
        2: 'Uang tunai tidak cukup untuk membayar tol.',
        3: 'Gerbang ini sudah dibuka. Silakan jalan terus.',
        4: 'Transaksi gagal, coba lagi sebentar.'
    };

    var el = {
        booth: document.getElementById('booth'),
        gateNo: document.getElementById('gateNo'),
        lead: document.getElementById('lead'),
        cardEtoll: document.getElementById('cardEtoll'),
        cardCash: document.getElementById('cardCash'),
        etollSaldo: document.getElementById('etollSaldo'),
        etollFee: document.getElementById('etollFee'),
        cashMoney: document.getElementById('cashMoney'),
        cashFee: document.getElementById('cashFee'),
        payEtoll: document.getElementById('payEtoll'),
        payCash: document.getElementById('payCash'),
        notice: document.getElementById('notice'),
        closeBtn: document.getElementById('closeBtn'),
        cancelBtn: document.getElementById('cancelBtn')
    };

    var state = { etollFee: 80, cashFee: 500, saldo: 0, money: 0, official: false, busy: false, open: false };

    function money(n) {
        return '$' + Number(n || 0).toLocaleString('id-ID');
    }

    function emit(name) {
        var args = Array.prototype.slice.call(arguments, 1);
        if (window.cef && typeof window.cef.emit === 'function') {
            window.cef.emit.apply(window.cef, [name].concat(args));
        }
    }

    function setNotice(text, cls) {
        el.notice.textContent = text || '';
        el.notice.className = 'notice' + (cls ? ' ' + cls : '');
        if (text) {
            el.notice.classList.remove('shake');
            void el.notice.offsetWidth;
            el.notice.classList.add('shake');
        }
    }

    function animateNumber(node, to) {
        var from = Number(node.dataset.v || 0);
        node.dataset.v = to;
        if (from === to) {
            node.textContent = money(to);
            return;
        }
        var start = null, dur = 650;
        cancelAnimationFrame(Number(node.dataset.raf || 0));
        function step(ts) {
            if (start === null) start = ts;
            var t = Math.min(1, (ts - start) / dur);
            var eased = 1 - Math.pow(1 - t, 3);
            node.textContent = money(Math.round(from + (to - from) * eased));
            if (t < 1) node.dataset.raf = requestAnimationFrame(step);
        }
        node.dataset.raf = requestAnimationFrame(step);
    }

    function tilt(card) {
        card.addEventListener('mousemove', function (e) {
            var r = card.getBoundingClientRect();
            var x = (e.clientX - r.left) / r.width - 0.5;
            var y = (e.clientY - r.top) / r.height - 0.5;
            card.style.setProperty('--ry', (x * 9).toFixed(2) + 'deg');
            card.style.setProperty('--rx', (-y * 7).toFixed(2) + 'deg');
        });
        card.addEventListener('mouseleave', function () {
            card.style.setProperty('--rx', '0deg');
            card.style.setProperty('--ry', '0deg');
        });
    }

    function ripple(btn, e) {
        var r = btn.getBoundingClientRect();
        var dot = document.createElement('span');
        dot.className = 'ripple';
        dot.style.left = (e.clientX - r.left) + 'px';
        dot.style.top = (e.clientY - r.top) + 'px';
        btn.appendChild(dot);
        setTimeout(function () { dot.remove(); }, 650);
    }

    function renderFee(node, fee) {
        if (fee <= 0) {
            node.textContent = 'GRATIS';
            node.className = 'fee free';
        } else {
            node.textContent = money(fee);
            node.className = 'fee';
        }
    }

    function render() {
        animateNumber(el.etollSaldo, state.saldo);
        animateNumber(el.cashMoney, state.money);
        renderFee(el.etollFee, state.etollFee);
        renderFee(el.cashFee, state.cashFee);

        var etollShort = state.etollFee > 0 && state.saldo < state.etollFee;
        var cashShort = state.cashFee > 0 && state.money < state.cashFee;

        el.cardEtoll.classList.toggle('is-short', etollShort);
        el.cardCash.classList.toggle('is-short', cashShort);

        el.payEtoll.disabled = state.busy || etollShort;
        el.payCash.disabled = state.busy || cashShort;

        var label = state.official ? 'BUKA GERBANG' : null;
        el.payEtoll.textContent = label || 'BAYAR E-TOLL';
        el.payCash.textContent = label || 'BAYAR TUNAI';

        el.lead.textContent = state.official
            ? 'Petugas penegak hukum dan pemerintahan tidak dikenakan biaya tol.'
            : 'Pilih metode pembayaran untuk membuka palang.';
    }

    function show(gate, etollFee, cashFee, saldo, uang, official) {
        state.etollFee = etollFee;
        state.cashFee = cashFee;
        state.saldo = saldo;
        state.money = uang;
        state.official = !!official;
        state.busy = false;
        state.open = true;

        el.gateNo.textContent = '#' + String(gate).padStart(2, '0');
        el.booth.classList.remove('leaving', 'opening', 'paid');
        setNotice('');
        render();
    }

    function hide() {
        if (!state.open) return;
        state.open = false;
        el.booth.classList.add('leaving');
    }

    function hidePaid() {
        if (!state.open) return;
        state.open = false;
        el.booth.classList.add('opening');
        el.booth.classList.add('paid');
        setTimeout(function () { el.booth.classList.add('leaving'); }, 820);
    }

    function pay(method) {
        if (state.busy || !state.open) return;
        state.busy = true;
        render();
        setNotice('Memproses pembayaran...', 'info');
        emit(method === 'etoll' ? 'toll:etoll' : 'toll:cash');
    }

    function close() {
        if (!state.open) return;
        emit('toll:close');
        hide();
    }

    el.payEtoll.addEventListener('click', function (e) { ripple(el.payEtoll, e); pay('etoll'); });
    el.payCash.addEventListener('click', function (e) { ripple(el.payCash, e); pay('cash'); });

    tilt(el.cardEtoll);
    tilt(el.cardCash);
    el.closeBtn.addEventListener('click', close);
    el.cancelBtn.addEventListener('click', close);

    document.addEventListener('keydown', function (e) {
        if (e.key === 'Escape') close();
    });

    window.__tollShow = show;
    window.__tollHide = hide;
    window.__tollNotice = function (code) {
        state.busy = false;
        render();
        setNotice(NOTICES[code] || NOTICES[4], '');
    };

    function bind() {
        if (!window.cef || typeof window.cef.on !== 'function') return;

        window.cef.on('toll:show', function (gate, etollFee, cashFee, saldo, uang, official) {
            show(gate, etollFee, cashFee, saldo, uang, official);
        });
        window.cef.on('toll:notice', function (code) {
            window.__tollNotice(code);
        });
        window.cef.on('toll:hide', function () {
            hide();
        });
        window.cef.on('toll:paid', function () {
            hidePaid();
        });

        emit('toll:ready');
    }

    bind();
})();
