(function () {
    'use strict';

    var PAGE_SIZE = 4;

    var NOTICES = {
        1: 'Kamu harus berada di dekat garasi.',
        2: 'Kendaraan ini sudah tidak ada di garasi.',
        3: 'Kendaraan ini sedang keluar.'
    };

    var overlay = document.getElementById('overlay');
    var grid = document.getElementById('grid');
    var emptyEl = document.getElementById('empty');
    var searchEl = document.getElementById('search');
    var sortEl = document.getElementById('sort');
    var prevBtn = document.getElementById('prevPage');
    var nextBtn = document.getElementById('nextPage');
    var pageInfo = document.getElementById('pageInfo');
    var takeBtn = document.getElementById('takeButton');
    var detailFav = document.getElementById('detailFav');
    var toastEl = document.getElementById('toast');
    var toastTimer = null;

    var state = {
        items: [],
        garageName: '-',
        isPublic: true,
        bank: 0,
        cash: 0,
        tab: 'all',
        view: 'grid',
        page: 0,
        selected: -1
    };

    function emit(name) {
        var args = Array.prototype.slice.call(arguments, 1);
        try {
            if (window.cef && typeof window.cef.emit === 'function') {
                window.cef.emit.apply(window.cef, [name].concat(args));
            }
        } catch (e) {}
    }

    function listen(name, fn) {
        try {
            if (window.cef && typeof window.cef.on === 'function') window.cef.on(name, fn);
        } catch (e) {}
    }

    function unpack(values) {
        var out = '';
        for (var i = 0; i < values.length; i++) {
            var v = values[i] >>> 0;
            for (var b = 0; b < 4; b++) {
                var code = (v >>> (b * 8)) & 255;
                if (code !== 0) out += String.fromCharCode(code);
            }
        }
        return out.trim();
    }

    function money(v) {
        return '$' + (Number(v) || 0).toLocaleString('en-US');
    }

    function toast(msg, isError) {
        toastEl.textContent = msg;
        toastEl.classList.toggle('error', !!isError);
        toastEl.classList.add('show');
        clearTimeout(toastTimer);
        toastTimer = setTimeout(function () { toastEl.classList.remove('show'); }, 2200);
    }

    function filtered() {
        var q = searchEl.value.trim().toLowerCase();
        var list = state.items.filter(function (it) {
            if (state.tab === 'here' && it.status !== 0) return false;
            if (state.tab === 'out' && it.status !== 1) return false;
            if (state.tab === 'fav' && !it.fav) return false;
            if (q && (it.name + ' ' + it.plate).toLowerCase().indexOf(q) === -1) return false;
            return true;
        });
        if (sortEl.value === 'name') {
            list = list.slice().sort(function (a, b) { return a.name.localeCompare(b.name); });
        }
        return list;
    }

    function countFor(tab) {
        return state.items.filter(function (it) {
            if (tab === 'all') return true;
            if (tab === 'here') return it.status === 0;
            if (tab === 'out') return it.status === 1;
            if (tab === 'fav') return !!it.fav;
            return false;
        }).length;
    }

    function barClass(v) {
        return v <= 20 ? 'crit' : (v <= 45 ? 'low' : '');
    }

    function bar(label, v) {
        return '<div><div class="bar-label"><span>' + label + '</span><span>' + v + '%</span></div>' +
            '<div class="bar"><i class="' + barClass(v) + '" style="width:' + v + '%"></i></div></div>';
    }

    var CAR_SVG = '<svg viewBox="0 0 24 24"><path d="M5 11l1.6-4.2A2 2 0 0 1 8.5 5.5h7a2 2 0 0 1 1.9 1.3L19 11v6h-2v2h-2v-2H9v2H7v-2H5zm2.4-2h9.2l-1-2.6h-7.2zM7 13v2h2v-2zm8 0v2h2v-2z" fill="currentColor"/></svg>';
    var BIKE_SVG = '<svg viewBox="0 0 24 24"><path d="M5 17a3.5 3.5 0 1 0 0 .01zM19 17a3.5 3.5 0 1 0 0 .01zM7.5 15 10 9h4l2 3h2M10 9l1.5-3H14" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"/></svg>';

    function render() {
        ['all', 'fav', 'here', 'out'].forEach(function (t) {
            var el = document.querySelector('[data-count="' + t + '"]');
            if (el) el.textContent = countFor(t);
        });
        document.querySelectorAll('.tab').forEach(function (b) {
            b.classList.toggle('active', b.getAttribute('data-tab') === state.tab);
        });

        var list = filtered();
        var pages = Math.max(1, Math.ceil(list.length / PAGE_SIZE));
        if (state.page > pages - 1) state.page = pages - 1;
        if (state.page < 0) state.page = 0;
        var pageItems = list.slice(state.page * PAGE_SIZE, state.page * PAGE_SIZE + PAGE_SIZE);

        if (state.selected === -1 || !state.items[state.selected]) {
            state.selected = list.length ? list[0].idx : -1;
        }

        grid.innerHTML = '';
        grid.classList.toggle('list-view', state.view === 'list');
        pageItems.forEach(function (it) {
            grid.appendChild(buildCard(it));
        });
        emptyEl.classList.toggle('show', list.length === 0);

        pageInfo.textContent = 'Page ' + (state.page + 1) + ' of ' + pages;
        prevBtn.disabled = state.page <= 0;
        nextBtn.disabled = state.page >= pages - 1;

        renderDetail();
    }

    function buildCard(it) {
        var card = document.createElement('div');
        card.className = 'card' + (it.idx === state.selected ? ' selected' : '');
        var fav = !!it.fav;
        var isOut = it.status === 1;

        card.innerHTML =
            '<button class="star' + (fav ? ' on' : '') + '" type="button" aria-label="Favorit">' + (fav ? '★' : '☆') + '</button>' +
            '<div class="card-preview">' + (it.bike ? BIKE_SVG : CAR_SVG) + '</div>' +
            '<div class="card-info">' +
                '<p class="card-name"></p>' +
                '<p class="card-sub">' + (it.bike ? 'Motorcycle' : 'Car') + ' · ' + it.name + '</p>' +
                '<div class="card-row">' +
                    '<span class="plate"></span>' +
                    '<span class="status-badge' + (isOut ? ' out' : '') + '">' + (isOut ? 'OUT' : 'HERE') + '</span>' +
                '</div>' +
            '</div>' +
            '<div class="bars">' + bar('BBM', it.fuel) + bar('Mesin', it.engine) + bar('Bodi', it.body) + '</div>' +
            '<div class="card-actions"><button class="btn-take" type="button"' + (isOut ? ' disabled' : '') + '>TAKE OUT</button></div>';

        card.querySelector('.card-name').textContent = it.name;
        card.querySelector('.plate').textContent = it.plate;

        card.addEventListener('click', function () {
            state.selected = it.idx;
            renderDetail();
            document.querySelectorAll('.card').forEach(function (c) { c.classList.remove('selected'); });
            card.classList.add('selected');
        });
        card.querySelector('.star').addEventListener('click', function (e) {
            e.stopPropagation();
            toggleFav(it);
        });
        card.querySelector('.btn-take').addEventListener('click', function (e) {
            e.stopPropagation();
            takeOut(it.idx);
        });
        card.addEventListener('dblclick', function () { takeOut(it.idx); });
        return card;
    }

    function ringSet(id, textId, v) {
        var el = document.getElementById(id);
        var offset = 125.66 * (1 - v / 100);
        el.style.strokeDashoffset = offset;
        el.classList.toggle('low', v > 20 && v <= 45);
        el.classList.toggle('crit', v <= 20);
        document.getElementById(textId).textContent = v + '%';
    }

    function renderDetail() {
        var it = state.items[state.selected];
        if (!it) {
            document.getElementById('detailName').textContent = 'Tidak ada';
            document.getElementById('detailPlate').textContent = '-';
            document.getElementById('conditionList').innerHTML = '';
            takeBtn.disabled = true;
            detailFav.textContent = '☆';
            return;
        }
        var isOut = it.status === 1;
        document.getElementById('detailName').textContent = it.name;
        document.getElementById('detailPlate').textContent = it.plate;
        document.getElementById('infoPlate').textContent = it.plate;
        document.getElementById('infoModel').textContent = it.name;
        document.getElementById('infoStatus').textContent = isOut ? 'Keluar' : 'Di garasi';
        document.getElementById('infoLocation').textContent = isOut ? 'Di luar' : state.garageName;

        var badge = document.getElementById('detailStatus');
        badge.textContent = isOut ? 'OUT' : 'HERE';
        badge.classList.toggle('out', isOut);

        ringSet('ringFuel', 'ringFuelText', it.fuel);
        ringSet('ringEngine', 'ringEngineText', it.engine);
        ringSet('ringBody', 'ringBodyText', it.body);

        var cond = document.getElementById('conditionList');
        cond.innerHTML = '';
        if (it.broken) {
            cond.appendChild(conditionItem('Bodi rusak', true));
        } else {
            cond.appendChild(conditionItem('Bodi dalam kondisi baik', false));
        }
        if (it.fuel <= 20) cond.appendChild(conditionItem('BBM hampir habis', true));

        var fav = !!it.fav;
        detailFav.textContent = fav ? '★' : '☆';
        detailFav.classList.toggle('on', fav);
        detailFav.onclick = function () { toggleFav(it); };

        takeBtn.disabled = isOut;
        takeBtn.onclick = function () { takeOut(it.idx); };
    }

    function conditionItem(text, bad) {
        var li = document.createElement('li');
        li.className = bad ? 'bad' : 'ok';
        li.textContent = (bad ? '⚠ ' : '✓ ') + text;
        return li;
    }

    function toggleFav(it) {
        it.fav = !it.fav;
        emit('garage:fav', it.idx, it.fav ? 1 : 0);
        render();
    }

    function takeOut(idx) {
        var it = state.items[idx];
        if (!it) return;
        if (it.status === 1) return toast('Kendaraan ini sedang keluar.', true);
        emit('garage:takeout', idx);
    }

    function show() {
        overlay.classList.add('show');
        overlay.setAttribute('aria-hidden', 'false');
        render();
        setTimeout(function () { searchEl.blur(); }, 0);
    }

    function hide() {
        overlay.classList.remove('show');
        overlay.setAttribute('aria-hidden', 'true');
    }

    function close() {
        hide();
        emit('garage:close');
    }

    listen('garage:reset', function () {
        state.items = [];
        state.selected = -1;
        state.page = 0;
    });

    listen('garage:item', function (idx, status, bike, fuel, engine, body, broken, fav,
                                    n0, n1, n2, n3, p0, p1) {
        state.items.push({
            idx: idx,
            status: status,
            bike: !!bike,
            fuel: Math.max(0, Math.min(100, fuel)),
            engine: Math.max(0, Math.min(100, engine)),
            body: Math.max(0, Math.min(100, body)),
            broken: !!broken,
            fav: !!fav,
            name: unpack([n0, n1, n2, n3]),
            plate: unpack([p0, p1])
        });
    });

    listen('garage:open', function (isPublic, bank, cash, t0, t1, t2, t3, t4, t5) {
        state.isPublic = !!isPublic;
        state.bank = bank;
        state.cash = cash;
        state.garageName = unpack([t0, t1, t2, t3, t4, t5]) || '-';
        document.getElementById('garageName').textContent = state.garageName.toUpperCase();
        document.getElementById('bankMoney').textContent = money(bank);
    });

    listen('garage:show', function () { show(); });
    listen('garage:hide', function () { hide(); });
    listen('garage:notice', function (code) {
        toast(NOTICES[code] || 'Terjadi kesalahan.', true);
    });

    document.getElementById('closeButton').addEventListener('click', close);

    document.getElementById('tabs').addEventListener('click', function (e) {
        var btn = e.target.closest('.tab');
        if (!btn) return;
        state.tab = btn.getAttribute('data-tab');
        state.page = 0;
        state.selected = -1;
        render();
    });

    document.querySelector('.view-toggle').addEventListener('click', function (e) {
        var btn = e.target.closest('.view-button');
        if (!btn) return;
        state.view = btn.getAttribute('data-view');
        document.querySelectorAll('.view-button').forEach(function (b) {
            b.classList.toggle('active', b === btn);
        });
        render();
    });

    searchEl.addEventListener('input', function () { state.page = 0; render(); });
    sortEl.addEventListener('change', render);
    prevBtn.addEventListener('click', function () { state.page--; render(); });
    nextBtn.addEventListener('click', function () { state.page++; render(); });

    document.addEventListener('keydown', function (e) {
        if (e.key === 'Escape' && overlay.classList.contains('show')) close();
    });

    if (!window.cef) {
        var demo = [
            { s: 0, b: 0, f: 62, e: 100, d: 100, n: 'Night Runner', p: 'AWTEST1' },
            { s: 0, b: 0, f: 99, e: 98, d: 99, n: 'Sultan RS', p: '85FLTS41' },
            { s: 1, b: 0, f: 64, e: 99, d: 99, n: 'Sultan RS', p: '67KUU262' },
            { s: 0, b: 1, f: 55, e: 100, d: 100, n: 'Akuma', p: '06YGL414', fav: 1 },
            { s: 0, b: 0, f: 92, e: 99, d: 96, n: 'Ignus', p: '69THP642' }
        ];
        setTimeout(function () {
            emit('garage:reset');
            demo.forEach(function (v, i) {
                state.items.push({ idx: i, status: v.s, bike: !!v.b, fuel: v.f, engine: v.e, body: v.d,
                    broken: false, fav: !!v.fav, name: v.n, plate: v.p });
            });
            state.garageName = 'LEGION SQUARE PARKING';
            document.getElementById('garageName').textContent = state.garageName;
            document.getElementById('bankMoney').textContent = money(86928);
            show();
        }, 200);
    }

    emit('garage:ready');
})();
