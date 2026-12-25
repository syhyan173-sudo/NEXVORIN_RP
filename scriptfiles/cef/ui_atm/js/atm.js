(function () {
    'use strict';

    var overlay = document.getElementById('overlay');
    var holderEl = document.getElementById('holderName');
    var accountEl = document.getElementById('accountNumber');
    var cashEl = document.getElementById('cashValue');
    var bankEl = document.getElementById('bankValue');
    var noticeEl = document.getElementById('notice');
    var listEl = document.getElementById('activityList');
    var emptyEl = document.getElementById('activityEmpty');
    var depositInput = document.getElementById('depositAmount');
    var withdrawInput = document.getElementById('withdrawAmount');
    var transferAccount = document.getElementById('transferAccount');
    var transferAmount = document.getElementById('transferAmount');
    var tabButtons = document.querySelectorAll('.tab');
    var panels = document.querySelectorAll('.panel');
    var chips = document.querySelectorAll('.chip');

    var activity = [];
    var noticeTimer = null;

    var TYPE_LABEL = ['SETOR', 'TARIK', 'TRANSFER KELUAR', 'TRANSFER MASUK'];
    var TYPE_DIR = ['in', 'out', 'out', 'in'];

    var NOTICES = {
        1: ['ok', 'Setor berhasil.'],
        2: ['ok', 'Tarik tunai berhasil.'],
        3: ['ok', 'Transfer berhasil.'],
        10: ['error', 'Jumlah tidak valid (minimal $1).'],
        11: ['error', 'Uang tunai tidak mencukupi.'],
        12: ['error', 'Saldo bank tidak mencukupi.'],
        13: ['error', 'Nomor rekening tidak valid.'],
        14: ['error', 'Pemilik rekening tidak sedang online.'],
        15: ['error', 'Tidak dapat transfer ke rekening sendiri.']
    };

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
        return '$' + (Number(value) || 0).toLocaleString('en-US');
    }

    function unpackName(values) {
        var result = '';
        for (var i = 0; i < values.length; i++) {
            var value = values[i] >>> 0;
            for (var b = 0; b < 4; b++) {
                var code = (value >>> (b * 8)) & 255;
                if (code !== 0) result += String.fromCharCode(code);
            }
        }
        return result;
    }

    function digitsOnly(raw) {
        return String(raw || '').replace(/\D/g, '');
    }

    function toNumber(raw) {
        var digits = digitsOnly(raw);
        if (!digits) return 0;
        var n = parseInt(digits, 10);
        return n > 2000000000 ? 2000000000 : n;
    }

    function pad(n) {
        return n < 10 ? '0' + n : String(n);
    }

    function showNotice(kind, text) {
        noticeEl.className = 'notice is-visible ' + kind;
        noticeEl.textContent = text;
        clearTimeout(noticeTimer);
        noticeTimer = setTimeout(function () {
            noticeEl.className = 'notice';
        }, 3500);
    }

    function setTab(tab) {
        for (var i = 0; i < tabButtons.length; i++) {
            tabButtons[i].classList.toggle('is-active', tabButtons[i].getAttribute('data-tab') === tab);
        }
        for (var j = 0; j < panels.length; j++) {
            panels[j].hidden = panels[j].getAttribute('data-panel') !== tab;
        }
        noticeEl.className = 'notice';
    }

    function clearInputs() {
        depositInput.value = '';
        withdrawInput.value = '';
        transferAccount.value = '';
        transferAmount.value = '';
    }

    function renderActivity() {
        listEl.innerHTML = '';

        for (var i = 0; i < activity.length; i++) {
            var row = activity[i];
            var dir = TYPE_DIR[row.type] || 'out';

            var li = document.createElement('li');

            var left = document.createElement('div');
            var type = document.createElement('div');
            type.className = 'type';
            type.textContent = TYPE_LABEL[row.type] || 'TRANSAKSI';
            var meta = document.createElement('div');
            meta.className = 'meta';
            meta.textContent = pad(Math.floor(row.minute / 60)) + ':' + pad(row.minute % 60);
            left.appendChild(type);
            left.appendChild(meta);

            var amount = document.createElement('div');
            amount.className = 'amount ' + dir;
            amount.textContent = (dir === 'in' ? '+' : '-') + money(row.amount);

            li.appendChild(left);
            li.appendChild(amount);
            listEl.appendChild(li);
        }

        emptyEl.hidden = activity.length > 0;
    }


    listen('atm:state', function (cash, bank, accountNumber) {
        var packed = Array.prototype.slice.call(arguments, 3);
        holderEl.textContent = unpackName(packed) || '-';
        accountEl.textContent = String(Number(accountNumber) || 0);
        cashEl.textContent = money(cash);
        bankEl.textContent = money(bank);
    });

    listen('atm:logreset', function () {
        activity = [];
        renderActivity();
    });

    listen('atm:logline', function (type, amount, minute) {
        activity.push({ type: Number(type), amount: Number(amount), minute: Number(minute) });
        renderActivity();
    });

    listen('atm:notice', function (code) {
        var key = Number(code);
        var info = NOTICES[key] || ['error', 'Terjadi kesalahan, coba lagi.'];
        showNotice(info[0], info[1]);

        if (key === 1) depositInput.value = '';
        if (key === 2) withdrawInput.value = '';
        if (key === 3) {
            transferAccount.value = '';
            transferAmount.value = '';
        }
    });

    listen('atm:show', function () {
        clearInputs();
        setTab('deposit');
        overlay.classList.add('is-open');
        overlay.setAttribute('aria-hidden', 'false');
    });

    listen('atm:hide', function () {
        overlay.classList.remove('is-open');
        overlay.setAttribute('aria-hidden', 'true');
    });


    for (var t = 0; t < tabButtons.length; t++) {
        tabButtons[t].addEventListener('click', function () {
            setTab(this.getAttribute('data-tab'));
        });
    }

    for (var c = 0; c < chips.length; c++) {
        chips[c].addEventListener('click', function () {
            withdrawInput.value = this.getAttribute('data-amount');
            withdrawInput.focus();
        });
    }

    var amountInputs = [depositInput, withdrawInput, transferAccount, transferAmount];
    for (var k = 0; k < amountInputs.length; k++) {
        amountInputs[k].addEventListener('input', function () {
            this.value = digitsOnly(this.value);
        });
    }

    document.getElementById('depositBtn').addEventListener('click', function () {
        var amount = toNumber(depositInput.value);
        if (amount < 1) {
            showNotice('error', 'Masukkan jumlah minimal $1.');
            return;
        }
        emit('atm:deposit', amount);
    });

    document.getElementById('withdrawBtn').addEventListener('click', function () {
        var amount = toNumber(withdrawInput.value);
        if (amount < 1) {
            showNotice('error', 'Masukkan jumlah minimal $1.');
            return;
        }
        emit('atm:withdraw', amount);
    });

    document.getElementById('transferBtn').addEventListener('click', function () {
        var account = toNumber(transferAccount.value);
        var amount = toNumber(transferAmount.value);
        if (account < 1) {
            showNotice('error', 'Masukkan nomor rekening tujuan.');
            return;
        }
        if (amount < 1) {
            showNotice('error', 'Masukkan jumlah minimal $1.');
            return;
        }
        emit('atm:transfer', account, amount);
    });

    document.getElementById('closeButton').addEventListener('click', function () {
        emit('atm:close');
    });

    document.getElementById('refreshButton').addEventListener('click', function () {
        emit('atm:refresh');
    });

    document.addEventListener('keydown', function (event) {
        if (event.key === 'Escape') {
            emit('atm:close');
            return;
        }
        if (event.key === 'Enter') {
            var active = document.querySelector('.tab.is-active');
            if (active) {
                document.getElementById(active.getAttribute('data-tab') + 'Btn').click();
            }
        }
    });

    renderActivity();
    emit('atm:ready');
})();
