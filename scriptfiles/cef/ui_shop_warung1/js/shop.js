(function () {
    'use strict';

    var overlay = document.getElementById('overlay');
    var productGrid = document.getElementById('productGrid');
    var cartList = document.getElementById('cartList');
    var itemCountEl = document.getElementById('itemCount');
    var totalPriceEl = document.getElementById('totalPrice');
    var clearButton = document.getElementById('clearButton');
    var payCashButton = document.getElementById('payCashButton');
    var payCardButton = document.getElementById('payCardButton');

    var products = {};
    var cart = {};
    var summary = { count: 0, total: 0, cash: 0, bank: 0 };

    var iconFiles = [
        'item-00-rice.png', 'item-01-water.png', 'item-02-skateboard.png',
        'item-03-fishing-rod.png', 'item-04-cigarettes.png', 'item-05-baseball-bat.png',
        'item-06-knife.png', 'item-07-golf-stick.png', 'item-08-pool-cue.png',
        'item-09-hunting-rifle.png', 'item-10-ammo.png', 'item-11-screwdriver.png',
        'item-12-spray.png', 'item-13-flashlight.png', 'item-14-hoe.png',
        'item-15-fishing-rod.png', 'item-16-bait.png', 'item-17-bucket.png',
        'item-18-toll-card.png'
    ];

    function emit(name) {
        var args = Array.prototype.slice.call(arguments, 1);
        try {
            if (window.cef && typeof window.cef.emit === 'function') {
                window.cef.emit.apply(window.cef, [name].concat(args));
            }
        } catch (error) {
        }
    }

    function listen(name, callback) {
        try {
            if (window.cef && typeof window.cef.on === 'function') {
                window.cef.on(name, callback);
            }
        } catch (error) {}
    }

    function money(value) {
        value = Number(value) || 0;
        return '$' + value.toLocaleString('en-US');
    }

    function unpackName(values) {
        var result = '';
        for (var i = 0; i < values.length; i++) {
            var value = values[i] >>> 0;
            for (var byte = 0; byte < 4; byte++) {
                var code = (value >>> (byte * 8)) & 255;
                if (code !== 0) result += String.fromCharCode(code);
            }
        }
        return result;
    }

    function iconPath(id) {
        var file = iconFiles[id] || 'item-00-rice.png';
        return 'icons/' + file;
    }

    function isSingleItem(id) {
        return (id >= 5 && id <= 9) || id === 11 || id === 18;
    }

    function renderProducts() {
        var keys = Object.keys(products).sort(function (a, b) { return Number(a) - Number(b); });
        productGrid.innerHTML = '';

        if (!keys.length) {
            productGrid.innerHTML = '<div class="loading-state">Katalog belum diterima dari server.</div>';
            return;
        }

        keys.forEach(function (key) {
            var product = products[key];
            var card = document.createElement('article');
            card.className = 'product-card';

            var imageWrap = document.createElement('div');
            imageWrap.className = 'product-image';
            var image = document.createElement('img');
            image.src = iconPath(product.id);
            image.alt = product.name;
            image.draggable = false;
            imageWrap.appendChild(image);

            var name = document.createElement('div');
            name.className = 'product-name';
            name.textContent = product.name;
            name.title = product.name;

            var price = document.createElement('div');
            price.className = 'product-price';
            price.textContent = money(product.price);

            var add = document.createElement('button');
            add.className = 'add-button';
            add.type = 'button';
            add.textContent = 'Add to cart';
            add.addEventListener('click', function () { emit('shop:add', product.id); });

            card.appendChild(imageWrap);
            card.appendChild(name);
            card.appendChild(price);
            card.appendChild(add);
            productGrid.appendChild(card);
        });
    }

    function renderCart() {
        var ids = Object.keys(cart).filter(function (id) { return cart[id] > 0; });
        ids.sort(function (a, b) { return Number(a) - Number(b); });
        cartList.innerHTML = '';

        if (!ids.length) {
            var empty = document.createElement('div');
            empty.className = 'empty-cart';
            empty.innerHTML = '<div class="empty-bag">▱</div><strong>Cart is empty</strong>';
            cartList.appendChild(empty);
        } else {
            ids.forEach(function (id) {
                var product = products[id];
                if (!product) return;
                var quantity = Number(cart[id]) || 0;

                var row = document.createElement('div');
                row.className = 'cart-row';

                var imageWrap = document.createElement('div');
                imageWrap.className = 'cart-image';
                var image = document.createElement('img');
                image.src = iconPath(product.id);
                image.alt = product.name;
                image.draggable = false;
                imageWrap.appendChild(image);

                var copy = document.createElement('div');
                copy.className = 'cart-item-copy';
                var name = document.createElement('div');
                name.className = 'cart-item-name';
                name.textContent = product.name;
                var price = document.createElement('div');
                price.className = 'cart-item-price';
                price.textContent = money(product.price);
                copy.appendChild(name);
                copy.appendChild(price);

                var controls = document.createElement('div');
                controls.className = 'quantity-controls';
                var minus = document.createElement('button');
                minus.className = 'qty-button';
                minus.type = 'button';
                minus.textContent = '−';
                minus.setAttribute('aria-label', 'Kurangi ' + product.name);
                minus.addEventListener('click', function () { emit('shop:minus', product.id); });
                var qty = document.createElement('strong');
                qty.textContent = String(quantity);
                var plus = document.createElement('button');
                plus.className = 'qty-button';
                plus.type = 'button';
                plus.textContent = '+';
                plus.setAttribute('aria-label', 'Tambah ' + product.name);
                plus.disabled = isSingleItem(product.id);
                plus.style.opacity = plus.disabled ? '.35' : '1';
                plus.style.cursor = plus.disabled ? 'default' : 'pointer';
                plus.addEventListener('click', function () { emit('shop:add', product.id); });
                var remove = document.createElement('button');
                remove.className = 'remove-button';
                remove.type = 'button';
                remove.textContent = '×';
                remove.setAttribute('aria-label', 'Hapus ' + product.name);
                remove.addEventListener('click', function () { emit('shop:remove', product.id); });
                controls.appendChild(minus);
                controls.appendChild(qty);
                controls.appendChild(plus);
                controls.appendChild(remove);

                row.appendChild(imageWrap);
                row.appendChild(copy);
                row.appendChild(controls);
                cartList.appendChild(row);
            });
        }

        itemCountEl.textContent = String(summary.count);
        totalPriceEl.textContent = money(summary.total);
        var hasItems = summary.count > 0 && summary.total > 0;
        clearButton.disabled = !hasItems;
        clearButton.style.display = hasItems ? 'inline-flex' : 'none';
        payCashButton.disabled = !hasItems || summary.cash < summary.total;
        payCardButton.disabled = !hasItems || summary.bank < summary.total;
        payCashButton.title = summary.cash >= summary.total ? '' : 'Saldo tunai tidak cukup';
        payCardButton.title = summary.bank >= summary.total ? '' : 'Saldo bank tidak cukup';
    }

    listen('shop:catalogreset', function () {
        products = {};
        renderProducts();
    });

    listen('shop:product', function (id, model, price) {
        var packed = Array.prototype.slice.call(arguments, 3);
        products[id] = {
            id: Number(id),
            model: Number(model),
            price: Number(price),
            name: unpackName(packed)
        };
        renderProducts();
    });

    listen('shop:cartreset', function () {
        cart = {};
        renderCart();
    });

    listen('shop:cartline', function (id, quantity) {
        cart[Number(id)] = Number(quantity) || 0;
        renderCart();
    });

    listen('shop:summary', function (count, total, cash, bank) {
        summary.count = Number(count) || 0;
        summary.total = Number(total) || 0;
        summary.cash = Number(cash) || 0;
        summary.bank = Number(bank) || 0;
        renderCart();
    });

    listen('shop:show', function () {
        overlay.classList.add('is-open');
        overlay.setAttribute('aria-hidden', 'false');
    });

    listen('shop:hide', function () {
        overlay.classList.remove('is-open');
        overlay.setAttribute('aria-hidden', 'true');
    });

    document.getElementById('closeButton').addEventListener('click', function () { emit('shop:close'); });
    clearButton.addEventListener('click', function () { emit('shop:clear'); });
    payCashButton.addEventListener('click', function () { emit('shop:paycash'); });
    payCardButton.addEventListener('click', function () { emit('shop:paycard'); });

    document.addEventListener('keydown', function (event) {
        if (event.key === 'Escape' && overlay.classList.contains('is-open')) {
            event.preventDefault();
            emit('shop:close');
        }
    });

    emit('shop:ready');
})();
