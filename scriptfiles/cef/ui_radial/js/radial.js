(function () {
	'use strict';

	var OUT_MS = 260;
	var SWITCH_MS = 200;
	var PICK_MS = 160;
	var LIST_PAGE = 6;
	var LIST_LABEL_MAX = 36;

	var CX = 300;
	var CY = 300;
	var R_OUTER = 290;
	var R_INNER = 112;
	var LABEL_R = 200;
	var GAP_DEG = 6;
	var SVG_NS = 'http://www.w3.org/2000/svg';

	var MENUS = {
		main: {
			title: 'Menu',
			items: [
				{ label: 'HP',          icon: 'icons/hp.svg',        event: 'radial:hp' },
				{ label: 'Inventory',   icon: 'icons/inventory.svg', event: 'radial:inventory' },
				{ label: 'Kendaraan',   icon: 'icons/kendaraan.svg', event: 'radial:kendaraan', submenu: 'vehicle' },
				{ label: 'Fashion',     icon: 'icons/fashion.svg',   event: 'radial:fashion' },
				{ label: 'KTP/Lisensi', icon: 'icons/ktp.svg',       event: 'radial:ktp' },
				{ label: 'Dokumen',     icon: 'icons/dokumen.svg',   event: 'radial:dokumen' },
				{ label: 'Invoice',     icon: 'icons/invoice.svg',   event: 'radial:invoice' }
			]
		},
		vehicle: {
			title: 'Menu Vehicle',
			items: [
				{ label: 'Trunk',  icon: 'icons/trunk.svg',  event: 'radial:v_trunk' },
				{ label: 'Hood',   icon: 'icons/hood.svg',   event: 'radial:v_hood' },
				{ label: 'Light',  icon: 'icons/light.svg',  event: 'radial:v_lampu' },
				{ label: 'Bagasi', icon: 'icons/bagasi.svg', event: 'radial:v_bagasi' },
				{ label: 'Kunci',  icon: 'icons/kunci.svg',  event: 'radial:v_kunci' },
				{ label: 'Close',  icon: 'icons/back.svg',   event: 'radial:v_back', back: true }
			]
		}
	};

	var ICON_RULES = [
		[/SKCK/, 'icons/skck.svg'],
		[/SKWB/, 'icons/skwb.svg'],
		[/BPJS/, 'icons/bpjs.svg'],
		[/\bSKS\b/, 'icons/sks.svg'],
		[/\bKTA\b/, 'icons/kta.svg'],
		[/KTP/, 'icons/ktp.svg'],
		[/LISENSI|LICENSE/, 'icons/license.svg'],
		[/PSIKOLOGI/, 'icons/sp.svg'],
		[/TRUNK/, 'icons/trunk.svg'],
		[/BAGASI/, 'icons/bagasi.svg'],
		[/INVOICE|TAGIHAN/, 'icons/invoice.svg'],
		[/FASHION|HAT|KACAMATA|AKSESORIS|KOPER/, 'icons/fashion.svg'],
		[/SIMPAN|AMBIL|HOLSTER|SENJATA/, 'icons/inventory.svg'],
		[/KUNCI/, 'icons/kunci.svg'],
		[/HOOD/, 'icons/hood.svg'],
		[/LAMPU|LIGHT/, 'icons/light.svg'],
		[/TUNJUKKAN|KANTONG|PLAYER/, 'icons/player.svg']
	];

	var root = document.getElementById('radial');
	var wheel = document.getElementById('wheel');
	var segments = document.getElementById('segments');
	var labels = document.getElementById('labels');
	var core = document.getElementById('core');
	var titleEl = document.getElementById('rtitle');

	var segEls = [];
	var labelEls = [];

	var state = {
		open: false,
		busy: false,
		list: false,
		title: '',
		timers: []
	};

	var list = {
		count: 0,
		page: 0,
		parts: [],
		titleParts: []
	};

	var Bridge = {
		available: function () {
			return !!(window.cef && typeof window.cef.emit === 'function');
		},
		emit: function (name) {
			try {
				if (Bridge.available()) {
					window.cef.emit(name);
				} else if (window.console) {
					console.log('[radial] emit', name);
				}
			} catch (e) { }
		},
		on: function (name, fn) {
			try {
				if (window.cef && typeof window.cef.on === 'function') {
					window.cef.on(name, fn);
				}
			} catch (e) {}
		}
	};

	function later(fn, ms) {
		var id = setTimeout(function () { fn(); }, ms);
		state.timers.push(id);
		return id;
	}

	function clearTimers() {
		while (state.timers.length) {
			clearTimeout(state.timers.pop());
		}
	}

	function nextFrames(fn) {
		var raf = window.requestAnimationFrame || function (cb) { return setTimeout(cb, 16); };
		raf(function () { raf(fn); });
	}

	function polar(deg, rad) {
		var a = deg * Math.PI / 180;
		return [CX + rad * Math.cos(a), CY + rad * Math.sin(a)];
	}

	function sectorPath(center, half) {
		var p1 = polar(center - half, R_OUTER);
		var p2 = polar(center + half, R_OUTER);
		var p3 = polar(center + half, R_INNER);
		var p4 = polar(center - half, R_INNER);
		return 'M' + p1[0] + ',' + p1[1] +
			' A' + R_OUTER + ',' + R_OUTER + ' 0 0 1 ' + p2[0] + ',' + p2[1] +
			' L' + p3[0] + ',' + p3[1] +
			' A' + R_INNER + ',' + R_INNER + ' 0 0 0 ' + p4[0] + ',' + p4[1] + ' Z';
	}

	function decodeCells(cells) {
		var s = '', i, b, v, code;
		for (i = 0; i < cells.length; i++) {
			v = cells[i] | 0;
			for (b = 0; b < 4; b++) {
				code = (v >> (b * 8)) & 0xFF;
				if (code === 0) {
					return s;
				}
				s += String.fromCharCode(code);
			}
		}
		return s;
	}

	function joinParts(parts) {
		var s = '', i;
		if (!parts) { return s; }
		for (i = 0; i < parts.length; i++) {
			if (parts[i]) { s += parts[i]; }
		}
		return s;
	}

	function labelOf(i) {
		return joinParts(list.parts[i]);
	}

	function shortText(s, n) {
		return s.length > n ? s.slice(0, n - 3) + '...' : s;
	}

	function iconFor(label) {
		var u = String(label || '').toUpperCase();
		for (var i = 0; i < ICON_RULES.length; i++) {
			if (ICON_RULES[i][0].test(u)) { return ICON_RULES[i][1]; }
		}
		return 'icons/list.svg';
	}

	function setHot(i, on) {
		var s = segEls[i];
		var l = labelEls[i];
		if (!s || !l) { return; }
		if (on) {
			s.classList.add('is-on');
			l.classList.add('is-on');
		} else {
			s.classList.remove('is-on');
			l.classList.remove('is-on');
		}
	}

	function clearHot() {
		for (var i = 0; i < segEls.length; i++) {
			setHot(i, false);
		}
	}

	function menuForList() {
		var pages = Math.max(1, Math.ceil(list.count / LIST_PAGE));
		if (list.page > pages - 1) { list.page = pages - 1; }
		if (list.page < 0) { list.page = 0; }

		var items = [];
		for (var k = 0; k < LIST_PAGE; k++) {
			var idx = list.page * LIST_PAGE + k;
			if (idx >= list.count) { break; }
			var full = labelOf(idx) || '-';
			items.push({
				label: shortText(full, LIST_LABEL_MAX),
				full: full,
				icon: iconFor(full),
				event: 'radial:l' + k
			});
		}
		if (list.page > 0) {
			items.push({ label: 'Sebelum', icon: 'icons/prev.svg', event: 'radial:lprev', nav: -1 });
		}
		if (list.page < pages - 1) {
			items.push({ label: 'Berikut', icon: 'icons/next.svg', event: 'radial:lnext', nav: 1 });
		}
		if (items.length === 0) {
			items.push({ label: 'Tutup', icon: 'icons/close.svg', event: 'radial:close' });
		}
		if (items.length === 1) {
			items.push({ label: 'Tutup', icon: 'icons/close.svg', event: 'radial:close' });
		}
		return { title: joinParts(list.titleParts), items: items };
	}

	function build(menu) {
		segEls = [];
		labelEls = [];
		segments.innerHTML = '';
		labels.innerHTML = '';

		var items = menu.items;
		var step = 360 / items.length;
		var half = step / 2 - GAP_DEG / 2;

		for (var i = 0; i < items.length; i++) {
			bindItem(items[i], i, step, half);
		}

		state.title = menu.title || '';
		titleEl.textContent = state.list ? state.title : '';
		if (state.list) {
			root.classList.add('is-list');
		} else {
			root.classList.remove('is-list');
		}
	}

	function bindItem(item, i, step, half) {
		var center = -90 - step / 2 + i * step;

		var path = document.createElementNS(SVG_NS, 'path');
		path.setAttribute('d', sectorPath(center, half));
		path.setAttribute('class', 'seg');
		segments.appendChild(path);
		segEls.push(path);

		var p = polar(center, LABEL_R);
		var el = document.createElement('div');
		el.className = 'item';
		el.style.left = p[0] + 'px';
		el.style.top = p[1] + 'px';

		var img = document.createElement('img');
		img.src = item.icon;
		img.alt = '';
		img.draggable = false;

		var name = document.createElement('span');
		name.textContent = item.label;

		el.appendChild(img);
		el.appendChild(name);
		labels.appendChild(el);
		labelEls.push(el);

		path.addEventListener('pointerenter', function () {
			setHot(i, true);
			if (item.full && state.list) { titleEl.textContent = item.full; }
		});
		path.addEventListener('pointerleave', function () {
			if (!state.busy) { setHot(i, false); }
			if (item.full && state.list) { titleEl.textContent = state.title; }
		});
path.addEventListener('pointerup', function (ev) {
if (ev) { ev.stopPropagation(); }
pick(item, i);
});
path.addEventListener('click', function (ev) {
if (ev) { ev.stopPropagation(); }
pick(item, i);
});
	}

function fit() {
var de = document.documentElement;
var W = window.innerWidth, H = window.innerHeight;
var s = Math.min(W, H);
de.style.setProperty('--fit', String((s * 0.6) / 600));
}

	function show(menu) {
		if (state.open) { return; }
		clearTimers();
		state.open = true;
		state.busy = false;
		fit();
		build(menu);

		root.setAttribute('aria-hidden', 'false');
		root.classList.remove('is-open');
		wheel.classList.remove('is-open');
		fit();
nextFrames(function () {
root.classList.add('is-open');
wheel.classList.add('is-open');
});
}

	function openMenu(menu) {
		if (state.open) {
			build(menu);
			return;
		}
		show(menu);
	}

	function hide(onDone) {
		if (!state.open) { return; }
		state.open = false;
		state.busy = true;

		root.classList.remove('is-open');
		wheel.classList.remove('is-open');
		root.setAttribute('aria-hidden', 'true');
		clearHot();

		later(function () {
			state.busy = false;
			if (typeof onDone === 'function') { onDone(); }
		}, OUT_MS);
	}

	function closeByUser() {
		if (!state.open || state.busy) { return; }
		hide(function () { Bridge.emit('radial:close'); });
	}

	function switchTo(menu) {
		wheel.classList.remove('is-open');
		clearHot();

		later(function () {
			build(menu);
			nextFrames(function () {
				wheel.classList.add('is-open');
				state.busy = false;
			});
		}, SWITCH_MS);
	}

	function pick(item, i) {
		if (!state.open || state.busy) { return; }
		state.busy = true;
		setHot(i, true);

		if (item.nav) {
			Bridge.emit(item.event);
			later(function () {
				list.page += item.nav;
				switchTo(menuForList());
			}, PICK_MS);
			return;
		}

		if (item.submenu) {
			Bridge.emit(item.event);
			later(function () { switchTo(MENUS[item.submenu]); }, PICK_MS);
			return;
		}

		if (item.back) {
			Bridge.emit(item.event);
			later(function () { switchTo(MENUS.main); }, PICK_MS);
			return;
		}

		later(function () {
			hide(function () { Bridge.emit(item.event); });
		}, PICK_MS);
	}

	Bridge.on('radial:show', function () {
		state.list = false;
		openMenu(MENUS.main);
	});

	Bridge.on('radial:hide', function () { hide(null); });

	Bridge.on('radial:lbegin', function (n) {
		list.count = Math.min(Math.max(n | 0, 0), 99);
		list.parts = [];
		list.titleParts = [];
		list.page = 0;
	});

	Bridge.on('radial:ltitle', function (idx, part) {
		var cells = Array.prototype.slice.call(arguments, 2);
		list.titleParts[part | 0] = decodeCells(cells);
	});

	Bridge.on('radial:litem', function (idx, part) {
		var i = idx | 0;
		var cells = Array.prototype.slice.call(arguments, 2);
		if (!list.parts[i]) { list.parts[i] = []; }
		list.parts[i][part | 0] = decodeCells(cells);
	});

	Bridge.on('radial:lshow', function () {
		state.list = true;
		list.page = 0;
		openMenu(menuForList());
	});

	core.addEventListener('pointerup', function (ev) {
if (ev) { ev.stopPropagation(); }
closeByUser();
});
core.addEventListener('click', function (ev) {
if (ev) { ev.stopPropagation(); }
closeByUser();
});

	root.addEventListener('click', function (ev) {
		var t = ev && ev.target;
		if (t === root || t === wheel) { closeByUser(); }
	});

	document.addEventListener('keydown', function (ev) {
		var code = ev.keyCode || ev.which;
		var key = ev.key;
		var isEsc = key === 'Escape' || key === 'Esc' || code === 27;
		var isN = key === 'n' || key === 'N' || code === 78;
		if (isEsc || isN) {
			closeByUser();
		}
	});

	document.addEventListener('contextmenu', function (ev) {
		ev.preventDefault();
	});

	window.addEventListener('resize', fit);

	function announceReady(tries) {
		if (Bridge.available()) {
			Bridge.emit('radial:ready');
			return;
		}
		if (tries > 0) {
			setTimeout(function () { announceReady(tries - 1); }, 250);
		}
	}
	announceReady(80);

	fit();
	build(MENUS.main);
	if (!Bridge.available()) {
		if (/[?&]preview/.test(window.location.search)) {
			if (/[?&]demo=list/.test(window.location.search)) {
				var demo = ['Lihat Kartu Tanda Anggota (KTA)', 'Perlihatkan Kartu Tanda Anggota (KTA)',
					'Lihat Kartu BPJS', 'Perlihatkan Kartu BPJS', 'Lihat Surat Keterangan Sehat (SKS)',
					'Perlihatkan Surat Keterangan Sehat (SKS)', 'Lihat Surat Keterangan Catatan Kepolisian (SKCK)',
					'Perlihatkan Surat Keterangan Catatan Kepolisian (SKCK)'];
				list.count = demo.length;
				for (var d = 0; d < demo.length; d++) { list.parts[d] = [demo[d]]; }
				list.titleParts = ['Dokumen'];
				state.list = true;
				show(menuForList());
			} else {
				show(MENUS.main);
			}
		}
	}
})();
