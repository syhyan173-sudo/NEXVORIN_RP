(function () {
    'use strict';

    var LOADING_MS = 10000;
    var MODE = { LOGIN: 0, REGISTER: 1, RECPASS: 2, VERIFY: 3, VERIFY_LOGIN: 4, RECOVERY: 5 };
    var ERR_TEXT = {
        1: 'Kode hanya boleh berisi angka.',
        2: 'Panjang sandi harus 7 sampai 32 karakter.',
        3: 'Sandi hanya boleh berisi A-Z, a-z, 0-9, _, [ ], ( ), ., @ dan #.'
    };
    var PASSWORD_CHARS = /^[A-Za-z0-9\[\]()_.@#]+$/;
    var PIN_DIGITS = /^\d{1,9}$/;
    var PASS_HINT = '7-32 karakter: A-Z a-z 0-9 _ [ ] ( ) . @ #';

    var MODES = {};
    MODES[MODE.LOGIN] = { pin: false, badge: 'Login', title: 'Selamat datang kembali', sub: 'Masukkan kata sandi UCP kamu untuk melanjutkan.', btn: 'Masuk', hint: '' };
    MODES[MODE.REGISTER] = { pin: false, badge: 'Daftar', title: 'Buat akun', sub: 'Akun belum terdaftar. Buat kata sandi untuk akunmu.', btn: 'Daftar', hint: PASS_HINT };
    MODES[MODE.RECPASS] = { pin: false, badge: 'Recovery', title: 'Ganti kata sandi', sub: 'Kode recovery sudah benar. Masukkan kata sandi baru.', btn: 'Simpan', hint: PASS_HINT };
    MODES[MODE.VERIFY] = { pin: true, badge: 'Verifikasi', title: 'Verifikasi akun', sub: 'Akun belum diverifikasi. Masukkan kode verifikasi.', btn: 'Verifikasi', hint: 'Kode hanya berisi angka' };
    MODES[MODE.VERIFY_LOGIN] = { pin: true, badge: 'Verifikasi', title: 'Verifikasi akun', sub: 'Akun sudah terdaftar namun belum diverifikasi. Masukkan kode.', btn: 'Verifikasi', hint: 'Kode hanya berisi angka' };
    MODES[MODE.RECOVERY] = { pin: true, badge: 'Recovery', title: 'Lupa kata sandi', sub: 'Kode recovery sudah dikirim ke DM Discord kamu. Masukkan kodenya.', btn: 'Lanjut', hint: 'Kode hanya berisi angka' };

    var STAGES = [
        { at: 0.00, title: 'Menghubungkan ke server', sub: 'Koneksi sedang dibangun, mohon tunggu' },
        { at: 0.20, title: 'Memuat aset & peta', sub: 'Kendaraan, pakaian, dan properti sedang disiapkan' },
        { at: 0.42, title: 'Menyinkronkan data', sub: 'Data akun dan karakter sedang diperiksa' },
        { at: 0.64, title: 'Menyiapkan dunia roleplay', sub: 'Jalanan, bisnis, dan warga sudah menunggumu' },
        { at: 0.86, title: 'Hampir selesai', sub: 'Siapkan kata sandimu' }
    ];

    var TIPS = [
        'Selamat datang di Nexvorin Roleplay! Roleplay dengan realistis membuat server lebih seru.',
        'Baca peraturan server di Discord: https://discord.gg/F94EunJ7SH',
        'Hormati pemain lain dan ikuti arahan staff.',
        'Jangan bagikan kata sandi kamu kepada siapa pun.'
    ];

    var $ = function (id) { return document.getElementById(id); };
    var el = {
        fill: $('fill'),
        pct: $('pct'),
        timer: $('timer'),
        statusText: $('status'),
        caption: $('caption'),
        subtitle: $('subtitle'),
        tip: $('tip'),
        navDots: $('navDots'),
        badge: $('authBadge'),
        authTitle: $('authTitle'),
        authSub: $('authSub'),
        input: $('authInput'),
        hint: $('authHint'),
        error: $('authError'),
        submit: $('authSubmit'),
        cancel: $('authCancel'),
        toggle: $('toggleVis'),
    };

    var state = { loading: false, done: false, base: 0, t0: 0, mode: MODE.LOGIN, pin: false, busy: false };
    var busyTimer = 0;
    var lastStage = -1;
    var tipIndex = -1;


    function emit() {
        var args = Array.prototype.slice.call(arguments);
        if (window.cef && typeof window.cef.emit === 'function') {
            window.cef.emit.apply(window.cef, args);
        }
    }

    function listen(name, callback) {
        if (window.cef && typeof window.cef.on === 'function') {
            window.cef.on(name, callback);
        }
    }

    function packText(text) {
        var out = [];
        for (var c = 0; c < 8; c++) {
            var value = 0;
            for (var b = 0; b < 4; b++) {
                var code = text.charCodeAt(c * 4 + b) || 0;
                value |= (code & 255) << (b * 8);
            }
            out.push(value);
        }
        return out;
    }


    function setText(node, text) {
        node.textContent = text;
        node.classList.remove('in');
        void node.offsetWidth;
        node.classList.add('in');
    }

    function setProgress(p) {
        var pct = Math.max(0, Math.min(1, p));
        el.fill.style.width = (pct * 100).toFixed(2) + '%';
        document.documentElement.style.setProperty('--p', pct.toFixed(4));
        el.pct.innerHTML = Math.floor(pct * 100) + '<small>%</small>';
    }

    function formatTime(ms) {
        var total = Math.max(0, Math.ceil(ms / 1000));
        var m = Math.floor(total / 60);
        var s = total % 60;
        return (m < 10 ? '0' : '') + m + ':' + (s < 10 ? '0' : '') + s;
    }

    function applyStage(p) {
        var idx = 0;
        for (var i = 0; i < STAGES.length; i++) {
            if (p >= STAGES[i].at) idx = i;
        }
        if (idx === lastStage) return;
        lastStage = idx;
        setText(el.caption, STAGES[idx].title);
        setText(el.subtitle, STAGES[idx].sub);
    }

    function nextTip() {
        tipIndex = (tipIndex + 1) % TIPS.length;
        setText(el.tip, TIPS[tipIndex]);
        var dots = el.navDots.children;
        for (var i = 0; i < dots.length; i++) {
            dots[i].classList.toggle('on', i === tipIndex);
        }
    }

    function buildNavDots() {
        for (var i = 0; i < TIPS.length; i++) {
            el.navDots.appendChild(document.createElement('span'));
        }
    }


    function frame() {
        if (state.loading) {
            var elapsed = Math.min(LOADING_MS, state.base + (performance.now() - state.t0));
            var p = elapsed / LOADING_MS;
            if (!state.done) {
                setProgress(p);
                el.timer.textContent = formatTime(LOADING_MS - elapsed);
            }
            applyStage(p);
        }
        requestAnimationFrame(frame);
    }


    function setError(text) {
        el.error.textContent = text || '';
        el.error.classList.remove('shake');
        if (text) {
            void el.error.offsetWidth;
            el.error.classList.add('shake');
        }
    }

    function setBusy(value) {
        state.busy = value;
        el.submit.textContent = value ? 'Memproses...' : MODES[state.mode].btn;
    }

    function showAuth(mode, err) {
        var m = MODES[mode] || MODES[MODE.LOGIN];
        state.mode = MODES[mode] ? mode : MODE.LOGIN;
        state.pin = m.pin;

        clearTimeout(busyTimer);
        setBusy(false);

        el.badge.textContent = m.badge;
        el.authTitle.textContent = m.title;
        el.authSub.textContent = m.sub;
        el.hint.textContent = m.hint;
        el.submit.textContent = m.btn;
        el.input.value = '';
        el.input.type = 'password';
        el.input.inputMode = m.pin ? 'numeric' : 'text';
        el.input.maxLength = m.pin ? 9 : 32;
        el.input.placeholder = m.pin ? 'Kode' : 'Kata sandi';
        el.toggle.textContent = 'LIHAT';
        setError(err ? ERR_TEXT[err] : '');

        document.body.classList.toggle('kind-pin', m.pin);
        document.body.classList.remove('loading-open');
        document.body.classList.add('auth-open');

    }

    function validate(value) {
        if (state.pin) {
            if (value.length === 0) return 'Kode verifikasi tidak boleh kosong.';
            return PIN_DIGITS.test(value) ? '' : ERR_TEXT[1];
        }

        if (value.length === 0) return 'Kata sandi tidak boleh kosong.';

        if (state.mode === MODE.REGISTER || state.mode === MODE.RECPASS) {
            if (value.length < 7 || value.length > 32) return ERR_TEXT[2];
            if (!PASSWORD_CHARS.test(value)) return ERR_TEXT[3];
        }
        return '';
    }

    function submit() {
        if (state.busy) return;

        var value = el.input.value;
        var message = validate(value);
        if (message) {
            setError(message);
            return;
        }

        el.input.value = '';
        setBusy(true);

        if (state.pin) {
            emit('auth:pin', parseInt(value, 10));
        } else {
            var c = packText(value);
            emit('auth:submit', c[0], c[1], c[2], c[3], c[4], c[5], c[6], c[7]);
        }

        busyTimer = setTimeout(function () {
            setBusy(false);
        }, 8000);
    }


    listen('loading:start', function (elapsed) {
        state.base = Math.max(0, Math.min(LOADING_MS, Number(elapsed) || 0));
        state.t0 = performance.now();
        state.loading = true;
        state.done = false;
        document.body.classList.add('loading-open');
    });

    listen('loading:done', function () {
        state.done = true;
        setProgress(1);
        el.timer.textContent = '00:00';
        el.statusText.textContent = 'Selesai, menunggu data akun';
        document.body.classList.add('loading-finished');
    });

    listen('auth:show', function (mode, err) {
        showAuth(Number(mode) || 0, Number(err) || 0);
    });


    document.querySelector('.discord-btn').tabIndex = -1;

    el.submit.addEventListener('click', submit);

    el.input.addEventListener('keydown', function (event) {
        if (event.key === 'Enter') submit();
    });

    el.input.addEventListener('input', function () {
        if (state.pin) {
            el.input.value = el.input.value.replace(/\D/g, '').slice(0, 9);
        }
        if (el.error.textContent) setError('');
    });

    el.cancel.addEventListener('click', function () {
        if (!state.busy) emit('auth:cancel');
    });

    el.toggle.addEventListener('click', function () {
        var reveal = el.input.type === 'password';
        el.input.type = reveal ? 'text' : 'password';
        el.toggle.textContent = reveal ? 'SEMBUNYIKAN' : 'LIHAT';
        el.input.focus();
    });


    buildNavDots();
    nextTip();
    setInterval(nextTip, 6000);
    requestAnimationFrame(frame);

    emit('auth:ready');
})();
