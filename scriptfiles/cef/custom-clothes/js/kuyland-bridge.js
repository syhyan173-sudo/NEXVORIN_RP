(function (global) {
    'use strict';

    var PAGE_CREATOR = 0;
    var PAGE_SHOP = 1;
    var PAGE_BARBER = 2;
    var PAGE_TATTOO = 3;
    var PAGE_POLICE = 4;

    var PART = {
        FACE: 0,
        HAIR: 1,
        BEARD: 2,
        EYEBROW: 3,
        MAKEUP: 4,
        SHIRT: 5,
        PANTS: 6,
        SHOES: 7,
        UNDERWEAR: 8,
        BACKPACK: 9,
        WATCH: 10,
        EARRING: 11,
        MASK: 12,
        HAT: 13,
        NECKLACE: 14,
        VEST: 15,
        GLASSES: 16,
        TATTOO_ARM_L: 17,
        TATTOO_ARM_R: 18,
        TATTOO_LEG_L: 19,
        TATTOO_LEG_R: 20,
        TATTOO_TORSO_FRONT: 21,
        TATTOO_TORSO_BACK: 22,
        COP_SHIRT: 100,
        COP_PANTS: 101,
        COP_BOOT: 102,
        COP_HAT: 103,
        COP_VEST: 104,
        COP_BELT: 105,
        COP_CORPS: 106
    };

    var NON_POLICE_MAP = {
        rosto: PART.FACE,
        cabelo: PART.HAIR,
        barba: PART.BEARD,
        sobrancelha: PART.EYEBROW,
        maquiagem: PART.MAKEUP,
        camisa: PART.SHIRT,
        calca: PART.PANTS,
        sapato: PART.SHOES,
        mochila: PART.BACKPACK,
        relogio: PART.WATCH,
        brinco: PART.EARRING,
        mascara: PART.MASK,
        chapeu: PART.HAT,
        corrente: PART.NECKLACE,
        colete: PART.VEST,
        oculos: PART.GLASSES,
        tatto_bracoe: PART.TATTOO_ARM_L,
        tatto_bracod: PART.TATTOO_ARM_R,
        tatto_pernae1: PART.TATTOO_LEG_L,
        tatto_pernad1: PART.TATTOO_LEG_R,
        tatto_corpo: PART.TATTOO_TORSO_FRONT,
        tatto_corpo1: PART.TATTOO_TORSO_FRONT,
        tatto_costas: PART.TATTOO_TORSO_BACK,
        tatto_costas1: PART.TATTOO_TORSO_BACK
    };

    var POLICE_MAP = {
        camisa: PART.COP_SHIRT,
        calca: PART.COP_PANTS,
        sapato: PART.COP_BOOT,
        chapeu: PART.COP_HAT,
        colete: PART.COP_VEST,
        cinto: PART.COP_BELT
    };

    function detectPageId() {
        var name = (global.location.pathname || '').split('/').pop().toLowerCase();
        if (name === 'shop.html') return PAGE_SHOP;
        if (name === 'barber.html') return PAGE_BARBER;
        if (name === 'tatto.html') return PAGE_TATTOO;
        if (name === 'police.html') return PAGE_POLICE;
        return PAGE_CREATOR;
    }

    var currentPage = detectPageId();
    var isPolicePage = currentPage === PAGE_POLICE;
    var SHOP_CAM_MODES = [
        { id: 0, label: 'Badan' },
        { id: 1, label: 'Kepala' },
        { id: 2, label: 'Tangan' },
        { id: 3, label: 'Kaki' }
    ];
    var BARBER_CAM_MODES = [
        { id: 0, label: 'Wajah' },
        { id: 1, label: 'Rambut' },
        { id: 2, label: 'Alis' },
        { id: 3, label: 'Jenggot' },
        { id: 4, label: 'Riasan' }
    ];
    var TATTOO_CAM_MODES = [
        { id: 0, label: 'Badan' },
        { id: 1, label: 'Lengan' },
        { id: 2, label: 'Lengan Kiri' },
        { id: 3, label: 'Lengan Kanan' },
        { id: 4, label: 'Kaki' },
        { id: 5, label: 'Kaki Kiri' },
        { id: 6, label: 'Kaki Kanan' },
        { id: 7, label: 'Dada' },
        { id: 8, label: 'Punggung' }
    ];

    function getActiveCamModes() {
        if (currentPage === PAGE_BARBER) {
            var isFem = (state.skin === 9 || state.skin === 272);
            return BARBER_CAM_MODES.filter(function (entry) {
                if (isFem && entry.id === 3) return false;
                if (!isFem && entry.id === 4) return false;
                return true;
            });
        }
        if (currentPage === PAGE_TATTOO) return TATTOO_CAM_MODES;
        return SHOP_CAM_MODES;
    }

    var state = {
        skin: isPolicePage ? 271 : 7,
        tone: 1,
        face: 1,
        hairStyle: 0,
        hairColor: 1,
        board: currentPage === PAGE_CREATOR,
        camFace: currentPage === PAGE_BARBER,
        shopCamMode: 0,
        shopTotal: 0,
        playerGender: 0,
        mode: 0
    };

    var confirmLocked = false;
    var syncingGenderUi = false;
    var toastTimer = null;
    var lastEmitted = {};
    var listeners = {};
    var attachedToCef = {};

    function hasCef() {
        return !!(global.cef && typeof global.cef.emit === 'function');
    }

    function toInt(val, fallback) {
        var n = parseInt(val, 10);
        return Number.isFinite(n) ? n : (fallback || 0);
    }

    function bindToCef(eventName) {
        if (attachedToCef[eventName] || !(global.cef && typeof global.cef.on === 'function')) return;
        attachedToCef[eventName] = true;
        try {
            global.cef.on(eventName, function () {
                var args = Array.prototype.slice.call(arguments);
                var fns = listeners[eventName] || [];
                for (var i = 0; i < fns.length; i++) {
                    fns[i].apply(null, args);
                }
            });
        } catch (err) {
            if (global.console) global.console.error('[CustomCharBridge] on error:', err);
        }
    }

    var Bridge = {
        isCef: hasCef,
        emit: function () {
            var args = Array.prototype.slice.call(arguments);
            if (hasCef()) {
                try {
                    global.cef.emit.apply(global.cef, args);
                } catch (err) {
                    if (global.console) global.console.error('[CustomCharBridge] emit error:', err);
                }
            } else if (global.console) {
                global.console.info('[CustomCharPrototype] emit ->', args[0], args.slice(1));
            }
        },
        on: function (eventName, cb) {
            if (!listeners[eventName]) listeners[eventName] = [];
            listeners[eventName].push(cb);
            bindToCef(eventName);
        },
        syncCefListeners: function () {
            Object.keys(listeners).forEach(bindToCef);
        }
    };

    function emitPart(partId, style, tex, colorIdx) {
        var key = String(partId);
        var sig = style + ':' + tex + ':' + (colorIdx || 0);
        if (lastEmitted[key] === sig) return;
        lastEmitted[key] = sig;
        Bridge.emit('customchar:part', toInt(partId), toInt(style), toInt(tex), toInt(colorIdx, 0));
    }

    function emitConfirmOnce() {
        if (confirmLocked) return;
        confirmLocked = true;
        Bridge.emit('customchar:confirm');
        global.setTimeout(function () { confirmLocked = false; }, 600);
    }

    function handleMtaRoupaInit(key, arg1, arg2) {
        if (!key) return;

        // app.js fires 20+ calls on skin tone click; collapse them into a single customchar:tone event.
        if (key === 'torso1') {
            emitToneOnce(arg2);
            return;
        }

        if (isPolicePage) {
            var copPart = POLICE_MAP[key];
            if (copPart !== undefined) {
                var cStyle = toInt(arg1, 0);
                var cTex = toInt(arg2, 0);
                emitPart(copPart, cTex > 0 ? cStyle : 0, cTex, 0);
            }
            return;
        }

        var partId = NON_POLICE_MAP[key];
        if (partId === undefined) return;

        var v1 = toInt(arg1, 0);
        var v2 = toInt(arg2, 0);

        if (partId === PART.HAIR) {
            state.hairStyle = v1;
            state.hairColor = Math.min(9, Math.max(1, v2 || 1));
            emitPart(PART.HAIR, v1, v1 > 0 ? state.hairColor : 0, v1 > 0 ? state.hairColor : 0);
            return;
        }

        if (partId === PART.FACE) {
            state.face = v2 || 1;
            emitPart(PART.FACE, v1 || 1, state.face, 0);
            return;
        }

        if (partId === PART.BEARD || partId === PART.EYEBROW || partId === PART.MAKEUP) {
            emitPart(partId, v2 > 0 ? 1 : 0, v2, 0);
            return;
        }

        emitPart(partId, v2 > 0 ? (v1 || 1) : 0, v2, 0);
    }

    function showValidationNotice(message) {
        var toast = global.document.getElementById('ccValidationToast');
        if (!toast) return;
        toast.textContent = message;
        toast.classList.add('is-visible');
        if (toastTimer) global.clearTimeout(toastTimer);
        toastTimer = global.setTimeout(function () {
            toast.classList.remove('is-visible');
            toastTimer = null;
        }, 3200);
    }

    var lastTone = -1;

    function isGenderAllowed(targetFemale) {
        if (hasCef() && state.playerGender === 0 && currentPage === PAGE_CREATOR) return false;
        if (state.playerGender === 1 && targetFemale) return false;
        if (state.playerGender === 2 && !targetFemale) return false;
        return true;
    }

    function applyGenderButtonClasses(targetValue) {
        var btns = global.document.querySelectorAll('.changeGender');
        for (var i = 0; i < btns.length; i++) {
            var active = btns[i].getAttribute('data-value') === targetValue;
            btns[i].classList.toggle('isset', active);
            btns[i].classList.toggle('isnotset', !active);
        }
    }

    function syncGenderUi(skinId) {
        if (currentPage !== PAGE_CREATOR) return;
        var targetValue = (skinId === 9 || skinId === 272) ? '1' : '0';
        var btn = global.document.querySelector('.changeGender[data-value="' + targetValue + '"]');
        if (!btn) return;
        syncingGenderUi = true;
        try {
            btn.click();
        } finally {
            syncingGenderUi = false;
        }
        applyGenderButtonClasses(targetValue);
    }

    function emitToneOnce(tone) {
        var t = toInt(tone, 1);
        if (lastTone === t) return;
        lastTone = t;
        state.tone = t;
        Bridge.emit('customchar:tone', t);
    }

    function handleMtaEvent(name, a1, a2, a3) {
        switch (name) {
            case 'HG->changeGenderCreation': {
                var targetFemale = String(a1).toLowerCase() === 'mulher';
                if (!syncingGenderUi && !isGenderAllowed(targetFemale)) {
                    showValidationNotice(targetFemale
                        ? 'Karakter Wanita tidak sesuai dengan jenis kelamin karakter Anda (Laki-Laki).'
                        : 'Karakter Pria tidak sesuai dengan jenis kelamin karakter Anda (Perempuan).');
                    return;
                }
                var newSkin = targetFemale ? 9 : 7;
                state.skin = newSkin;
                lastEmitted = {};
                if (!syncingGenderUi) Bridge.emit('customchar:gender', newSkin);
                return;
            }
            case 'HG->setPlayerRoupaInit':
                handleMtaRoupaInit(String(a1), a2, a3);
                return;
            case 'HG->confirmCreationClient':
            case 'RK->confirmCreationCharacter':
            case 'HG->confirmBuyClothes':
                emitConfirmOnce();
                return;
            case 'HG->onPlayerOpenPoliceShop':
                if (String(a1 || '').toLowerCase() !== 'no') emitConfirmOnce();
                return;
            case 'HG->customOpenShopMenu':
            case 'HG->onPlayerOpenBarber':
            case 'HG->onPlayerOpenTatto':
                return;
            default:
                return;
        }
    }

    global.mta = {
        triggerEvent: handleMtaEvent
    };

    function dispatchLegacyShow(skin) {
        var normalizedSkin = (currentPage === PAGE_BARBER || currentPage === PAGE_TATTOO)
            ? ((skin === 9 || skin === 272) ? 9 : 7)
            : skin;
        var msg = { gen: normalizedSkin };
        if (currentPage === PAGE_CREATOR) msg.showVexCreator = true;
        else if (currentPage === PAGE_SHOP) msg.showShopClothes = true;
        else if (currentPage === PAGE_BARBER) {
            msg.showBarber = true;
            msg.head = state.face || 1;
        } else if (currentPage === PAGE_TATTOO) msg.showTatto = true;
        else if (currentPage === PAGE_POLICE) msg.showShopClothesPolice = true;
        global.postMessage(msg, '*');
    }

    function getShopNoun() {
        if (currentPage === PAGE_BARBER) return 'perawatan barbershop';
        if (currentPage === PAGE_TATTOO) return 'tato';
        return 'pakaian';
    }

    function updateShopTotalUi(total) {
        var amount = Math.max(0, toInt(total, 0));
        state.shopTotal = amount;
        var priceEl = global.document.getElementById('Prices');
        if (priceEl) priceEl.textContent = 'Total $' + amount;
        var confirmEl = global.document.getElementById('ccConfirmText');
        if (confirmEl) {
            var noun = getShopNoun();
            confirmEl.textContent = amount > 0
                ? 'Apakah Anda yakin ingin membeli ' + noun + ' ini seharga $' + amount + '?'
                : 'Tidak ada item berbayar baru. Simpan perubahan ' + noun + ' ($0)?';
        }
    }

    function updateCamCycleUi() {
        var label = global.document.getElementById('ccCamCycleLabel');
        if (!label) return;
        var modes = getActiveCamModes();
        var entry = modes[0];
        for (var i = 0; i < modes.length; i++) {
            if (modes[i].id === state.shopCamMode) {
                entry = modes[i];
                break;
            }
        }
        label.textContent = entry.label;
    }

    function setCameraMode(camMode) {
        var mode = toInt(camMode, 0);
        if (state.shopCamMode === mode) return;
        state.shopCamMode = mode;
        updateCamCycleUi();
        Bridge.emit('customchar:camera', mode);
    }

    function setRangeValue(selector, val) {
        var el = global.document.querySelector(selector);
        if (!el) return;
        var max = parseFloat(el.getAttribute('max'));
        var min = parseFloat(el.getAttribute('min'));
        var next = toInt(val, 0);
        if (Number.isFinite(min) && next < min) next = min;
        if (Number.isFinite(max) && next > max) next = max;
        el.value = String(next);
        var container = el.closest ? el.closest('.input') : null;
        var badge = container ? container.querySelector('.range-badge') : null;
        if (badge) badge.textContent = next + ' / ' + (el.getAttribute('max') || '');
    }

    function bindCameraCycleControl() {
        var btn = global.document.getElementById('ccCamCycleBtn');
        if (!btn) return;
        btn.addEventListener('click', function () {
            var modes = getActiveCamModes();
            var curIdx = 0;
            for (var i = 0; i < modes.length; i++) {
                if (modes[i].id === state.shopCamMode) {
                    curIdx = i;
                    break;
                }
            }
            var next = modes[(curIdx + 1) % modes.length];
            state.shopCamMode = next.id;
            updateCamCycleUi();
            Bridge.emit('customchar:camera', next.id);
        });
        updateCamCycleUi();
    }

    function bindAutoPartCamera() {
        if (currentPage !== PAGE_TATTOO) return;
        global.document.addEventListener('click', function (ev) {
            var rangeBox = ev.target && ev.target.closest ? ev.target.closest('.type-range[data-cam]') : null;
            if (!rangeBox) return;
            var cam = rangeBox.getAttribute('data-cam');
            if (cam !== null && cam !== '') setCameraMode(cam);
        }, true);
        global.document.addEventListener('input', function (ev) {
            var target = ev.target;
            if (!target || target.tagName !== 'INPUT' || target.type !== 'range') return;
            var rangeBox = target.closest ? target.closest('.type-range[data-cam]') : null;
            if (!rangeBox) return;
            var cam = rangeBox.getAttribute('data-cam');
            if (cam !== null && cam !== '') setCameraMode(cam);
        }, true);
    }

    function bindBarberMakeupControl() {
        if (currentPage !== PAGE_BARBER) return;
        global.document.addEventListener('click', function (ev) {
            var btn = ev.target && ev.target.closest ? ev.target.closest('#Maquiagem-left-barber, #Maquiagem-right-barber') : null;
            if (!btn) return;
            global.setTimeout(function () {
                var input = global.document.querySelector('input.BarberMakeup');
                if (input) handleMtaRoupaInit('maquiagem', state.face || 1, toInt(input.value, 0));
            }, 0);
        });
    }

    function bindRotateControls() {
        var buttons = global.document.querySelectorAll('.rotate-btn[data-rotate]');
        for (var i = 0; i < buttons.length; i++) {
            buttons[i].addEventListener('click', function () {
                var delta = toInt(this.getAttribute('data-rotate'), 0);
                if (delta !== 0) Bridge.emit('customchar:rotate', delta);
            });
        }
    }

    // Intercept before jQuery/app.js mutates DOM gender panels and internal state.
    function bindGenderValidation() {
        global.document.addEventListener('click', function (ev) {
            if (syncingGenderUi) return;
            var target = ev.target && ev.target.closest ? ev.target.closest('.changeGender') : null;
            if (!target) return;

            var targetFemale = target.getAttribute('data-value') === '1';
            if (isGenderAllowed(targetFemale)) return;

            ev.preventDefault();
            ev.stopPropagation();
            if (typeof ev.stopImmediatePropagation === 'function') ev.stopImmediatePropagation();

            showValidationNotice(state.playerGender === 0
                ? 'Menunggu sinkronisasi data gender karakter dari server...'
                : (targetFemale
                    ? 'Karakter Wanita tidak sesuai dengan jenis kelamin karakter Anda (Laki-Laki).'
                    : 'Karakter Pria tidak sesuai dengan jenis kelamin karakter Anda (Perempuan).'));
        }, true);
    }

    // Fallback for older CEF builds where radio inputs only reliably dispatch change instead of input.
    function bindRadioControlFallback() {
        global.document.addEventListener('change', function (ev) {
            var target = ev.target;
            if (!target || target.tagName !== 'INPUT' || target.type !== 'radio') return;

            if (target.classList.contains('Rostos')) {
                var faceVal = toInt(target.value, 1);
                var faceSlider = global.document.querySelector('input.Faces');
                var faceStyle = faceSlider ? toInt(faceSlider.value, 1) : 1;
                var tone = Math.min(5, Math.max(1, Math.floor((faceVal - 1) / 5) + 1));
                state.face = faceVal;
                emitPart(PART.FACE, faceStyle, faceVal, 0);
                emitToneOnce(tone);
                return;
            }

            if (target.classList.contains('CabeloCor')) {
                var hairColor = toInt(target.value, 1);
                var hairSlider = global.document.querySelector('input.hair');
                var hairStyle = hairSlider ? toInt(hairSlider.value, state.hairStyle) : state.hairStyle;
                state.hairStyle = hairStyle;
                state.hairColor = hairColor;
                if (hairStyle > 0) {
                    emitPart(PART.HAIR, hairStyle, hairColor, hairColor);
                } else {
                    showValidationNotice('Pilih gaya rambut terlebih dahulu (1 - 6) sebelum mengganti warna rambut.');
                }
            }
        });
    }

    // Legacy minified scripts only trigger events on arrow clicks, not direct range drags.
    function bindRangeDragFix() {
        var timers = {};
        global.document.addEventListener('input', function (ev) {
            var target = ev.target;
            if (!target || target.tagName !== 'INPUT' || target.type !== 'range') return;
            var container = target.parentElement;
            if (!container) return;
            var rightArrow = container.querySelector('a.arrow-right');
            if (!rightArrow || !rightArrow.id) return;

            var key = rightArrow.id;
            if (timers[key]) global.clearTimeout(timers[key]);
            timers[key] = global.setTimeout(function () {
                delete timers[key];
                var cur = parseFloat(target.value);
                var min = parseFloat(target.min);
                var max = parseFloat(target.max);
                if (!Number.isFinite(cur)) return;
                if (Number.isFinite(min) && cur < min) target.value = String(min);
                if (Number.isFinite(max) && cur > max) target.value = String(max);

                if (global.jQuery) {
                    var badge = global.jQuery(target).closest('.input').find('.range-badge');
                    if (badge.length) badge.text(target.value + ' / ' + (target.max || ''));
                }

                // Trigger matching handler by briefly adjusting and restoring isn't needed if we map key directly.
                var base = key.replace(/-right(-barber|-tatto)?$/, '');
                var val = toInt(target.value, 0);
                if (currentPage === PAGE_CREATOR || currentPage === PAGE_BARBER) {
                    if (base === 'cabelo') handleMtaRoupaInit('cabelo', val, state.hairColor);
                    else if (base === 'Rosto') handleMtaRoupaInit('rosto', val, state.face);
                    else if (base === 'sobrancelhas') handleMtaRoupaInit('sobrancelha', state.face, val);
                    else if (base === 'barba') handleMtaRoupaInit('barba', state.face, val);
                    else if (base === 'Maquiagem') handleMtaRoupaInit('maquiagem', state.face, val);
                    else if (base === 'RegataInicial') handleMtaRoupaInit('camisa', state.skin === 9 ? 2 : 1, val);
                    else if (base === 'BermudaInicial') handleMtaRoupaInit('calca', state.skin === 9 ? 6 : 5, val);
                } else if (currentPage === PAGE_TATTOO) {
                    if (base.indexOf('pernae') === 0) handleMtaRoupaInit('tatto_pernae1', 1, val);
                    else if (base.indexOf('pernad') === 0) handleMtaRoupaInit('tatto_pernad1', 1, val);
                    else if (base.indexOf('bracoe') === 0) handleMtaRoupaInit('tatto_bracoe', 1, val);
                    else if (base.indexOf('bracod') === 0) handleMtaRoupaInit('tatto_bracod', 1, val);
                    else if (base.indexOf('costas') === 0) handleMtaRoupaInit('tatto_costas1', 1, val);
                    else if (base.indexOf('peito') === 0) handleMtaRoupaInit('tatto_corpo1', 1, val);
                } else {
                    var m = base.match(/^(Camiseta|Camisetaf|Calca|Calcaf|Sapatos|Sapatof|Camisa|Bota|Colete|Chapeu|Cinto|Brinco|brincof|relogio|relogiof|mascara|mascaraf|oculos)(\d*)(M|F)?$/);
                    if (m) {
                        var prefix = m[1].toLowerCase();
                        var idx = toInt(m[2], 1);
                        var k = '';
                        if (prefix.indexOf('camis') === 0) k = 'camisa';
                        else if (prefix.indexOf('calca') === 0) k = 'calca';
                        else if (prefix.indexOf('sapato') === 0 || prefix === 'bota') k = 'sapato';
                        else if (prefix === 'colete') k = 'colete';
                        else if (prefix === 'chapeu') k = 'chapeu';
                        else if (prefix === 'cinto') k = 'cinto';
                        else if (prefix.indexOf('brinco') === 0) k = 'brinco';
                        else if (prefix.indexOf('relogio') === 0) k = 'relogio';
                        else if (prefix.indexOf('mascara') === 0) k = 'mascara';
                        else if (prefix === 'oculos') k = 'oculos';
                        if (k) handleMtaRoupaInit(k, idx, val);
                    } else if (base === 'Mochila' || base === 'Mochilaf') {
                        handleMtaRoupaInit('mochila', 1, val);
                    } else if (base === 'hat') {
                        handleMtaRoupaInit('chapeu', 1, val);
                    } else if (base === 'corrente') {
                        handleMtaRoupaInit('corrente', 1, val);
                    } else if (base === 'colete') {
                        handleMtaRoupaInit('colete', 1, val);
                    }
                }
            }, 70);
        });
    }

    function bindKeyboardShortcuts() {
        global.document.addEventListener('keydown', function (ev) {
            var tag = (ev.target && ev.target.tagName) ? ev.target.tagName.toLowerCase() : '';
            if (tag === 'input' || tag === 'textarea') return;
            var k = (ev.key || '').toLowerCase();
            if (k === 'w' || k === 'a') {
                Bridge.emit('customchar:rotate', -45);
            } else if (k === 's' || k === 'd') {
                Bridge.emit('customchar:rotate', 45);
            } else if (k === 'escape' && state.mode !== 1) {
                Bridge.emit('customchar:cancel');
            }
        });
    }

    Bridge.on('customchar:init', function (pageId, skinId, tone, face, hairStyle, hairColorIdx, board, camFace, playerGender, mode) {
        if (skinId !== undefined && skinId !== null) {
            var parsedSkin = toInt(skinId, 0);
            if (parsedSkin > 0) state.skin = parsedSkin;
        }
        if (tone !== undefined && tone !== null) {
            var parsedTone = toInt(tone, 0);
            if (parsedTone > 0) state.tone = parsedTone;
        }
        if (face !== undefined && face !== null) {
            var parsedFace = toInt(face, 0);
            if (parsedFace > 0) state.face = parsedFace;
        }
        if (hairStyle !== undefined && hairStyle !== null) state.hairStyle = toInt(hairStyle, state.hairStyle);
        if (hairColorIdx !== undefined && hairColorIdx !== null) state.hairColor = toInt(hairColorIdx, state.hairColor);
        if (board !== undefined && board !== null) state.board = toInt(board, 0) !== 0;
        if (camFace !== undefined && camFace !== null) state.camFace = toInt(camFace, 0) !== 0;
        if (playerGender !== undefined && playerGender !== null) state.playerGender = toInt(playerGender, state.playerGender);
        if (mode !== undefined && mode !== null) state.mode = toInt(mode, state.mode);

        lastEmitted = {};
        lastTone = -1;
        state.shopCamMode = 0;
        updateCamCycleUi();
        if (currentPage === PAGE_SHOP || currentPage === PAGE_BARBER || currentPage === PAGE_TATTOO) updateShopTotalUi(0);
        dispatchLegacyShow(state.skin);
        syncGenderUi(state.skin);
    });

    Bridge.on('customchar:barberState', function (hairStyle, hairColorIdx, eyebrowTex, beardTex, makeupTex) {
        if (currentPage !== PAGE_BARBER) return;
        var hStyle = toInt(hairStyle, 0);
        var hColor = Math.min(9, Math.max(1, toInt(hairColorIdx, 1)));
        state.hairStyle = hStyle;
        state.hairColor = hColor;
        setRangeValue('input.hair', hStyle);
        var colorRadio = global.document.querySelector('input.CabeloCor[value="' + hColor + '"]');
        if (colorRadio) colorRadio.checked = true;
        setRangeValue('input.Sobrancelhas', toInt(eyebrowTex, 0));
        setRangeValue('input.barba', toInt(beardTex, 0));
        setRangeValue('input.BarberMakeup', toInt(makeupTex, 0));
        lastEmitted = {};
    });

    Bridge.on('customchar:tattooState', function (armL, armR, legL, legR, torsoFront, torsoBack) {
        if (currentPage !== PAGE_TATTOO) return;
        var fem = (state.skin === 9 || state.skin === 272);
        var suffix = fem ? 'F' : 'M';
        setRangeValue('input.TattoBracoEsquerdo' + suffix, toInt(armL, 0));
        setRangeValue('input.TattoBracoDireito' + suffix, toInt(armR, 0));
        setRangeValue('input.TattoPernaEsquerda' + suffix, toInt(legL, 0));
        setRangeValue('input.TattoPernaDireita' + suffix, toInt(legR, 0));
        setRangeValue('input.TattoPeito' + suffix, toInt(torsoFront, 0));
        setRangeValue('input.TattoCostas' + suffix, toInt(torsoBack, 0));
        lastEmitted = {};
    });

    Bridge.on('customchar:shopTotal', function (total) {
        updateShopTotalUi(total);
    });

    function bindInputFocusWorkaround() {
        var lastFocused = null;
        function isTextControl(target) {
            if (!target) return false;
            var tag = target.tagName;
            return tag === 'INPUT' || tag === 'TEXTAREA' || !!target.isContentEditable;
        }
        function notify(focused) {
            if (focused === lastFocused || !hasCef()) return;
            lastFocused = focused;
            try {
                global.cef.emit('omp:cef:internal:inputFocusChanged', !!focused);
            } catch (err) {
                if (global.console) global.console.error('[CustomCharBridge] inputFocusChanged error:', err);
            }
        }
        global.document.addEventListener('focusin', function (e) { notify(isTextControl(e.target)); }, true);
        global.document.addEventListener('focusout', function () { notify(false); }, true);
        global.document.addEventListener('mousedown', function (e) { notify(isTextControl(e.target)); }, true);
    }

    function initRuntime() {
        bindRotateControls();
        bindCameraCycleControl();
        bindAutoPartCamera();
        bindBarberMakeupControl();
        bindGenderValidation();
        bindRadioControlFallback();
        bindRangeDragFix();
        bindKeyboardShortcuts();
        bindInputFocusWorkaround();

        var isStandalone = global.location && (global.location.protocol === 'file:' || global.location.search.indexOf('preview=1') !== -1);
        var tries = 20;
        function check() {
            if (hasCef()) {
                Bridge.syncCefListeners();
                Bridge.emit('customchar:ready');
                return;
            }
            if (!isStandalone && tries > 0) {
                tries--;
                global.setTimeout(check, 100);
                return;
            }
            if (global.location.search.indexOf('preview=1') === -1) {
                dispatchLegacyShow(state.skin);
            }
        }
        check();
    }

    global.CustomCharSetCamera = setCameraMode;
    global.KuylandBridge = Bridge;
    if (global.document.readyState === 'loading') {
        global.document.addEventListener('DOMContentLoaded', initRuntime);
    } else {
        initRuntime();
    }
})(window);
