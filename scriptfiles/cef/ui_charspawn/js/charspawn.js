(function () {
	'use strict';

	var FIELD = { NAME: 0, JOB: 1, ORIGIN: 2, BIRTHDAY: 3, LOCATION: 4 };
	var MAX_SLOTS_DEFAULT = 3;
	var SPAWNS = [
		{ name: 'Bandara Nexvorin', desc: 'Anda akan spawn di bandara.', place: 'Los Santos (LS)' },
		{ name: 'Carnaval', desc: 'Anda akan spawn di Carnaval.', place: 'Carnaval' },
		{ name: 'LV Station', desc: 'Anda akan spawn di LV Station.', place: 'Las Venturas (LV)' },
		{ name: 'SF Station', desc: 'Anda akan spawn di SF Station.', place: 'San Fierro (SF)' },
		{ name: 'Last Location', desc: 'Anda akan spawn di lokasi terakhir anda keluar server.', place: 'Lokasi terakhir' }
	];

	function el(id) { return document.getElementById(id); }
	var screenChar = el('screenChar');
	var screenSpawn = el('screenSpawn');
	var cardsEl = el('cards');
	var spListEl = el('spList');

	var state = {
		max: MAX_SLOTS_DEFAULT,
		count: 0,
		chars: [],
		selChar: 0,
		selSpawn: 0,
		busy: false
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
					console.log('[charspawn] emit', args.join(' '));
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

	function emptyChar() {
		return { exists: false, level: 1, cash: 0, bank: 0, bankno: 0, gender: 0, job: 0,
			name: '', jobName: '', origin: '', birthday: '', location: '' };
	}

	function ensureChar(i) {
		if (!state.chars[i]) { state.chars[i] = emptyChar(); }
		return state.chars[i];
	}

	function money(n) {
		var s = String(Math.abs(n | 0));
		var out = '';
		while (s.length > 3) {
			out = ',' + s.slice(-3) + out;
			s = s.slice(0, -3);
		}
		return '$' + (n < 0 ? '-' : '') + s + out;
	}

	function prettyName(s) {
		return (s || '').replace(/_/g, ' ');
	}

	function pad2(n) {
		return (n < 10 ? '0' : '') + n;
	}

	function unpack(ints) {
		var s = '';
		for (var k = 0; k < ints.length; k++) {
			var v = ints[k] | 0;
			for (var b = 0; b < 4; b++) {
				var c = (v >> (8 * b)) & 255;
				if (!c) { return s; }
				s += String.fromCharCode(c);
			}
		}
		return s;
	}

	function setField(slot, field, text) {
		var c = ensureChar(slot);
		if (field === FIELD.NAME) { c.name = text; }
		else if (field === FIELD.JOB) { c.jobName = text; }
		else if (field === FIELD.ORIGIN) { c.origin = text; }
		else if (field === FIELD.BIRTHDAY) { c.birthday = text; }
		else if (field === FIELD.LOCATION) { c.location = text; }
	}

	function renderCards() {
		cardsEl.innerHTML = '';
		for (var i = 0; i < state.max; i++) {
			var c = ensureChar(i);
			var card = document.createElement('button');
			card.type = 'button';
			card.className = 'card' + (i === state.selChar ? ' is-sel' : '') + (c.exists ? '' : ' is-empty');

			var num = document.createElement('span');
			num.className = 'num';
			num.textContent = pad2(i + 1);

			var mid = document.createElement('div');
			var tag = document.createElement('span');
			tag.className = 'tag';
			tag.textContent = c.exists ? (c.jobName || 'Civilian') : 'Slot kosong';
			var name = document.createElement('span');
			name.className = 'card-name';
			name.textContent = c.exists ? prettyName(c.name) : 'Create new character';
			var loc = document.createElement('span');
			loc.className = 'card-loc';
			loc.textContent = c.exists ? (c.location || '-') : 'Buat karakter baru';
			mid.appendChild(tag);
			mid.appendChild(name);
			mid.appendChild(loc);

			var view = document.createElement('span');
			view.className = 'view';
			view.textContent = c.exists ? 'View character' : 'Create';

			card.appendChild(num);
			card.appendChild(mid);
			card.appendChild(view);
			card.setAttribute('data-slot', String(i));
			card.addEventListener('click', onCardClick);
			cardsEl.appendChild(card);
		}
		el('slotTotal').textContent = pad2(state.count);
	}

	function renderDetail() {
		var c = ensureChar(state.selChar);
		el('charSlot').textContent = pad2(state.selChar + 1);
		el('charCount').textContent = state.count + '/' + state.max;

		if (c.exists) {
			el('charName').textContent = prettyName(c.name);
			el('charSub').textContent = 'Karakter siap dimainkan.';
			el('charLoc').textContent = c.location || '-';
			el('iJob').textContent = c.jobName || '-';
			el('iOrigin').textContent = c.origin || '-';
			el('iBank').textContent = c.bankno ? String(c.bankno) : '-';
			el('iCash').textContent = money(c.cash);
			el('iBirth').textContent = c.birthday || '-';
			el('iGender').textContent = c.gender === 1 ? 'Male' : 'Female';
			el('btnPlayText').textContent = 'PLAY CHARACTER';
		} else {
			el('charName').textContent = 'Slot Kosong';
			el('charSub').textContent = 'Buat karakter baru di slot ini untuk mulai bermain.';
			el('charLoc').textContent = '-';
			el('iJob').textContent = '-';
			el('iOrigin').textContent = '-';
			el('iBank').textContent = '-';
			el('iCash').textContent = '-';
			el('iBirth').textContent = '-';
			el('iGender').textContent = '-';
			el('btnPlayText').textContent = 'CREATE CHARACTER';
		}
	}

	function renderAllChar() {
		renderCards();
		renderDetail();
	}

	function renderSpawnList() {
		spListEl.innerHTML = '';
		for (var i = 0; i < SPAWNS.length; i++) {
			var s = SPAWNS[i];
			var card = document.createElement('button');
			card.type = 'button';
			card.className = 'loc-card' + (i === state.selSpawn ? ' is-sel' : '');

			var num = document.createElement('span');
			num.className = 'num';
			num.textContent = pad2(i + 1);

			var mid = document.createElement('div');
			var name = document.createElement('span');
			name.className = 'name';
			name.textContent = s.name;
			var sub = document.createElement('span');
			sub.className = 'sub';
			sub.textContent = 'Spawn point';
			mid.appendChild(name);
			mid.appendChild(sub);

			var prev = document.createElement('span');
			prev.className = 'preview';
			prev.textContent = 'Preview';

			card.appendChild(num);
			card.appendChild(mid);
			card.appendChild(prev);
			card.setAttribute('data-index', String(i));
			card.addEventListener('click', onSpawnCardClick);
			spListEl.appendChild(card);
		}
	}

	function renderSpawnDetail() {
		var s = SPAWNS[state.selSpawn];
		el('spName').textContent = s.name;
		el('spDesc').textContent = s.desc;
		el('spActive').textContent = s.place;
		el('spSlot').textContent = pad2(state.selSpawn + 1) + ' / ' + pad2(SPAWNS.length);
		el('spTotal').textContent = pad2(SPAWNS.length);
	}

	function renderAllSpawn() {
		renderSpawnList();
		renderSpawnDetail();
	}

	function showChar() {
		screenSpawn.classList.remove('is-on');
		screenChar.classList.add('is-on');
		screenChar.setAttribute('aria-hidden', 'false');
		screenSpawn.setAttribute('aria-hidden', 'true');
	}

	function showSpawn() {
		screenChar.classList.remove('is-on');
		screenSpawn.classList.add('is-on');
		screenSpawn.setAttribute('aria-hidden', 'false');
		screenChar.setAttribute('aria-hidden', 'true');
	}

	function hideAll() {
		screenChar.classList.remove('is-on');
		screenSpawn.classList.remove('is-on');
		screenChar.setAttribute('aria-hidden', 'true');
		screenSpawn.setAttribute('aria-hidden', 'true');
	}

	function setBusy(on) {
		state.busy = on;
		toggleBusy(el('btnPlay'), on);
		toggleBusy(el('btnSpawn'), on);
		toggleBusy(el('btnLast'), on);
	}

	function toggleBusy(node, on) {
		if (!node) { return; }
		if (on) { node.classList.add('is-busy'); } else { node.classList.remove('is-busy'); }
	}

	function onCardClick(ev) {
		var i = parseInt(ev.currentTarget.getAttribute('data-slot'), 10);
		if (isNaN(i) || state.busy) { return; }
		state.selChar = i;
		renderAllChar();
		Bridge.emit('cs:select', i);
	}

	function pickChar() {
		if (state.busy) { return; }
		setBusy(true);
		Bridge.emit('cs:pick', state.selChar);
	}

	var previewTimer = null;
	var fadeEl = el('spFade');

	function requestPreview(index) {
		clearTimeout(previewTimer);
		fadeEl.classList.add('on');
		previewTimer = setTimeout(function () {
			Bridge.emit('cs:preview', index);
			fadeEl.classList.remove('on');
		}, 200);
	}

	function selectSpawn(i) {
		if (i === state.selSpawn) { return; }
		state.selSpawn = i;
		renderAllSpawn();
		requestPreview(i);
	}

	function onSpawnCardClick(ev) {
		var i = parseInt(ev.currentTarget.getAttribute('data-index'), 10);
		if (isNaN(i) || state.busy) { return; }
		selectSpawn(i);
	}

	function cycleSpawn(step) {
		var n = SPAWNS.length;
		selectSpawn((state.selSpawn + step + n) % n);
	}

	function spawnHere(index) {
		if (state.busy) { return; }
		setBusy(true);
		Bridge.emit('cs:spawn', index);
	}

	el('btnPlay').addEventListener('click', pickChar);
	el('btnSpawn').addEventListener('click', function () { spawnHere(state.selSpawn); });
	el('btnLast').addEventListener('click', function () { spawnHere(SPAWNS.length - 1); });
	el('spPrev').addEventListener('click', function () { cycleSpawn(-1); });
	el('spNext').addEventListener('click', function () { cycleSpawn(1); });

	document.addEventListener('keydown', function (ev) {
		var key = ev.key;
		if (screenChar.classList.contains('is-on')) {
			if (key === 'ArrowLeft' || key === 'ArrowUp') { ev.preventDefault(); moveChar(-1); }
			else if (key === 'ArrowRight' || key === 'ArrowDown') { ev.preventDefault(); moveChar(1); }
			else if (key === 'Enter') { pickChar(); }
		} else if (screenSpawn.classList.contains('is-on')) {
			if (key === 'ArrowLeft' || key === 'ArrowUp') { ev.preventDefault(); cycleSpawn(-1); }
			else if (key === 'ArrowRight' || key === 'ArrowDown') { ev.preventDefault(); cycleSpawn(1); }
			else if (key === 'Enter') { spawnHere(state.selSpawn); }
		}
	});

	function moveChar(step) {
		var n = state.max;
		state.selChar = (state.selChar + step + n) % n;
		renderAllChar();
		Bridge.emit('cs:select', state.selChar);
	}

	Bridge.on('cs:show', function (count, max) {
		state.count = count | 0;
		state.max = (max | 0) > 0 ? (max | 0) : MAX_SLOTS_DEFAULT;
		state.chars = [];
		state.selChar = 0;
		setBusy(false);
		renderAllChar();
		showChar();
		Bridge.emit('cs:select', 0);
	});

	Bridge.on('cs:slot', function (slot, exists, cash, bank, bankno, gender, job, level) {
		var c = ensureChar(slot | 0);
		c.exists = !!exists;
		c.cash = cash | 0;
		c.bank = bank | 0;
		c.bankno = bankno | 0;
		c.gender = gender | 0;
		c.job = job | 0;
		c.level = level | 0;
		renderAllChar();
	});

	Bridge.on('cs:text', function (slot, field, a, b, c, d, e, f) {
		setField(slot | 0, field | 0, unpack([a, b, c, d, e, f]));
		renderAllChar();
	});

	Bridge.on('cs:spawnshow', function () {
		state.selSpawn = 0;
		setBusy(false);
		renderAllSpawn();
		showSpawn();
	});

	Bridge.on('cs:hide', function () {
		setBusy(false);
		hideAll();
	});

	(function announceReady(tries) {
		if (Bridge.available()) {
			Bridge.emit('cs:ready');
			return;
		}
		if (tries > 0) {
			setTimeout(function () { announceReady(tries - 1); }, 250);
		}
	})(80);

	if (!Bridge.available() && /[?&]preview=/.test(window.location.search)) {
		var mode = (window.location.search.match(/preview=(\w+)/) || [])[1];

		var sample = [
			{ name: 'Pari_Pari', job: 'Civilian (Freelancer)', origin: 'American', birthday: '31/12/2006',
				location: 'Eclipse Penthouse', cash: 10009, bank: 209, bankno: 4417, gender: 1, jobId: 0 },
			{ name: 'Test_Test', job: 'Pedagang', origin: 'Indonesian', birthday: '25/08/2001',
				location: 'Arcade Lounge', cash: 2500, bank: 90000, bankno: 7712, gender: 1, jobId: 0 }
		];

		setTimeout(function () {
			state.count = sample.length;
			state.max = MAX_SLOTS_DEFAULT;
			for (var i = 0; i < sample.length; i++) {
				var s = sample[i];
				var c = ensureChar(i);
				c.exists = true;
				c.cash = s.cash;
				c.bank = s.bank;
				c.bankno = s.bankno;
				c.gender = s.gender;
				c.jobName = s.job;
				c.origin = s.origin;
				c.birthday = s.birthday;
				c.location = s.location;
				c.name = s.name;
			}
			renderAllChar();
			renderAllSpawn();
			if (mode === 'spawn') { showSpawn(); } else { showChar(); }
		}, 50);
	}
})();
