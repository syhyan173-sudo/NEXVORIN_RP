import assert from 'node:assert/strict';
import test from 'node:test';
import { hasAdminPanelAccess, memberRoleIdsOf, normalizeRoleName } from '../src/discord/adminAccess.js';

const DEFAULT_NAMES = [
  'owner',
  'owners',
  'founder',
  'founders',
  'developer',
  'developers',
  'ownerfounder',
  'ownerfounders',
  'ownersfounder',
  'ownersfounders',
];

const NEXVORIN_IDS = ['1582679781894258768', '1582679783614054433', '1582679784968691782'];

test('role ID terkonfigurasi hanya mengizinkan ID yang terdaftar', () => {
  assert.equal(
    hasAdminPanelAccess({
      roleIds: ['999', '1582679783614054433'],
      roleNames: ['Administrator'],
      allowedRoleIds: NEXVORIN_IDS,
      allowedRoleNames: DEFAULT_NAMES,
    }),
    true,
  );
  assert.equal(
    hasAdminPanelAccess({
      roleIds: ['1582679789473628263'],
      roleNames: ['📍| Administrator'],
      allowedRoleIds: NEXVORIN_IDS,
      allowedRoleNames: DEFAULT_NAMES,
    }),
    false,
  );
  assert.equal(
    hasAdminPanelAccess({ roleIds: [], roleNames: ['Owner'], allowedRoleIds: NEXVORIN_IDS }),
    false,
  );
});

test('fallback nama role menerima Owner/Founder/Developer dengan emoji dan Owners & Founders', () => {
  const allowed = (roleName) =>
    hasAdminPanelAccess({
      roleIds: ['123'],
      roleNames: [roleName],
      allowedRoleIds: [],
      allowedRoleNames: DEFAULT_NAMES,
    });

  assert.equal(allowed('👑 | Founder'), true);
  assert.equal(allowed('🍁| Owner'), true);
  assert.equal(allowed('🚧 | Developer'), true);
  assert.equal(allowed('Owners & Founders'), true);
  assert.equal(allowed('☁ | Developer Discord'), false);
  assert.equal(allowed('📍| Administrator'), false);
  assert.equal(allowed('☕ | Senior Administrator'), false);
});

test('fallback nama role menolak member tanpa role terdaftar', () => {
  assert.equal(
    hasAdminPanelAccess({
      roleIds: ['123'],
      roleNames: ['@everyone', 'Warga'],
      allowedRoleIds: [],
      allowedRoleNames: DEFAULT_NAMES,
    }),
    false,
  );
});

test('memberRoleIdsOf membaca array API dan cache GuildMemberRoleManager', () => {
  assert.deepEqual(memberRoleIdsOf({ roles: ['1', '2'] }), ['1', '2']);
  assert.deepEqual(memberRoleIdsOf({ roles: { cache: new Map([['3', {}], ['4', {}]]) } }), ['3', '4']);
  assert.deepEqual(memberRoleIdsOf({}), []);
  assert.deepEqual(memberRoleIdsOf(null), []);
});

test('normalizeRoleName membuang emoji dan simbol', () => {
  assert.equal(normalizeRoleName('👑 | Founder'), 'founder');
  assert.equal(normalizeRoleName('Owners & Founders'), 'ownersfounders');
  assert.equal(normalizeRoleName('☁ | Developer Discord'), 'developerdiscord');
});
