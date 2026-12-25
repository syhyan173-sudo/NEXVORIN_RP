import assert from 'node:assert/strict';
import test from 'node:test';
import {
  ADMIN_FIELDS,
  ADMIN_IDS,
  ADMIN_PREFIX,
  buildAdminBlockModal,
  buildAdminCharPicker,
  buildAdminDeleteCharConfirm,
  buildAdminDeleteCharResult,
  buildAdminDeleteCharsModal,
  buildAdminDeleteConfirm,
  buildAdminDeleteModal,
  buildAdminDeleteResult,
  buildAdminDetailMessage,
  buildAdminListMessage,
  buildAdminPanel,
  buildAdminRenameModal,
  buildAdminResetModal,
  buildAdminSearchModal,
} from '../src/discord/ui/adminPanel.js';

const BRAND = 'Nexvorin Roleplay';
const COLOR = 0xff4d4d;

function collectCustomIds(payload) {
  const ids = [];
  for (const component of payload.components ?? []) {
    const json = typeof component.toJSON === 'function' ? component.toJSON() : component;
    if (json.custom_id ?? json.customId) ids.push(json.custom_id ?? json.customId);
    for (const child of json.components ?? []) {
      if (child.custom_id ?? child.customId) ids.push(child.custom_id ?? child.customId);
    }
  }
  return ids;
}

function assertComponentLimits(payload) {
  for (const component of payload.components ?? []) {
    const json = typeof component.toJSON === 'function' ? component.toJSON() : component;
    for (const child of json.components ?? []) {
      const id = child.custom_id ?? child.customId;
      if (id) assert.ok(String(id).length <= 100 && String(id).length > 0, `customId tidak valid: ${id}`);
    }
  }
}

const sampleDetail = {
  whitelist: {
    whitelist_id: 12,
    whitelist_ucp: 'LeWonka',
    verify: -1,
    discordid: '123456789012345678',
    whitelist_date: '2026-01-01 00:00:00',
  },
  account: {
    account_id: 34,
    account_ucp: 'LeWonka',
    Register_Date: '2026-01-01 00:00:00',
    Last_Login: '2026-01-02 00:00:00',
    Blocked: 1,
    Block_Reason: 'Pelanggaran aturan',
    Block_AdminName: 'Admin',
    Block_IssuedDate: '2026-01-03 00:00:00',
  },
  characters: [
    { pID: 1, Char_Name: 'LeWonka', Char_Level: 5 },
    { pID: 2, Char_Name: 'LeWonkaAlt', Char_Level: 1 },
  ],
  characterCount: 2,
};

test('buildAdminPanel menghasilkan panel dengan tombol utama', () => {
  const payload = buildAdminPanel(BRAND, COLOR);
  assert.equal(payload.embeds.length, 1);
  assert.equal(payload.components.length, 2);
  const ids = collectCustomIds(payload);
  assert.ok(ids.includes(ADMIN_IDS.search));
  assert.ok(ids.includes(ADMIN_IDS.list + ':0'));
  assert.ok(ids.includes(ADMIN_IDS.rename));
  assert.ok(ids.includes(ADMIN_IDS.reset));
  assert.ok(ids.includes(ADMIN_IDS.deleteChars));
  assert.ok(ids.includes(ADMIN_IDS.delete));
  assertComponentLimits(payload);
});

test('semua modal admin berada dalam batas Discord', () => {
  const modals = [
    buildAdminSearchModal(BRAND),
    buildAdminRenameModal(BRAND),
    buildAdminRenameModal(BRAND, 'LeWonka'),
    buildAdminResetModal(BRAND),
    buildAdminResetModal(BRAND, 'LeWonka'),
    buildAdminDeleteModal(BRAND),
    buildAdminDeleteCharsModal(BRAND),
    buildAdminBlockModal(BRAND, 'LeWonka'),
  ];
  for (const modal of modals) {
    const json = modal.toJSON();
    assert.ok(json.title.length <= 45, `judul terlalu panjang: ${json.title}`);
    assert.ok(json.custom_id.length <= 100);
    for (const row of json.components) {
      for (const input of row.components) {
        assert.ok(input.label.length <= 45, `label terlalu panjang: ${input.label}`);
        assert.ok((input.placeholder ?? '').length <= 100);
      }
    }
  }
});

test('modal rename dan reset kontekstual memakai customId target', () => {
  const rename = buildAdminRenameModal(BRAND, 'LeWonka').toJSON();
  assert.equal(rename.custom_id, ADMIN_PREFIX.renameModal + 'LeWonka');
  assert.equal(rename.components.length, 1);

  const reset = buildAdminResetModal(BRAND, 'LeWonka').toJSON();
  assert.equal(reset.custom_id, ADMIN_PREFIX.resetModal + 'LeWonka');
  assert.equal(reset.components.length, 2);
  assert.equal(reset.components[0].components[0].custom_id, ADMIN_FIELDS.resetPassword);

  const block = buildAdminBlockModal(BRAND, 'LeWonka').toJSON();
  assert.equal(block.custom_id, ADMIN_PREFIX.blockModal + 'LeWonka');
});

test('detail UCP menampilkan status, karakter, dan tombol aksi', () => {
  const payload = buildAdminDetailMessage({
    brandName: BRAND,
    color: COLOR,
    detail: sampleDetail,
    notice: 'UCP berhasil diverifikasi.',
  });
  const embed = payload.embeds[0].toJSON();
  assert.ok(embed.fields.some((field) => field.name === 'Discord' && field.value.includes('123456789012345678')));
  assert.ok(embed.fields.some((field) => field.name === 'Karakter' && field.value.startsWith('2 karakter')));
  assert.ok(embed.fields.some((field) => field.name === 'Detail blokir'));
  for (const field of embed.fields) assert.ok(field.value.length <= 1024 || field.value.length <= 1024);

  const ids = collectCustomIds(payload);
  assert.ok(ids.includes(ADMIN_PREFIX.renameOpen + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.resetOpen + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.unblock + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.unlink + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.askDeleteChars + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.askDelete + 'LeWonka'));
  assertComponentLimits(payload);
});

test('detail UCP tanpa karakter menonaktifkan tombol hapus karakter', () => {
  const detail = {
    ...sampleDetail,
    characters: [],
    characterCount: 0,
  };
  const payload = buildAdminDetailMessage({ brandName: BRAND, color: COLOR, detail });
  const buttons = payload.components.flatMap((row) => row.toJSON().components);
  const deleteChars = buttons.find((button) => button.custom_id === ADMIN_PREFIX.askDeleteChars + 'LeWonka');
  assert.ok(deleteChars);
  assert.equal(deleteChars.disabled, true);
});

test('pemilih karakter menampilkan satu karakter per opsi dan navigasi halaman', () => {
  const picker = buildAdminCharPicker({
    brandName: BRAND,
    color: COLOR,
    ucp: 'LeWonka',
    characters: [
      { pID: 1, Char_Name: 'LeWonka', Char_Level: 5, Char_UCP: 'LeWonka' },
      { pID: 2, Char_Name: 'LeWonkaAlt', Char_Level: 1, Char_UCP: 'LeWonka' },
    ],
    characterCount: 2,
    page: 0,
    totalPages: 1,
    hasAccount: true,
  });
  const select = picker.components[0].toJSON().components[0];
  assert.equal(select.custom_id, ADMIN_PREFIX.pickChar + 'LeWonka');
  assert.equal(select.options.length, 2);
  assert.deepEqual(select.options.map((option) => option.value), ['1', '2']);
  assert.deepEqual(select.options.map((option) => option.label), ['LeWonka', 'LeWonkaAlt']);
  for (const option of select.options) {
    assert.ok(option.label.length <= 100);
    assert.ok(option.description.length <= 100);
  }
  const pickerIds = collectCustomIds(picker);
  assert.ok(pickerIds.includes(ADMIN_PREFIX.detail + 'LeWonka'));
  assert.ok(pickerIds.includes(ADMIN_IDS.home));
  assertComponentLimits(picker);

  const paginated = buildAdminCharPicker({
    brandName: BRAND,
    color: COLOR,
    ucp: 'LeWonka',
    characters: [{ pID: 26, Char_Name: 'Char26', Char_Level: 3, Char_UCP: 'LeWonka' }],
    characterCount: 51,
    page: 1,
    totalPages: 3,
    hasAccount: false,
  });
  const paginatedIds = collectCustomIds(paginated);
  assert.ok(paginatedIds.includes(`${ADMIN_PREFIX.charsPage}LeWonka:0`));
  assert.ok(paginatedIds.includes(`${ADMIN_PREFIX.charsPage}LeWonka:2`));
  assert.ok(!paginatedIds.includes(ADMIN_PREFIX.detail + 'LeWonka'));
  assertComponentLimits(paginated);
});

test('konfirmasi hapus satu karakter memakai pID karakter terpilih', () => {
  const character = {
    pID: 2,
    Char_Name: 'LeWonkaAlt',
    Char_Level: 1,
    Char_UCP: 'LeWonka',
    Char_RegisterDate: '2026-01-01 00:00:00',
    Char_LastLogin: '2026-01-02 00:00:00',
  };
  const confirm = buildAdminDeleteCharConfirm({ brandName: BRAND, ucp: 'LeWonka', character });
  const buttons = confirm.components[0].toJSON().components;
  assert.equal(buttons[0].custom_id, `${ADMIN_PREFIX.deleteCharConfirm}LeWonka:2`);
  assert.equal(buttons[0].label, 'Ya, Hapus Karakter');
  assert.equal(buttons[1].custom_id, ADMIN_PREFIX.askDeleteChars + 'LeWonka');
  const embed = confirm.embeds[0].toJSON();
  assert.ok(embed.description.includes('LeWonkaAlt'));
  assert.ok(embed.fields.some((field) => field.name === 'pID' && field.value === '#2'));
  assertComponentLimits(confirm);

  const result = buildAdminDeleteCharResult({
    brandName: BRAND,
    result: { ucp: 'LeWonka', pID: 2, characterName: 'LeWonkaAlt', deleted: true },
    remainingCharacters: 1,
    hasAccount: true,
  });
  const resultIds = collectCustomIds(result);
  assert.ok(resultIds.includes(ADMIN_PREFIX.askDeleteChars + 'LeWonka'));
  assert.ok(resultIds.includes(ADMIN_PREFIX.detail + 'LeWonka'));
  assert.ok(resultIds.includes(ADMIN_IDS.home));
  const resultEmbed = result.embeds[0].toJSON();
  assert.ok(resultEmbed.description.includes('LeWonkaAlt'));
  assert.ok(resultEmbed.fields.some((field) => field.name === 'Sisa karakter UCP' && field.value === '1'));
  assertComponentLimits(result);

  const lastResult = buildAdminDeleteCharResult({
    brandName: BRAND,
    result: { ucp: 'LeWonka', pID: 2, characterName: 'LeWonkaAlt', deleted: true },
    remainingCharacters: 0,
    hasAccount: true,
  });
  assert.ok(!collectCustomIds(lastResult).includes(ADMIN_PREFIX.askDeleteChars + 'LeWonka'));
});

test('detail UCP belum terverifikasi menampilkan tombol verifikasi aktif', () => {
  const detail = {
    ...sampleDetail,
    whitelist: { ...sampleDetail.whitelist, verify: 123456, discordid: '' },
    account: { ...sampleDetail.account, Blocked: 0 },
  };
  const payload = buildAdminDetailMessage({ brandName: BRAND, color: COLOR, detail });
  const buttons = payload.components.flatMap((row) => row.toJSON().components);
  const verify = buttons.find((button) => button.custom_id === ADMIN_PREFIX.verify + 'LeWonka');
  assert.ok(verify);
  assert.equal(verify.disabled, false);
  const unlink = buttons.find((button) => button.custom_id === ADMIN_PREFIX.unlink + 'LeWonka');
  assert.equal(unlink.disabled, true);
});

test('konfirmasi dan hasil hapus UCP terbentuk dengan benar', () => {
  const confirm = buildAdminDeleteConfirm({ brandName: BRAND, detail: sampleDetail });
  const ids = collectCustomIds(confirm);
  assert.ok(ids.includes(ADMIN_PREFIX.deleteConfirm + 'LeWonka'));
  assert.ok(ids.includes(ADMIN_PREFIX.detail + 'LeWonka'));

  const result = buildAdminDeleteResult({
    brandName: BRAND,
    result: { ucp: 'LeWonka', deletedCharacters: 2, hadWhitelist: true, hadAccount: true },
  });
  assert.ok(result.embeds[0].toJSON().description.includes('LeWonka'));
  assertComponentLimits(result);
});

test('daftar UCP membatasi 25 opsi dan membuat navigasi halaman', () => {
  const rows = Array.from({ length: 25 }, (_, index) => ({
    whitelist_id: index + 1,
    ucp: `Player${index + 1}`,
    verify: index % 2 === 0 ? -1 : 123456,
    discordid: index % 3 === 0 ? '' : '123456789012345678',
    account_id: index + 1,
    Blocked: index % 5 === 0 ? 1 : 0,
    characters: index % 4,
  }));
  const payload = buildAdminListMessage({
    brandName: BRAND,
    color: COLOR,
    rows,
    page: 1,
    pageSize: 25,
    total: 60,
    totalPages: 3,
  });
  const select = payload.components[0].toJSON().components[0];
  assert.equal(select.options.length, 25);
  for (const option of select.options) {
    assert.ok(option.label.length <= 100);
    assert.ok(option.description.length <= 100);
  }
  const ids = collectCustomIds(payload);
  assert.ok(ids.includes(ADMIN_PREFIX.list + '0'));
  assert.ok(ids.includes(ADMIN_PREFIX.list + '2'));
  assert.ok(ids.includes(ADMIN_IDS.home));
  assertComponentLimits(payload);
});
