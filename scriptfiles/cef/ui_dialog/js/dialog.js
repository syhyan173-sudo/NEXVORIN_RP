(function () {
    'use strict';

    var Bridge = {
        available: function () {
            return !!(window.cef && typeof window.cef.emit === 'function');
        },
        emit: function () {
            try {
                var args = Array.prototype.slice.call(arguments);
                if (Bridge.available()) window.cef.emit.apply(window.cef, args);
            } catch (e) { }
        },
        on: function (name, fn) {
            try {
                if (window.cef && typeof window.cef.on === 'function') window.cef.on(name, fn);
            } catch (e) { }
        }
    };

    var STYLE_MSGBOX = 0, STYLE_INPUT = 1, STYLE_LIST = 2, STYLE_PASSWORD = 3,
        STYLE_TABLIST = 4, STYLE_TABLIST_HEADERS = 5;
    var KIND_TITLE = 0, KIND_BODY = 1, KIND_BTN1 = 2, KIND_BTN2 = 3, KIND_HEAD = 4, KIND_ROW = 5;
    var INPUT_BYTES = 128;

    function $(id) { return document.getElementById(id); }

    var dom = {
        wrap: $('dlg'),
        card: $('dlgCard'),
        title: $('dlgTitle'),
        body: $('dlgBody'),
        head: $('dlgHead'),
        list: $('dlgList'),
        inputWrap: $('dlgInputWrap'),
        input: $('dlgInput'),
        btn1: $('dlgBtn1'),
        btn2: $('dlgBtn2')
    };
    dom.foot = dom.btn1.parentNode;

    var cur = null;
    var selected = -1;

    function fit() {
        var h = window.innerHeight || 1080;
        var u = h / 1080;
        if (u < 0.7) u = 0.7;
        if (u > 1.6) u = 1.6;
        document.documentElement.style.fontSize = (16 * u).toFixed(2) + 'px';
    }

    function bytesFromCells(cells) {
        var s = '';
        for (var c = 0; c < cells.length; c++) {
            var v = (cells[c] | 0);
            for (var b = 0; b < 4; b++) {
                var code = (v >>> (b * 8)) & 0xFF;
                if (code) s += String.fromCharCode(code);
            }
        }
        return s;
    }

    function utf8(bin) {
        try { return decodeURIComponent(escape(bin)); } catch (e) { return bin; }
    }

    function getText(kind, idx) {
        var parts = cur && cur.texts[kind + ':' + idx];
        if (!parts) return '';
        var s = '';
        for (var i = 0; i < parts.length; i++) if (parts[i]) s += parts[i];
        return utf8(s);
    }

    function plain(s) {
        return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;')
                .replace(/"/g, '&quot;').replace(/\n/g, '<br>');
    }

    function colorize(s) {
        var re = /\{([0-9A-Fa-f]{6})\}/g, out = '', last = 0, open = false, m;
        while ((m = re.exec(s)) !== null) {
            out += plain(s.slice(last, m.index));
            if (open) out += '</span>';
            out += '<span style="color:#' + m[1] + '">';
            open = true;
            last = re.lastIndex;
        }
        out += plain(s.slice(last));
        if (open) out += '</span>';
        return out;
    }

    function stripColors(s) {
        return s.replace(/\{[0-9A-Fa-f]{6}\}/g, '');
    }

    function isListStyle(style) {
        return style === STYLE_LIST || style === STYLE_TABLIST || style === STYLE_TABLIST_HEADERS;
    }
    function isInputStyle(style) {
        return style === STYLE_INPUT || style === STYLE_PASSWORD;
    }

    function setSelected(i) {
        var els = dom.list.children;
        if (selected >= 0 && selected < els.length) els[selected].setAttribute('aria-selected', 'false');
        selected = i;
        if (i >= 0 && i < els.length) {
            els[i].setAttribute('aria-selected', 'true');
            if (els[i].scrollIntoView) els[i].scrollIntoView({ block: 'nearest' });
        }
    }

    function move(step) {
        var n = dom.list.children.length;
        if (!n) return;
        var next = selected < 0 ? 0 : selected + step;
        if (next < 0) next = 0;
        if (next > n - 1) next = n - 1;
        setSelected(next);
    }

    function render() {
        var style = cur.style;
        var listy = isListStyle(style);
        var table = style === STYLE_TABLIST || style === STYLE_TABLIST_HEADERS;
        var inputy = isInputStyle(style);

        dom.title.innerHTML = colorize(getText(KIND_TITLE, 0)) || 'Informasi';

        var bodyText = getText(KIND_BODY, 0);
        dom.body.innerHTML = colorize(bodyText);
        dom.body.hidden = listy || bodyText === '';

        dom.inputWrap.hidden = !inputy;
        if (inputy) {
            dom.input.type = style === STYLE_PASSWORD ? 'password' : 'text';
            dom.input.value = '';
        }

        dom.list.innerHTML = '';
        dom.head.innerHTML = '';
        dom.head.hidden = true;
        dom.list.hidden = !listy;
        selected = -1;

        if (listy) {
            var cols = 1, r, i, j, cells, text, row, el;
            var rowsText = [];
            for (i = 0; i < cur.rows; i++) {
                text = getText(KIND_ROW, i);
                rowsText.push(text);
                if (table) {
                    cells = text.split('\t');
                    if (cells.length > cols) cols = cells.length;
                }
            }

            if (style === STYLE_TABLIST_HEADERS) {
                var headCells = getText(KIND_HEAD, 0).split('\t');
                if (headCells.length > cols) cols = headCells.length;
                for (j = 0; j < headCells.length; j++) {
                    el = document.createElement('div');
                    el.className = 'dlg-cell';
                    el.innerHTML = colorize(headCells[j]);
                    dom.head.appendChild(el);
                }
                dom.head.hidden = false;
            }

            var colVar = 'repeat(' + cols + ', minmax(0, 1fr))';
            dom.list.style.setProperty('--cols', colVar);
            dom.head.style.setProperty('--cols', colVar);

            for (r = 0; r < rowsText.length; r++) {
                row = document.createElement('div');
                row.className = 'dlg-row' + (table ? ' is-table' : '');
                row.setAttribute('role', 'option');
                row.setAttribute('aria-selected', 'false');
                row.setAttribute('data-i', String(r));
                if (table) {
                    cells = rowsText[r].split('\t');
                    for (j = 0; j < cols; j++) {
                        el = document.createElement('div');
                        el.className = 'dlg-cell';
                        el.innerHTML = colorize(cells[j] || '');
                        row.appendChild(el);
                    }
                } else {
                    row.innerHTML = colorize(rowsText[r]);
                }
                dom.list.appendChild(row);
            }
            if (rowsText.length) setSelected(0);
        }

        var b1 = stripColors(getText(KIND_BTN1, 0)) || 'OK';
        var b2 = stripColors(getText(KIND_BTN2, 0));
        dom.btn1.textContent = b1;
        dom.btn2.textContent = b2;
        dom.btn2.hidden = b2 === '';
        dom.foot.className = 'dlg-foot' + (b2 === '' ? ' single' : '');

        dom.wrap.classList.add('open');
        dom.wrap.setAttribute('aria-hidden', 'false');

        if (inputy) {
            setTimeout(function () { dom.input.focus(); }, 30);
        } else {
            dom.btn1.focus();
        }
    }

    function hideLocal() {
        dom.wrap.classList.remove('open');
        dom.wrap.setAttribute('aria-hidden', 'true');
        cur = null;
        selected = -1;
    }

    function shake() {
        dom.card.classList.remove('shake');
        void dom.card.offsetWidth;
        dom.card.classList.add('shake');
    }

    function sendInput() {
        var bin = '';
        try { bin = unescape(encodeURIComponent(dom.input.value || '')); } catch (e) { bin = ''; }
        if (bin.length > INPUT_BYTES) bin = bin.substr(0, INPUT_BYTES);

        for (var p = 0; p < 4; p++) {
            var args = ['dlg:input', p];
            for (var c = 0; c < 8; c++) {
                var v = 0;
                for (var b = 0; b < 4; b++) {
                    var at = p * 32 + c * 4 + b;
                    var code = at < bin.length ? (bin.charCodeAt(at) & 0xFF) : 0;
                    v |= code << (b * 8);
                }
                args.push(v);
            }
            Bridge.emit.apply(Bridge, args);
        }
    }

    function isListNow() { return cur && isListStyle(cur.style); }

    function confirm() {
        if (!cur) return;
        if (isListNow() && cur.rows > 0 && selected < 0) { shake(); return; }
        if (isInputStyle(cur.style)) sendInput();
        var idx = isListNow() ? selected : -1;
        Bridge.emit('dlg:ok', idx);
        hideLocal();
    }

    function cancel() {
        if (!cur) return;
        Bridge.emit('dlg:cancel');
        hideLocal();
    }

    Bridge.on('dlg:open', function (style, rows) {
        cur = { style: style | 0, rows: rows | 0, texts: {} };
        selected = -1;
    });

    Bridge.on('dlg:text', function (kind, idx, part, c0, c1, c2, c3, c4, c5, c6, c7) {
        if (!cur) return;
        var key = (kind | 0) + ':' + (idx | 0);
        var arr = cur.texts[key] || (cur.texts[key] = []);
        arr[part | 0] = bytesFromCells([c0, c1, c2, c3, c4, c5, c6, c7]);
    });

    Bridge.on('dlg:show', function () { if (cur) render(); });
    Bridge.on('dlg:hide', function () { hideLocal(); });

    dom.btn1.addEventListener('click', confirm);
    dom.btn2.addEventListener('click', cancel);

    dom.list.addEventListener('click', function (e) {
        var el = e.target;
        while (el && el !== dom.list && !(el.className && String(el.className).indexOf('dlg-row') !== -1)) {
            el = el.parentNode;
        }
        if (el && el !== dom.list) setSelected(parseInt(el.getAttribute('data-i'), 10));
    });
    dom.list.addEventListener('dblclick', function () { confirm(); });

    document.addEventListener('keydown', function (e) {
        if (!cur || !dom.wrap.classList.contains('open')) return;
        var k = e.key;
        if (k === 'Escape' || k === 'Esc' || e.keyCode === 27) {
            e.preventDefault(); cancel();
        } else if (k === 'Enter' || e.keyCode === 13) {
            e.preventDefault(); confirm();
        } else if (isListNow() && (k === 'ArrowDown' || k === 'Down' || e.keyCode === 40)) {
            e.preventDefault(); move(1);
        } else if (isListNow() && (k === 'ArrowUp' || k === 'Up' || e.keyCode === 38)) {
            e.preventDefault(); move(-1);
        }
    });

    window.addEventListener('resize', fit);
    fit();
    Bridge.emit('dlg:ready');
})();
