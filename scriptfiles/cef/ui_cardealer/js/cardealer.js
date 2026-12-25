(function () {
    'use strict';

    var INTEREST_RATE = 0.20;
    var PAYMENT_COUNT = 16;

    var PAINTS = [
        { name: 'WHITE',  color: '#e5e7eb' },
        { name: 'BLACK',  color: '#15171a' },
        { name: 'ORANGE', color: '#f97316' },
        { name: 'RED',    color: '#dc2626' },
        { name: 'BLUE',   color: '#2563eb' },
        { name: 'GREEN',  color: '#16a34a' }
    ];

    var CATEGORIES = [
        { key: 0, label: 'ALL' },
        { key: 1, label: 'SPORTS' },
        { key: 2, label: 'LUXURY' },
        { key: 3, label: 'VANS' },
        { key: 4, label: 'BIKE' }
    ];
    var CATEGORY_NAME = { 1: 'SPORTS', 2: 'LUXURY', 3: 'VANS', 4: 'BIKE' };

    var $ = function (id) { return document.getElementById(id); };

    var items = [];
    var state = {
        cash: 0,
        filter: 0,
        query: '',
        selected: null,
        paint: 0,
        mode: 'cash',
        delivery: 'now'
    };


    function money(n) {
        return '$' + Math.round(n).toLocaleString('en-US');
    }

    function emit() {
        if (window.cef && typeof window.cef.emit === 'function') {
            window.cef.emit.apply(window.cef, arguments);
        } else {
            console.log('[cardealer] emit', Array.prototype.slice.call(arguments));
        }
    }

    function on(name, callback) {
        if (window.cef && typeof window.cef.on === 'function') {
            window.cef.on(name, callback);
        }
    }

    function unpackText(cells) {
        var out = '';
        for (var i = 0; i < cells.length; i++) {
            for (var b = 0; b < 4; b++) {
                var code = (cells[i] >>> (8 * b)) & 255;
                if (code) out += String.fromCharCode(code);
            }
        }
        return out.trim();
    }

    function speedScore(speed) {
        return Math.max(0, Math.min(100, Math.round(speed / 2.5)));
    }

    function setBar(barId, valId, value) {
        $(barId).style.width = value + '%';
        $(valId).textContent = value;
    }


    function filteredItems() {
        var q = state.query.toLowerCase();
        return items.filter(function (it) {
            var catOk = state.filter === 0 || it.category === state.filter;
            var qOk = !q || it.name.toLowerCase().indexOf(q) !== -1;
            return catOk && qOk;
        });
    }

    function renderTabs() {
        var tabs = $('tabs');
        tabs.innerHTML = '';
        CATEGORIES.forEach(function (c) {
            var btn = document.createElement('button');
            btn.type = 'button';
            btn.className = 'tab' + (state.filter === c.key ? ' active' : '');
            btn.textContent = c.label;
            btn.addEventListener('click', function () {
                state.filter = c.key;
                renderTabs();
                renderCarousel();
            });
            tabs.appendChild(btn);
        });
    }

    function renderCarousel() {
        var list = $('carousel');
        var visible = filteredItems();
        list.innerHTML = '';

        if (!visible.length) {
            var empty = document.createElement('div');
            empty.className = 'empty';
            empty.textContent = items.length ? 'Tidak ada kendaraan yang cocok.' : 'Memuat katalog...';
            list.appendChild(empty);
            return;
        }

        visible.forEach(function (it) {
            var card = document.createElement('div');
            card.className = 'card' + (state.selected && state.selected.index === it.index ? ' active' : '');
            card.innerHTML =
                '<div class="card-top"><span class="pr">' + money(it.price) + '</span></div>' +
                '<div class="card-cat">' + (CATEGORY_NAME[it.category] || '-') + '</div>' +
                '<div class="card-name"></div>' +
                '<div class="card-stock">● TERSEDIA</div>';
            card.querySelector('.card-name').textContent = it.name;
            card.addEventListener('click', function () { selectItem(it); });
            list.appendChild(card);
        });
    }


    function renderPaints() {
        var wrap = $('swatches');
        wrap.innerHTML = '';
        PAINTS.forEach(function (p, i) {
            var sw = document.createElement('button');
            sw.type = 'button';
            sw.className = 'swatch' + (state.paint === i ? ' active' : '');
            sw.style.background = p.color;
            sw.setAttribute('aria-label', p.name);
            sw.addEventListener('click', function () {
                if (!state.selected) return;
                state.paint = i;
                renderPaints();
                $('paintName').textContent = p.name;
                emit('cardealer:paint', i);
            });
            wrap.appendChild(sw);
        });
        $('paintName').textContent = PAINTS[state.paint].name;
    }

    function renderInfo() {
        var it = state.selected;
        var hasItem = !!it;

        $('buyBtn').disabled = !hasItem;
        $('testBtn').disabled = !hasItem;

        if (!hasItem) {
            $('catTag').textContent = '-';
            $('modelName').textContent = 'Pilih kendaraan';
            $('price').textContent = '$0';
            setBar('barSpeed', 'valSpeed', 0);
            setBar('barAccel', 'valAccel', 0);
            setBar('barBrake', 'valBrake', 0);
            setBar('barHandle', 'valHandle', 0);
            return;
        }

        $('catTag').textContent = CATEGORY_NAME[it.category] || '-';
        $('modelName').textContent = it.name;
        $('price').textContent = money(it.price);
        setBar('barSpeed', 'valSpeed', speedScore(it.speed));
        setBar('barAccel', 'valAccel', it.accel);
        setBar('barBrake', 'valBrake', it.brake);
        setBar('barHandle', 'valHandle', it.handle);
    }

    function selectItem(it) {
        state.selected = it;
        renderPaints();
        renderInfo();
        renderCarousel();
        emit('cardealer:select', it.index);
    }


    function financeNumbers(price) {
        var interest = Math.round(price * INTEREST_RATE);
        var total = price + interest;
        var perPayment = Math.round(total / PAYMENT_COUNT);
        return { interest: interest, total: total, perPayment: perPayment };
    }

    function renderModal() {
        var it = state.selected;
        if (!it) return;

        var fin = financeNumbers(it.price);
        var isFinance = state.mode === 'finance';

        $('mName').textContent = it.name;
        $('mPrice').textContent = money(it.price);

        $('optCash').classList.toggle('active', !isFinance);
        $('optFinance').classList.toggle('active', isFinance);
        $('financeSub').textContent = money(fin.perPayment) + ' every 24 hours';
        $('warn').hidden = !isFinance;

        $('payToday').textContent = money(isFinance ? fin.perPayment : it.price);
        $('payInfo').textContent = isFinance
            ? 'Then 15 payments of ' + money(fin.perPayment) + ' every 24 hours'
            : 'Total sekali bayar';
        $('toggleBreak').hidden = !isFinance;

        $('bdPrice').textContent = money(it.price);
        $('bdInterest').textContent = '+' + money(fin.interest);
        $('bdTotal').textContent = money(fin.total);
        $('bdPer').textContent = money(fin.perPayment);

        $('delNow').classList.toggle('active', state.delivery === 'now');
        $('delGarage').classList.toggle('active', state.delivery === 'garage');

        $('cashBalance').textContent = money(state.cash);

        $('confirmBtn').textContent = isFinance ? 'CONFIRM FINANCE' : 'CONFIRM PURCHASE';
    }

    function openModal() {
        if (!state.selected) return;
        state.mode = 'cash';
        state.delivery = 'now';
        $('breakdown').hidden = true;
        $('toggleBreak').textContent = 'See full breakdown';
        renderModal();
        $('modal').hidden = false;
    }

    function closeModal() {
        $('modal').hidden = true;
    }

    function confirmPurchase() {
        var it = state.selected;
        if (!it) return;
        emit(
            'cardealer:buy',
            it.index,
            state.mode === 'finance' ? 1 : 0,
            state.delivery === 'garage' ? 1 : 0,
            0,
            state.paint
        );
    }


    function showUI() {
        $('root').hidden = false;
    }

    function hideUI() {
        closeModal();
        $('root').hidden = true;
    }

    function closeAll() {
        emit('cardealer:close');
    }


    function bindUI() {
        renderTabs();
        renderPaints();

        $('search').addEventListener('input', function (e) {
            state.query = e.target.value;
            renderCarousel();
        });

        $('buyBtn').addEventListener('click', openModal);
        $('testBtn').addEventListener('click', function () {
            if (state.selected) emit('cardealer:testdrive', state.selected.index);
        });

        $('modalClose').addEventListener('click', closeModal);
        $('rootClose').addEventListener('click', closeAll);
        $('cancelBtn').addEventListener('click', closeModal);
        $('confirmBtn').addEventListener('click', confirmPurchase);

        $('optCash').addEventListener('click', function () { state.mode = 'cash'; renderModal(); });
        $('optFinance').addEventListener('click', function () { state.mode = 'finance'; renderModal(); });
        $('delNow').addEventListener('click', function () { state.delivery = 'now'; renderModal(); });
        $('delGarage').addEventListener('click', function () { state.delivery = 'garage'; renderModal(); });

        $('toggleBreak').addEventListener('click', function () {
            var box = $('breakdown');
            box.hidden = !box.hidden;
            this.textContent = box.hidden ? 'See full breakdown' : 'Hide breakdown';
        });

        document.addEventListener('keydown', function (e) {
            if (e.key !== 'Escape') return;
            if (!$('modal').hidden) closeModal();
            else closeAll();
        });
    }

    function bindPawn() {
        on('cardealer:show', showUI);
        on('cardealer:hide', hideUI);

        on('cardealer:reset', function () {
            items = [];
            state.selected = null;
            state.paint = 0;
            renderPaints();
            renderInfo();
            renderCarousel();
        });

        on('cardealer:item', function (index, category, price, speed, accel, brake, handle) {
            var cells = Array.prototype.slice.call(arguments, 7, 15);
            items.push({
                index: index,
                category: category,
                price: price,
                speed: speed,
                accel: accel,
                brake: brake,
                handle: handle,
                name: unpackText(cells)
            });
            renderCarousel();
        });

        on('cardealer:state', function (cash) {
            state.cash = cash;
            if (!$('modal').hidden) renderModal();
        });

        on('cardealer:purchased', function () {
            closeModal();
        });
    }

    function loadDemo() {
        var demo = [
            { index: 0, category: 1, price: 82128, speed: 152, accel: 30, brake: 55, handle: 77, name: 'OBEY 10F' },
            { index: 1, category: 1, price: 79467, speed: 145, accel: 42, brake: 60, handle: 70, name: 'ANNIS 300R' },
            { index: 2, category: 2, price: 81139, speed: 180, accel: 45, brake: 52, handle: 68, name: 'OBEY 9F' },
            { index: 3, category: 3, price: 17000, speed: 120, accel: 60, brake: 70, handle: 55, name: 'MULE' },
            { index: 4, category: 4, price: 1500, speed: 105, accel: 80, brake: 75, handle: 85, name: 'FAGGIO' }
        ];
        state.cash = 500000;
        items = demo;
        showUI();
        renderCarousel();
    }

    bindUI();
    bindPawn();

    if (window.cef) {
        emit('cardealer:ready');
    } else {
        loadDemo();
    }
})();
