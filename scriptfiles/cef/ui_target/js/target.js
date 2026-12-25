(function () {
	'use strict';

	var CLOSE_MS = 220;
	var PICK_MS = 150;
	var DOT_COUNT = 7;
	var DOT_SPEED = 0.34;
	var PULL = 0.5;
	var SAG_MAX = 64;
	var PUPIL_MAX = 3;
	var DEFAULT_TYPE = 2;
	var MAX_ROWS = 3;
	var SVG_NS = 'http://www.w3.org/2000/svg';
	var BACK_SUB = 'Kembali tanpa aksi';

	var TYPES = {
		1: { rows: [['Buka ATM', 'Akses layanan bank'], ['Tutup ATM', BACK_SUB]] },
		2: { rows: [['Buka Warung', 'Belanja kebutuhan harian'], ['Tutup Warung', BACK_SUB]] },
		3: { rows: [['Buka Toko', 'Belanja elektronik'], ['Tutup Toko', BACK_SUB]] },
		4: { rows: [['Ambil Kendaraan', 'Keluarkan kendaraan dari garasi'], ['Tutup Garasi', BACK_SUB]] },
		5: { rows: [['Isi BBM', 'Isi bahan bakar kendaraan'], ['Tutup', BACK_SUB]] },
		6: { rows: [['Beli Jerigen', 'Jerigen $1,200'], ['Tutup', BACK_SUB]] },
		7: {
			pump: true,
			rows: [
				['Beli BBM', 'Isi bahan bakar kendaraan'],
				['Beli Jerigen', 'Jerigen $1,200'],
				['Batal', 'Tutup tanpa aksi']
			]
		}
	};

	var HINTS = {
		2: 'Arahkan ke pilihan &middot; <kbd>1</kbd> <kbd>2</kbd> pilih &middot; <kbd>ESC</kbd> tutup',
		3: 'Arahkan ke pilihan &middot; <kbd>1</kbd> <kbd>2</kbd> <kbd>3</kbd> pilih &middot; <kbd>ESC</kbd> tutup'
	};

	var root = document.getElementById('target');
	var eyeEl = document.getElementById('eye');
	var irisEl = document.getElementById('iris');
	var pupilEl = document.getElementById('pupil');
	var trailEl = document.getElementById('trail');
	var dotsG = document.getElementById('dots');
	var hintEl = document.getElementById('hint');
	var idlePaths = [document.getElementById('idle1'), document.getElementById('idle2'), document.getElementById('idle3')];
	var frames = [document.getElementById('frame1'), document.getElementById('frame2'), document.getElementById('frame3')];
	var slots = [frames[0].parentNode, frames[1].parentNode, frames[2].parentNode];
	var labels = [document.getElementById('label1'), document.getElementById('label2'), document.getElementById('label3')];
	var subs = [document.getElementById('sub1'), document.getElementById('sub2'), document.getElementById('sub3')];
	var waves = [
		{ svg: document.getElementById('wave1'), fill: document.getElementById('wf1'), top: document.getElementById('wt1'), bot: document.getElementById('wb1') },
		{ svg: document.getElementById('wave2'), fill: document.getElementById('wf2'), top: document.getElementById('wt2'), bot: document.getElementById('wb2') },
		{ svg: document.getElementById('wave3'), fill: document.getElementById('wf3'), top: document.getElementById('wt3'), bot: document.getElementById('wb3') }
	];

	var state = {
		open: false,
		closing: false,
		type: DEFAULT_TYPE,
		rows: 2,
		hot: 0,
		mouse: null,
		phase: 0,
		wave: 0,
		beat: 0,
		last: 0,
		raf: 0,
		dots: [],
		timers: []
	};

	var Bridge = {
		available: function () {
			return !!(window.cef && typeof window.cef.emit === 'function');
		},
		emit: function () {
			try {
				var args = Array.prototype.slice.call(arguments);
				if (Bridge.available()) {
					window.cef.emit.apply(window.cef, args);
				} else if (window.console) {
					console.log('[target] emit', args.join(' '));
				}
			} catch (e) { }
		},
		on: function (name, fn) {
			try {
				if (window.cef && typeof window.cef.on === 'function') {
					window.cef.on(name, fn);
				}
			} catch (e) { }
		}
	};

	function later(fn, ms) {
		state.timers.push(setTimeout(fn, ms));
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

	function toggleClass(el, name, on) {
		if (!el) { return; }
		if (on) {
			el.classList.add(name);
		} else {
			el.classList.remove(name);
		}
	}

	function eyeCenter() {
		var r = irisEl.getBoundingClientRect();
		return { x: r.left + r.width / 2, y: r.top + r.height / 2 };
	}

	function frameAnchor(i) {
		var r = frames[i].getBoundingClientRect();
		return { x: r.left - 4, y: r.top + r.height / 2 };
	}

	function buildPath(a, b, m) {
		var mx = (a.x + b.x) / 2;
		var my = (a.y + b.y) / 2;
		var dx = b.x - a.x;
		var dy = b.y - a.y;
		var len = Math.sqrt(dx * dx + dy * dy) || 1;
		var nx = -dy / len;
		var ny = dx / len;
		var sag = Math.min(SAG_MAX, len * 0.2);
		if (ny > 0) { sag = -sag; }

		var cx = mx + (m.x - mx) * PULL + nx * sag;
		var cy = my + (m.y - my) * PULL + ny * sag;

		return 'M' + a.x.toFixed(1) + ' ' + a.y.toFixed(1) +
			' Q' + cx.toFixed(1) + ' ' + cy.toFixed(1) +
			' ' + b.x.toFixed(1) + ' ' + b.y.toFixed(1);
	}

	function updateIdle(eye) {
		for (var i = 0; i < state.rows; i++) {
			var f = frameAnchor(i);
			var mid = { x: (eye.x + f.x) / 2, y: (eye.y + f.y) / 2 };
			idlePaths[i].setAttribute('d', buildPath(eye, f, mid));
		}
	}

	function updateTrail(eye) {
		var f = frameAnchor(state.hot - 1);
		trailEl.setAttribute('d', buildPath(eye, f, state.mouse || f));
	}

	function updateDots(dt) {
		var on = state.hot > 0;
		var total = on ? trailEl.getTotalLength() : 0;
		var n = state.dots.length;

		state.phase = (state.phase + dt * DOT_SPEED) % 1;

		for (var i = 0; i < n; i++) {
			var dot = state.dots[i];
			if (!total) {
				dot.style.opacity = '0';
				continue;
			}
			var t = (state.phase + i / n) % 1;
			var p = trailEl.getPointAtLength(t * total);
			var fade = Math.sin(Math.PI * t);
			dot.setAttribute('cx', p.x.toFixed(1));
			dot.setAttribute('cy', p.y.toFixed(1));
			dot.setAttribute('r', (1.2 + fade * 1.6).toFixed(2));
			dot.style.opacity = (0.35 + fade * 0.65).toFixed(2);
		}
	}

	function updatePupil(eye) {
		var m = state.mouse || eye;
		var dx = m.x - eye.x;
		var dy = m.y - eye.y;
		var dist = Math.sqrt(dx * dx + dy * dy) || 1;
		var k = Math.min(dist, 160) / 160 * PUPIL_MAX;
		pupilEl.style.transform =
			'translate(' + (dx / dist * k).toFixed(2) + 'px,' + (dy / dist * k).toFixed(2) + 'px)';
	}

	function frame(now) {
		state.raf = 0;

		if (!state.open) {
			state.last = 0;
			return;
		}

		var dt = state.last ? Math.min(0.05, (now - state.last) / 1000) : 0;
		state.last = now;

		var eye = eyeCenter();
		updateIdle(eye);
		if (state.hot) { updateTrail(eye); }
		updateDots(dt);
		updatePupil(eye);
		updateWaves(dt);

		state.raf = window.requestAnimationFrame(frame);
	}

	function startLoop() {
		if (!state.raf) {
			state.last = 0;
			state.raf = window.requestAnimationFrame(frame);
		}
	}

	function updateWaves(dt) {
		state.wave += dt * 7;
		state.beat += dt * Math.PI * 2 * 1.25;
		var beat = Math.pow(0.5 + 0.5 * Math.sin(state.beat), 5);
		var amp = 0.8 + 2.8 * beat;
		var k = (Math.PI * 2) / 24;
		var i;
		for (i = 0; i < MAX_ROWS; i++) {
			if (state.hot !== i + 1) { continue; }
			var W = frames[i].offsetWidth;
			var H = frames[i].offsetHeight;
			if (!W || !H) { continue; }

			var yTop = function (x) { return amp * Math.sin(x * k + state.wave); };
			var yBot = function (x) { return H + amp * Math.sin(x * k - state.wave); };
			var step = 3, x;

			var fill = 'M0 ' + yTop(0).toFixed(2);
			for (x = step; x < W; x += step) { fill += ' L' + x + ' ' + yTop(x).toFixed(2); }
			fill += ' L' + W + ' ' + yTop(W).toFixed(2);
			fill += ' L' + W + ' ' + yBot(W).toFixed(2);
			for (x = W - step; x > 0; x -= step) { fill += ' L' + x + ' ' + yBot(x).toFixed(2); }
			fill += ' L0 ' + yBot(0).toFixed(2) + ' Z';

			var top = 'M6 ' + yTop(6).toFixed(2);
			var bot = 'M6 ' + yBot(6).toFixed(2);
			for (x = 6 + step; x <= W - 6; x += step) {
				top += ' L' + x + ' ' + yTop(x).toFixed(2);
				bot += ' L' + x + ' ' + yBot(x).toFixed(2);
			}

			waves[i].svg.setAttribute('viewBox', '0 0 ' + W + ' ' + H);
			waves[i].fill.setAttribute('d', fill);
			waves[i].top.setAttribute('d', top);
			waves[i].bot.setAttribute('d', bot);
		}
	}

	function setHot(n) {
		state.hot = n;
		for (var i = 0; i < MAX_ROWS; i++) {
			var on = (i + 1) === n;
			toggleClass(frames[i], 'is-hot', on);
			toggleClass(idlePaths[i], 'is-off', on);
			toggleClass(waves[i].svg, 'is-on', on);
		}
		toggleClass(trailEl, 'is-on', n > 0);
		toggleClass(eyeEl, 'is-linked', n > 0);
	}

	function applyType(type) {
		var t = TYPES[type] || TYPES[DEFAULT_TYPE];
		var rows = t.rows.length;

		state.rows = rows;
		toggleClass(root, 'is-pump', !!t.pump);

		for (var i = 0; i < MAX_ROWS; i++) {
			var on = i < rows;
			slots[i].style.display = on ? '' : 'none';
			idlePaths[i].style.display = on ? '' : 'none';
			if (on) {
				labels[i].textContent = t.rows[i][0];
				subs[i].textContent = t.rows[i][1];
			}
		}

		hintEl.innerHTML = HINTS[rows] || HINTS[2];
	}

	function show(type) {
		clearTimers();

		state.type = TYPES[type] ? type : DEFAULT_TYPE;
		applyType(state.type);

		state.open = true;
		state.closing = false;
		setHot(0);
		for (var i = 0; i < MAX_ROWS; i++) {
			toggleClass(frames[i], 'is-picked', false);
		}
		if (!state.mouse) {
			state.mouse = { x: window.innerWidth / 2, y: window.innerHeight / 2 };
		}

		root.setAttribute('aria-hidden', 'false');
		root.classList.remove('is-open');
		nextFrames(function () {
			if (state.open) { root.classList.add('is-open'); }
		});
		startLoop();
	}

	function hideNow() {
		clearTimers();
		state.open = false;
		state.closing = false;
		setHot(0);
		root.classList.remove('is-open');
		root.setAttribute('aria-hidden', 'true');
	}

	function finish(evName) {
		state.open = false;
		setHot(0);
		root.classList.remove('is-open');
		root.setAttribute('aria-hidden', 'true');
		later(function () { Bridge.emit(evName); }, CLOSE_MS);
	}

	function pick(n) {
		if (!state.open || state.closing || n < 1 || n > state.rows) { return; }
		state.closing = true;
		toggleClass(frames[n - 1], 'is-picked', true);
		later(function () { finish('target:pick' + n); }, PICK_MS);
	}

	function closeByUser() {
		if (!state.open || state.closing) { return; }
		state.closing = true;
		finish('target:close');
	}

	function bindFrame(i) {
		var el = frames[i];
		el.addEventListener('mouseenter', function () {
			if (state.open && !state.closing) { setHot(i + 1); }
		});
		el.addEventListener('mouseleave', function () {
			if (state.hot === i + 1) { setHot(0); }
		});
		el.addEventListener('click', function (ev) {
			if (ev) { ev.stopPropagation(); }
			pick(i + 1);
		});
	}
	bindFrame(0);
	bindFrame(1);
	bindFrame(2);

	document.addEventListener('mousemove', function (ev) {
		state.mouse = { x: ev.clientX, y: ev.clientY };
	});

	root.addEventListener('click', function (ev) {
		if (ev && ev.target === root) { closeByUser(); }
	});

	document.addEventListener('keydown', function (ev) {
		var key = ev.key;
		var code = ev.keyCode || ev.which;
		if (key === 'Escape' || key === 'Esc' || code === 27) {
			closeByUser();
		} else if (key === '1') {
			pick(1);
		} else if (key === '2') {
			pick(2);
		} else if (key === '3') {
			pick(3);
		}
	});

	document.addEventListener('contextmenu', function (ev) {
		ev.preventDefault();
	});

	for (var d = 0; d < DOT_COUNT; d++) {
		var c = document.createElementNS(SVG_NS, 'circle');
		c.setAttribute('class', 'dot');
		c.setAttribute('r', '2');
		dotsG.appendChild(c);
		state.dots.push(c);
	}

	Bridge.on('target:show', function (type) {
		show(parseInt(type, 10) || DEFAULT_TYPE);
	});
	Bridge.on('target:hide', function () { hideNow(); });

	(function announceReady(tries) {
		if (Bridge.available()) {
			Bridge.emit('target:ready');
			return;
		}
		if (tries > 0) {
			setTimeout(function () { announceReady(tries - 1); }, 250);
		}
	})(80);

	if (!Bridge.available() && /[?&]preview=/.test(window.location.search)) {
		var m = window.location.search.match(/preview=(\d)/);
		show(m ? parseInt(m[1], 10) : DEFAULT_TYPE);
	}
})();
