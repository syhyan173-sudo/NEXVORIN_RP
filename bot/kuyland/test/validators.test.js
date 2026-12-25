import assert from 'node:assert/strict';
import test from 'node:test';
import { generateVerificationCode } from '../src/services/codeService.js';
import { Cooldown } from '../src/services/cooldown.js';
import { validatePassword, validateUcpName } from '../src/validators/ucp.js';

test('validateUcpName menerima nama valid', () => {
  assert.deepEqual(validateUcpName('LeoPatra'), { ok: true, value: 'LeoPatra' });
  assert.deepEqual(validateUcpName('A12'), { ok: true, value: 'A12' });
  assert.deepEqual(validateUcpName('Player' + '9'.repeat(14)), { ok: true, value: 'Player' + '9'.repeat(14) });
});

test('validateUcpName menolak nama tidak valid', () => {
  const invalid = [
    '',
    'Leo Patra',
    'Leo_Patra',
    '1LeoPatra',
    'Le',
    'A'.repeat(21),
    'Leo-Patra',
    'LéoPatra',
    'Leo\tPatra',
  ];
  for (const name of invalid) {
    assert.equal(validateUcpName(name).ok, false, `seharusnya ditolak: ${JSON.stringify(name)}`);
  }
});

test('validateUcpName menolak tipe bukan string', () => {
  assert.equal(validateUcpName(null).ok, false);
  assert.equal(validateUcpName(12345).ok, false);
});

test('validatePassword menerima password sesuai aturan gamemode', () => {
  for (const password of ['Rahasia123', 'a_b[c](d).@#', 'A1#4567', '1234567']) {
    assert.deepEqual(validatePassword(password, password), { ok: true, value: password });
  }
});

test('validatePassword menolak password tidak valid', () => {
  assert.equal(validatePassword('123456', '123456').ok, false);
  assert.equal(validatePassword('A'.repeat(33), 'A'.repeat(33)).ok, false);
  assert.equal(validatePassword('sandi!123', 'sandi!123').ok, false);
  assert.equal(validatePassword('Rahasia123', 'Rahasia124').ok, false);
  assert.equal(validatePassword('', '').ok, false);
});

test('generateVerificationCode menghasilkan 6 digit tanpa leading zero', () => {
  for (let i = 0; i < 500; i += 1) {
    const code = generateVerificationCode();
    assert.equal(Number.isInteger(code), true);
    assert.equal(code >= 100000 && code <= 999999, true);
  }
});

test('Cooldown menghitung sisa waktu dan berakhir', () => {
  let now = 1_000_000;
  const cooldown = new Cooldown(() => now);
  assert.equal(cooldown.remainingSeconds('a'), 0);
  cooldown.start('a', 60);
  assert.equal(cooldown.remainingSeconds('a'), 60);
  now += 15_000;
  assert.equal(cooldown.remainingSeconds('a'), 45);
  now += 45_000;
  assert.equal(cooldown.remainingSeconds('a'), 0);
});
