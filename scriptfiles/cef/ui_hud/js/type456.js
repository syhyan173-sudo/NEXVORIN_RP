(function () {
    'use strict';

    var ITEMS = [
        { key: 'health', color: '#EE4B3E', bg: '#2B1312', tint: '#ffb4ae' },
        { key: 'armor',  color: '#748BE8', bg: '#161B2E', tint: '#cbd8ff' },
        { key: 'hunger', color: '#E3943B', bg: '#2B1E11', tint: '#ffd49a' },
        { key: 'thirst', color: '#0D8CE8', bg: '#0C1E2E', tint: '#a6dcff' },
        { key: 'stress', color: '#9F52D6', bg: '#21132B', tint: '#e6c4ff' },
        { key: 'mic',    color: '#EAEAEA', bg: '#222428', tint: '#f6f6f8' }
    ];

    var HEX_R = 33.8, HEX_CX = 40, HEX_CY = 40, GAP = 4.3, TRACK = '#2B2E33';
    var HEX_INNER = '40,12.5 63.8,26.25 63.8,53.75 40,67.5 16.2,53.75 16.2,26.25';

    var vals = {};
    var curMode = 0;

    function $(id) { return document.getElementById(id); }

    function clamp(v) {
        v = Number(v) || 0;
        return v < 0 ? 0 : (v > 100 ? 100 : Math.round(v));
    }

    var T56_ICON = {
        health: "M12 20.6C11.6 20.6 11.2 20.4 10.9 20.1C6.2 15.9 3 12.9 3 9.1C3 6.1 5.3 3.9 8.2 3.9C9.9 3.9 11.4 4.7 12 6C12.6 4.7 14.1 3.9 15.8 3.9C18.7 3.9 21 6.1 21 9.1C21 12.9 17.8 15.9 13.1 20.1C12.8 20.4 12.4 20.6 12 20.6Z",
        armor: "M12 2.6C11.7 2.6 11.4 2.7 11.1 2.8L4.9 5.3C4.2 5.6 3.8 6.2 3.8 7V11.3C3.8 16.4 7.3 20.8 11.6 21.8C11.9 21.9 12.1 21.9 12.4 21.8C16.7 20.8 20.2 16.4 20.2 11.3V7C20.2 6.2 19.8 5.6 19.1 5.3L12.9 2.8C12.6 2.7 12.3 2.6 12 2.6Z",
        hunger: "M4.2 10.6C4.2 7.1 7.6 4.6 12 4.6C16.4 4.6 19.8 7.1 19.8 10.6C19.8 11.1 19.4 11.5 18.9 11.5H5.1C4.6 11.5 4.2 11.1 4.2 10.6ZM3.2 13.2C3.2 12.7 3.6 12.3 4.1 12.3H19.9C20.4 12.3 20.8 12.7 20.8 13.2C20.8 13.7 20.4 14.1 19.9 14.1H4.1C3.6 14.1 3.2 13.7 3.2 13.2ZM4.4 15.8C4.4 15.3 4.8 14.9 5.3 14.9H18.7C19.2 14.9 19.6 15.3 19.6 15.8V16.6C19.6 18.2 18.3 19.4 16.7 19.4H7.3C5.7 19.4 4.4 18.2 4.4 16.6V15.8Z",
        thirst: "M12 3.2C11.6 3.2 11.3 3.4 11.1 3.7C8.4 7.3 5.6 11.1 5.6 14.7C5.6 18.3 8.5 21 12 21C15.5 21 18.4 18.3 18.4 14.7C18.4 11.1 15.6 7.3 12.9 3.7C12.7 3.4 12.4 3.2 12 3.2Z",
        stress: "M9.6 4.5C7.9 4.5 6.6 5.7 6.5 7.3C5.1 7.8 4.2 9.1 4.2 10.6C4.2 11.6 4.6 12.5 5.2 13.1C4.8 13.7 4.6 14.4 4.6 15.2C4.6 17.3 6.3 19 8.4 19H9.8C10.5 19 11.1 18.4 11.1 17.7V6C11.1 5.2 10.4 4.5 9.6 4.5ZM9.3 9.5H7.8C7.4 9.5 7.1 9.2 7.1 8.8C7.1 8.4 7.4 8.1 7.8 8.1H9.3V9.5ZM9.3 14.8H7.5C7.1 14.8 6.8 14.5 6.8 14.1C6.8 13.7 7.1 13.4 7.5 13.4H9.3V14.8ZM14.4 4.5C13.6 4.5 12.9 5.2 12.9 6V17.7C12.9 18.4 13.5 19 14.2 19H15.6C17.7 19 19.4 17.3 19.4 15.2C19.4 14.4 19.2 13.7 18.8 13.1C19.4 12.5 19.8 11.6 19.8 10.6C19.8 9.1 18.9 7.8 17.5 7.3C17.4 5.7 16.1 4.5 14.4 4.5ZM16.2 9.5H14.7V8.1H16.2C16.6 8.1 16.9 8.4 16.9 8.8C16.9 9.2 16.6 9.5 16.2 9.5ZM16.5 14.8H14.7V13.4H16.5C16.9 13.4 17.2 13.7 17.2 14.1C17.2 14.5 16.9 14.8 16.5 14.8Z",
        mic: "M12 3.5C10.1 3.5 8.6 5 8.6 6.9V11.8C8.6 13.7 10.1 15.2 12 15.2C13.9 15.2 15.4 13.7 15.4 11.8V6.9C15.4 5 13.9 3.5 12 3.5ZM6.5 11.2C6.5 10.7 6.1 10.3 5.6 10.3C5.1 10.3 4.7 10.7 4.7 11.2C4.7 14.9 7.5 18 11.1 18.4V20.2H8.8C8.3 20.2 7.9 20.6 7.9 21.1C7.9 21.6 8.3 22 8.8 22H15.2C15.7 22 16.1 21.6 16.1 21.1C16.1 20.6 15.7 20.2 15.2 20.2H12.9V18.4C16.5 18 19.3 14.9 19.3 11.2C19.3 10.7 18.9 10.3 18.4 10.3C17.9 10.3 17.5 10.7 17.5 11.2C17.5 14.2 15 16.7 12 16.7C9 16.7 6.5 14.2 6.5 11.2Z"
    };

    var T6_DEFS = "<svg width=\"0\" height=\"0\" style=\"position:absolute;pointer-events:none;\"><defs><linearGradient id=\"t6-grad-health\" x1=\"0%\" y1=\"100%\" x2=\"100%\" y2=\"0%\"><stop offset=\"0%\" stop-color=\"#ff654c\" /><stop offset=\"100%\" stop-color=\"#ffb19e\" /></linearGradient><linearGradient id=\"t6-grad-armor\" x1=\"0%\" y1=\"100%\" x2=\"100%\" y2=\"0%\"><stop offset=\"0%\" stop-color=\"#6d92ff\" /><stop offset=\"100%\" stop-color=\"#c4d3ff\" /></linearGradient><linearGradient id=\"t6-grad-hunger\" x1=\"0%\" y1=\"100%\" x2=\"100%\" y2=\"0%\"><stop offset=\"0%\" stop-color=\"#f79e3b\" /><stop offset=\"100%\" stop-color=\"#ffdb9e\" /></linearGradient><linearGradient id=\"t6-grad-thirst\" x1=\"0%\" y1=\"100%\" x2=\"100%\" y2=\"0%\"><stop offset=\"0%\" stop-color=\"#1ca4ff\" /><stop offset=\"100%\" stop-color=\"#96dcff\" /></linearGradient><linearGradient id=\"t6-grad-stress\" x1=\"0%\" y1=\"100%\" x2=\"100%\" y2=\"0%\"><stop offset=\"0%\" stop-color=\"#a855f7\" /><stop offset=\"100%\" stop-color=\"#e3c4ff\" /></linearGradient></defs></svg>";

    var FA4 = {"health": {"vb": "0 0 512 512", "d": "M47.6 300.4L228.3 469.1c7.5 7 17.4 10.9 27.7 10.9s20.2-3.9 27.7-10.9L464.4 300.4c30.4-28.3 47.6-68 47.6-109.5v-5.8c0-69.9-50.5-129.5-119.4-141C347 36.5 300.6 51.4 268 84L256 96 244 84c-32.6-32.6-79-47.5-124.6-39.9C50.5 55.6 0 115.2 0 185.1v5.8c0 41.5 17.2 81.2 47.6 109.5z"}, "armor": {"vb": "0 0 512 512", "d": "M256 0c4.6 0 9.2 1 13.4 2.9L457.7 82.8c22 9.3 38.4 31 38.3 57.2c-.5 99.2-41.3 280.7-213.6 363.2c-16.7 8-36.1 8-52.8 0C57.3 420.7 16.5 239.2 16 140c-.1-26.2 16.3-47.9 38.3-57.2L242.7 2.9C246.8 1 251.4 0 256 0z"}, "hunger": {"vb": "0 0 512 512", "d": "M61.1 224C45 224 32 211 32 194.9c0-1.9 .2-3.7 .6-5.6C37.9 168.3 78.8 32 256 32s218.1 136.3 223.4 157.3c.5 1.9 .6 3.7 .6 5.6c0 16.1-13 29.1-29.1 29.1H61.1zM144 128a16 16 0 1 0 -32 0 16 16 0 1 0 32 0zm240 16a16 16 0 1 0 0-32 16 16 0 1 0 0 32zM272 96a16 16 0 1 0 -32 0 16 16 0 1 0 32 0zM16 304c0-26.5 21.5-48 48-48H448c26.5 0 48 21.5 48 48s-21.5 48-48 48H64c-26.5 0-48-21.5-48-48zm16 96c0-8.8 7.2-16 16-16H464c8.8 0 16 7.2 16 16v16c0 35.3-28.7 64-64 64H96c-35.3 0-64-28.7-64-64V400z"}, "thirst": {"vb": "0 0 384 512", "d": "M192 512C86 512 0 426 0 320C0 228.8 130.2 57.7 166.6 11.7C172.6 4.2 181.5 0 191.1 0h1.8c9.6 0 18.5 4.2 24.5 11.7C253.8 57.7 384 228.8 384 320c0 106-86 192-192 192zM96 336c0-8.8-7.2-16-16-16s-16 7.2-16 16c0 61.9 50.1 112 112 112c8.8 0 16-7.2 16-16s-7.2-16-16-16c-44.2 0-80-35.8-80-80z"}, "stress": {"vb": "0 0 512 512", "d": "M184 0c30.9 0 56 25.1 56 56V456c0 30.9-25.1 56-56 56c-28.9 0-52.7-21.9-55.7-50.1c-5.2 1.4-10.7 2.1-16.3 2.1c-35.3 0-64-28.7-64-64c0-7.4 1.3-14.6 3.6-21.2C21.4 367.4 0 338.2 0 304c0-31.9 18.7-59.5 45.8-72.3C37.1 220.8 32 207 32 192c0-30.7 21.6-56.3 50.4-62.6C80.8 123.9 80 118 80 112c0-29.9 20.6-55.1 48.3-62.1C131.3 21.9 155.1 0 184 0zM328 0c28.9 0 52.6 21.9 55.7 49.9c27.8 7 48.3 32.1 48.3 62.1c0 6-.8 11.9-2.4 17.4c28.8 6.2 50.4 31.9 50.4 62.6c0 15-5.1 28.8-13.8 39.7C493.3 244.5 512 272.1 512 304c0 34.2-21.4 63.4-51.6 74.8c2.3 6.6 3.6 13.8 3.6 21.2c0 35.3-28.7 64-64 64c-5.6 0-11.1-.7-16.3-2.1c-3 28.2-26.8 50.1-55.7 50.1c-30.9 0-56-25.1-56-56V56c0-30.9 25.1-56 56-56z"}, "mic": {"vb": "0 0 384 512", "d": "M192 0C139 0 96 43 96 96V256c0 53 43 96 96 96s96-43 96-96V96c0-53-43-96-96-96zM64 216c0-13.3-10.7-24-24-24s-24 10.7-24 24v40c0 89.1 66.2 162.7 152 174.4V464H120c-13.3 0-24 10.7-24 24s10.7 24 24 24h72 72c13.3 0 24-10.7 24-24s-10.7-24-24-24H216V430.4c85.8-11.7 152-85.3 152-174.4V216c0-13.3-10.7-24-24-24s-24 10.7-24 24v40c0 70.7-57.3 128-128 128s-128-57.3-128-128V216z"}};

    function faIcon(key, color) {
        var f = FA4[key];
        if (!f) { return ''; }
        return '<svg class="fa-ic" viewBox="' + f.vb + '" style="color:' + color + '"><path fill="currentColor" d="' + f.d + '"/></svg>';
    }

    function micSvg() {
        return '<svg class="fa-ic" viewBox="0 0 24 24">' +
            '<defs><linearGradient id="micBodyG4" x1="0" y1="0" x2="1" y2="0">' +
            '<stop offset="0" stop-color="#8d939c"/><stop offset="0.45" stop-color="#f6f7f9"/><stop offset="1" stop-color="#7d838d"/>' +
            '</linearGradient></defs>' +
            '<rect x="8" y="2" width="8" height="12.5" rx="4" fill="url(#micBodyG4)"/>' +
            '<g stroke="#5b616b" stroke-width="0.45" opacity="0.55" stroke-linecap="round">' +
            '<line x1="8.9" y1="5.2" x2="15.1" y2="5.2"/><line x1="8.9" y1="7.2" x2="15.1" y2="7.2"/>' +
            '<line x1="8.9" y1="9.2" x2="15.1" y2="9.2"/><line x1="8.9" y1="11.2" x2="15.1" y2="11.2"/></g>' +
            '<rect x="9.1" y="2.9" width="1.1" height="7.6" rx="0.55" fill="#ffffff" opacity="0.7"/>' +
            '<path d="M5 11a7 7 0 0 0 14 0" fill="none" stroke="#b9bfc8" stroke-width="1.5" stroke-linecap="round"/>' +
            '<path d="M5 11a7 7 0 0 0 14 0" fill="none" stroke="#ffffff" stroke-width="0.5" opacity="0.5" transform="translate(0 -0.25)" stroke-linecap="round"/>' +
            '<line x1="12" y1="18" x2="12" y2="20.6" stroke="#b9bfc8" stroke-width="1.5" stroke-linecap="round"/>' +
            '<line x1="8" y1="21" x2="16" y2="21" stroke="#b9bfc8" stroke-width="1.7" stroke-linecap="round"/>' +
            '</svg>';
    }

    function hexSides() {
        var v = [], out = [], i, a, p1, p2, dx, dy, L, ux, uy, x1, y1, x2, y2;
        for (i = 0; i < 6; i++) {
            a = (-90 + i * 60) * Math.PI / 180;
            v.push({ x: HEX_CX + HEX_R * Math.cos(a), y: HEX_CY + HEX_R * Math.sin(a) });
        }
        for (i = 0; i < 6; i++) {
            p1 = v[i]; p2 = v[(i + 1) % 6];
            dx = p2.x - p1.x; dy = p2.y - p1.y; L = Math.hypot(dx, dy);
            ux = dx / L; uy = dy / L;
            x1 = p1.x + ux * GAP; y1 = p1.y + uy * GAP;
            x2 = p2.x - ux * GAP; y2 = p2.y - uy * GAP;
            out.push({
                x1: x1.toFixed(2), y1: y1.toFixed(2), x2: x2.toFixed(2), y2: y2.toFixed(2),
                len: Math.hypot(x2 - x1, y2 - y1).toFixed(2)
            });
        }
        return out;
    }

    function hex4Item(it) {
        var sides = hexSides(), svg = '', i, s;
        svg += '<svg class="hex-svg" viewBox="0 0 80 88">';
        svg += '<polygon points="' + HEX_INNER + '" fill="' + it.bg + '" stroke="' + it.bg + '" stroke-width="2.5" stroke-linejoin="round"/>';
        for (i = 0; i < 6; i++) {
            s = sides[i];
            svg += '<line x1="' + s.x1 + '" y1="' + s.y1 + '" x2="' + s.x2 + '" y2="' + s.y2 + '" stroke="' + TRACK + '" stroke-width="4.3" stroke-linecap="round"/>';
        }
        for (i = 0; i < 6; i++) {
            s = sides[i];
            svg += '<line class="hex-prog" data-k="' + it.key + '" data-i="' + i + '" x1="' + s.x1 + '" y1="' + s.y1 + '" x2="' + s.x2 + '" y2="' + s.y2 + '"' +
                ' stroke="' + it.color + '" stroke-width="4.3" stroke-linecap="round"' +
                ' stroke-dasharray="' + s.len + ' ' + s.len + '" stroke-dashoffset="' + s.len + '" style="opacity:0"/>';
        }
        svg += '</svg>';

        var tail = it.key === 'mic'
            ? '<div class="voice-dots" data-k="mic"><i></i><i></i><i></i></div>'
            : '<span class="hud-label" data-k="' + it.key + '">0%</span>';

        return '<div class="hud4-item"><div class="hex-box">' + svg + (it.key === 'mic' ? micSvg() : faIcon(it.key, it.color)) + '</div>' + tail + '</div>';
    }

    function t5Item(it) {
        var k = it.key, dt = k === 'mic' ? 'voice' : k;
        var center = k === 'mic'
            ? '<svg class="t5-center-mic" viewBox="0 0 24 24"><path d="' + T56_ICON.mic + '"/></svg>'
            : '<span class="t5-center-val" data-k="' + k + '">0</span>';
        var bottom = k === 'mic'
            ? ''
            : '<svg class="t5-bottom-icon" viewBox="0 0 24 24"><path d="' + T56_ICON[k] + '"/></svg>';
        return '<div class="t5-item" data-type="' + dt + '" id="t5-' + dt + '">' +
            '<div class="t5-arc-box">' +
            '<svg class="t5-arc-svg" viewBox="0 0 64 64">' +
            '<circle class="t5-arc-track" cx="32" cy="32" r="24" pathLength="100"/>' +
            '<circle class="t5-arc-fill" data-k="' + k + '" cx="32" cy="32" r="24" pathLength="100"/>' +
            '<circle class="t5-knob" data-k="' + k + '" cx="32" cy="8" r="3.4"/>' +
            '</svg>' + center + '</div>' + bottom + '</div>';
    }

    function t6Item(it) {
        var k = it.key, dt = k === 'mic' ? 'voice' : k;
        var val = k === 'mic' ? '' : '<span class="t6-val" data-k="' + k + '">0</span>';
        return '<div class="t6-item" data-type="' + dt + '" id="t6-' + dt + '">' +
            '<div class="t6-arc-box">' +
            '<svg class="t6-arc-svg" viewBox="0 0 64 64">' +
            '<circle class="t6-arc-track" cx="32" cy="32" r="24" pathLength="100"/>' +
            '<circle class="t6-arc-fill" data-k="' + k + '" cx="32" cy="32" r="24" pathLength="100"/>' +
            '</svg>' +
            '<svg class="t6-svg-icon" viewBox="0 0 24 24"><path d="' + T56_ICON[k] + '"/></svg>' +
            '</div>' + val + '</div>';
    }

    function buildItem(mode, it) {
        if (mode === 4) { return hex4Item(it); }
        return mode === 5 ? t5Item(it) : t6Item(it);
    }

    function paint(key) {
        var v = vals[key] || 0, k, segShare = 100 / 6, ratio, el, len, dots, i, range;

        if (curMode === 4) {
            for (k = 0; k < 6; k++) {
                ratio = v >= (k + 1) * segShare ? 1 : (v > k * segShare ? (v - k * segShare) / segShare : 0);
                el = document.querySelector('.hex-prog[data-k="' + key + '"][data-i="' + k + '"]');
                if (el) {
                    len = parseFloat(el.getAttribute('stroke-dasharray'));
                    el.style.strokeDashoffset = (len * (1 - ratio)).toFixed(2);
                    el.style.opacity = ratio <= 0.01 ? '0' : '1';
                }
            }
            if (key === 'mic') {
                range = v > 66 ? 3 : (v > 33 ? 2 : 1);
                dots = document.querySelectorAll('.voice-dots[data-k="mic"] i');
                for (i = 0; i < dots.length; i++) {
                    dots[i].style.background = i < range ? '#EAEAEA' : '#3A3D42';
                }
            } else {
                el = document.querySelector('.hud-label[data-k="' + key + '"]');
                if (el) { el.textContent = v + '%'; }
            }
            return;
        }

        if (curMode === 5) { paint5(key); } else { paint6(key); }
    }

    function isCritical(key, v) {
        if (key === 'health') { return v <= 25; }
        if (key === 'hunger' || key === 'thirst') { return v <= 20; }
        if (key === 'stress') { return v >= 80; }
        return false;
    }

    function paintState(dt, key, v) {
        var item = document.querySelector('.t' + curMode + '-item[data-type="' + dt + '"]');
        if (!item) { return; }
        item.classList.toggle('critical', isCritical(key, v));
        if (dt === 'voice') { item.classList.toggle('talking', v > 0); }
    }

    function paint5(key) {
        var v = vals[key] || 0, dt = key === 'mic' ? 'voice' : key, el;
        el = document.querySelector('.t5-arc-fill[data-k="' + key + '"]');
        if (el) { el.style.strokeDasharray = (v * 0.75).toFixed(2) + ' 100'; }
        el = document.querySelector('.t5-knob[data-k="' + key + '"]');
        if (el) { el.style.transform = 'rotate(' + (225 + 2.7 * v).toFixed(2) + 'deg)'; }
        el = document.querySelector('.t5-center-val[data-k="' + key + '"]');
        if (el) { el.textContent = String(v); }
        paintState(dt, key, v);
    }

    function paint6(key) {
        var v = vals[key] || 0, dt = key === 'mic' ? 'voice' : key, el;
        el = document.querySelector('.t6-arc-fill[data-k="' + key + '"]');
        if (el) { el.style.strokeDasharray = (key === 'mic' ? v : v * 0.75).toFixed(2) + ' 100'; }
        el = document.querySelector('.t6-val[data-k="' + key + '"]');
        if (el) { el.textContent = String(v); }
        paintState(dt, key, v);
    }

    function mode(m) {
        var box = $('hbe456'), pos = $('hbePos'), i, html = '', m2 = Number(m) || 0;
        if (m2 < 4 || m2 > 6) {
            curMode = 0;
            if (pos) { pos.classList.remove('t456'); }
            if (box) { box.innerHTML = ''; }
            return;
        }
        curMode = m2;
        if (pos) { pos.classList.add('t456'); }
        if (!box) { return; }

        for (i = 0; i < ITEMS.length; i++) { html += buildItem(m2, ITEMS[i]); }
        if (m2 === 4) { html = '<div class="row4">' + html + '</div>'; }
        if (m2 === 6) { html = T6_DEFS + html; }
        box.className = 'hbe456 t' + m2 + (box.classList.contains('is-on') ? ' is-on' : '');
        box.innerHTML = html;

        for (i = 0; i < ITEMS.length; i++) { paint(ITEMS[i].key); }
    }

    function vitals(health, armor, hunger, thirst, stress, mic) {
        vals.health = clamp(health);
        vals.armor = clamp(armor);
        vals.hunger = clamp(hunger);
        vals.thirst = clamp(thirst);
        vals.stress = clamp(stress);
        vals.mic = clamp(mic);
        for (var i = 0; i < ITEMS.length; i++) { paint(ITEMS[i].key); }
    }

    window.Type456 = { mode: mode, vitals: vitals };
})();
