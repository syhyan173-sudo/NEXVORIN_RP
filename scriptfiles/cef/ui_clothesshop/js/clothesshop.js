(function () {
    'use strict';

    var PAGE_SIZE = 9;

    var TYPES = [
        { id: 'skin',  label: 'Pakaian',      single: 'Skin',      icon: '<path d="M8 4l-5 3 2.5 4L8 10v10h8V10l2.5 1L21 7l-5-3c-.5 1.6-2 2.5-4 2.5S8.5 5.6 8 4z"/>' },
        { id: 'toys',  label: 'Aksesoris',    single: 'Aksesoris', icon: '<circle cx="12" cy="9" r="5"/><path d="M9 13.5L8 21l4-2 4 2-1-7.5"/>' },
        { id: 'hat',   label: 'Topi & Helm',  single: 'Topi',      icon: '<path d="M3 17c0-5 4-9 9-9s9 4 9 9z"/><path d="M2 17h20"/>' },
        { id: 'bag',   label: 'Tas & Koper',  single: 'Tas',       icon: '<rect x="4" y="8" width="16" height="12" rx="3"/><path d="M9 8V6a3 3 0 0 1 6 0v2"/>' },
        { id: 'glass', label: 'Kacamata',     single: 'Kacamata',  icon: '<circle cx="7" cy="14" r="3.5"/><circle cx="17" cy="14" r="3.5"/><path d="M10.5 14h3M3.5 14L2 9M20.5 14L22 9"/>' }
    ];

    var ui = document.getElementById('ui');
    var menu = document.getElementById('menu');
    var capEl = document.getElementById('cap');
    var nameEl = document.getElementById('name');
    var slotNo = document.getElementById('slotNo');
    var slotTotal = document.getElementById('slotTotal');
    var pageNo = document.getElementById('pageNo');
    var priceLabel = document.getElementById('priceLabel');
    var cashLabel = document.getElementById('cashLabel');
    var segEl = document.getElementById('seg');
    var prevBtn = document.getElementById('prev');
    var nextBtn = document.getElementById('next');
    var confirmBtn = document.getElementById('confirm');
    var confirmLabel = document.getElementById('confirmLabel');
    var closeBtn = document.getElementById('closeBtn');
    var toastEl = document.getElementById('toast');

    var state = { type: 0, page: 0, totalPages: 1, total: 0, selected: 0, price: 0, cash: 0 };
    var totals = [0, 0, 0, 0, 0];
    var items = [];
    var cursor = 0;
    var pendingSelect = null;

    function emit(name) {
        var args = Array.prototype.slice.call(arguments, 1);
        try {
            if (window.cef && typeof window.cef.emit === 'function') {
                window.cef.emit.apply(window.cef, [name].concat(args));
            }
        } catch (error) {}
    }

    function listen(name, callback) {
        try {
            if (window.cef && typeof window.cef.on === 'function') {
                window.cef.on(name, callback);
            }
        } catch (error) {}
    }

    function pad(n) {
        return String(n).padStart(2, '0');
    }

    function clamp(n, min, max) {
        return n < min ? min : (n > max ? max : n);
    }

    function money(value) {
        value = Number(value) || 0;
        return (value < 0 ? '-$' : '$') + Math.abs(value).toLocaleString('en-US');
    }

    function currentType() {
        return TYPES[state.type] || TYPES[0];
    }

    function toast(message) {
        toastEl.textContent = message;
        toastEl.classList.add('show');
        clearTimeout(toast.timer);
        toast.timer = setTimeout(function () { toastEl.classList.remove('show'); }, 1800);
    }

    function buildMenu() {
        menu.innerHTML = '';
        TYPES.forEach(function (type, index) {
            var button = document.createElement('button');
            button.type = 'button';
            button.className = 'cat';
            button.innerHTML =
                '<span class="key">' + (index + 1) + '</span>' +
                '<svg viewBox="0 0 24 24">' + type.icon + '</svg>' +
                '<span>' + type.label + '</span>' +
                '<span class="badge" data-type="' + index + '"></span>';
            button.addEventListener('click', function () { selectCategory(index); });
            menu.appendChild(button);
        });
    }

    function render() {
        var type = currentType();
        var buttons = menu.querySelectorAll('.cat');
        for (var i = 0; i < buttons.length; i++) {
            buttons[i].classList.toggle('active', i === state.type);
            var badge = buttons[i].querySelector('.badge');
            if (badge) badge.textContent = totals[i] ? String(totals[i]) : '';
        }

        var globalIndex = items[cursor];
        var globalNo = (globalIndex == null) ? 0 : globalIndex + 1;

        capEl.textContent = type.label;
        nameEl.textContent = (globalIndex == null) ? 'Tidak ada item' : type.single + ' #' + pad(globalIndex + 1);

        slotNo.textContent = pad(globalNo);
        slotTotal.textContent = pad(state.total);
        pageNo.textContent = 'Hal. ' + (state.page + 1) + '/' + Math.max(1, state.totalPages);

        priceLabel.textContent = money(state.price);
        cashLabel.textContent = money(state.cash);
        cashLabel.classList.toggle('bad', state.selected > 0 && state.cash < state.price);

        if (segEl.children.length !== items.length) {
            segEl.innerHTML = '';
            for (var s = 0; s < items.length; s++) {
                segEl.appendChild(document.createElement('i'));
            }
        }
        for (var k = 0; k < segEl.children.length; k++) {
            segEl.children[k].className = k < cursor ? 'on' : (k === cursor ? 'cur' : '');
        }

        var hasSelection = state.selected > 0;
        var short = hasSelection && state.cash < state.price;
        var atFirst = cursor <= 0 && state.page <= 0;
        var atLast = cursor >= items.length - 1 && state.page + 1 >= state.totalPages;

        prevBtn.disabled = !items.length || atFirst;
        nextBtn.disabled = !items.length || atLast;
        confirmBtn.disabled = !items.length || short;
        confirmLabel.textContent = short ? 'Uang Kurang' : (hasSelection ? 'Beli & Pakai' : 'Pilih');
    }

    function emitSelect() {
        if (items[cursor] == null) return;
        emit('clothes:select', cursor);
    }

    function selectCategory(index) {
        if (index === state.type) return;
        pendingSelect = 0;
        emit('clothes:tab', index);
    }

    function step(direction) {
        var count = items.length;
        if (!count) return;

        var target = cursor + direction;
        if (target >= 0 && target < count) {
            cursor = target;
            render();
            emitSelect();
            return;
        }

        if (direction > 0 && state.page + 1 < state.totalPages) {
            pendingSelect = 0;
            emit('clothes:next');
        } else if (direction < 0 && state.page > 0) {
            pendingSelect = PAGE_SIZE - 1;
            emit('clothes:prev');
        }
    }

    function confirmItem() {
        if (!items.length) return;

        if (state.selected <= 0) {
            emitSelect();
            toast('Preview: ' + nameEl.textContent);
            return;
        }

        if (state.cash < state.price) {
            toast('Uang tidak cukup');
            return;
        }

        emit('clothes:apply');
        toast('Terpasang: ' + nameEl.textContent);

        confirmBtn.classList.remove('flash');
        void confirmBtn.offsetWidth;
        confirmBtn.classList.add('flash');
    }

    function closeMenu() {
        emit('clothes:close');
    }

    function showMenu(show) {
        ui.hidden = !show;
        if (show) {
            ui.classList.remove('in');
            void ui.offsetWidth;
            ui.classList.add('in');
        }
    }

    listen('clothes:show', function () {
        showMenu(true);
        if (state.selected <= 0 && items.length) {
            cursor = 0;
            render();
            emitSelect();
        }
    });

    listen('clothes:reset', function () {
        items = [];
        cursor = 0;
    });

    listen('clothes:item', function (slot, index) {
        slot = Number(slot);
        if (slot >= 0) items[slot] = Number(index);
    });

    listen('clothes:totals', function (a, b, c, d, e) {
        totals = [Number(a) || 0, Number(b) || 0, Number(c) || 0, Number(d) || 0, Number(e) || 0];
        render();
    });

    listen('clothes:state', function (type, page, totalPages, total, selected, price, cash) {
        state = {
            type: Number(type) || 0,
            page: Number(page) || 0,
            totalPages: Number(totalPages) || 1,
            total: Number(total) || 0,
            selected: Number(selected) || 0,
            price: Number(price) || 0,
            cash: Number(cash) || 0
        };
        if (!totals[state.type] && state.total) totals[state.type] = state.total;

        var count = items.length;
        var maxSlot = Math.max(0, count - 1);

        if (pendingSelect !== null) {
            cursor = clamp(Number(pendingSelect) || 0, 0, maxSlot);
            pendingSelect = null;
            render();
            emitSelect();
            return;
        }

        if (state.selected > 0) {
            cursor = clamp(state.selected - 1 - state.page * PAGE_SIZE, 0, maxSlot);
        } else {
            cursor = clamp(cursor, 0, maxSlot);
        }
        render();
    });

    prevBtn.addEventListener('click', function () { if (!prevBtn.disabled) step(-1); });
    nextBtn.addEventListener('click', function () { if (!nextBtn.disabled) step(1); });
    confirmBtn.addEventListener('click', function () { if (!confirmBtn.disabled) confirmItem(); });
    closeBtn.addEventListener('click', closeMenu);

    document.addEventListener('keydown', function (event) {
        if (ui.hidden) return;

        var key = event.key;
        if (key === 'ArrowLeft' || key === 'a' || key === 'A') {
            event.preventDefault();
            step(-1);
        } else if (key === 'ArrowRight' || key === 'd' || key === 'D') {
            event.preventDefault();
            step(1);
        } else if (key === 'ArrowUp') {
            event.preventDefault();
            selectCategory((state.type + TYPES.length - 1) % TYPES.length);
        } else if (key === 'ArrowDown') {
            event.preventDefault();
            selectCategory((state.type + 1) % TYPES.length);
        } else if (key >= '1' && key <= '5') {
            selectCategory(Number(key) - 1);
        } else if (key === 'Enter') {
            event.preventDefault();
            if (!confirmBtn.disabled) confirmItem();
        } else if (key === 'Escape') {
            event.preventDefault();
            closeMenu();
        }
    });

    buildMenu();
    render();
    emit('clothes:ready');
})();
