import {
  ActionRowBuilder,
  ButtonBuilder,
  ButtonStyle,
  EmbedBuilder,
  ModalBuilder,
  StringSelectMenuBuilder,
  TextInputBuilder,
  TextInputStyle,
} from 'discord.js';
import { PASSWORD_MAX_LENGTH, PASSWORD_MIN_LENGTH, UCP_MAX_LENGTH, UCP_MIN_LENGTH } from '../../validators/ucp.js';

export const ADMIN_PAGE_SIZE = 25;

export const ADMIN_IDS = Object.freeze({
  home: 'adm:home',
  search: 'adm:open:search',
  list: 'adm:list',
  rename: 'adm:open:rename',
  reset: 'adm:open:reset',
  delete: 'adm:open:delete',
  deleteChars: 'adm:open:delete-chars',
  pick: 'adm:pick',
  searchModal: 'adm:modal:search',
  renameModal: 'adm:modal:rename',
  resetModal: 'adm:modal:reset',
  deleteModal: 'adm:modal:delete',
  deleteCharsModal: 'adm:modal:delete-chars',
});

export const ADMIN_PREFIX = Object.freeze({
  list: 'adm:list:',
  detail: 'adm:detail:',
  renameOpen: 'adm:open:rename:',
  resetOpen: 'adm:open:reset:',
  blockOpen: 'adm:open:block:',
  verify: 'adm:verify:',
  unblock: 'adm:unblock:',
  unlink: 'adm:unlink:',
  askDelete: 'adm:ask-delete:',
  deleteConfirm: 'adm:delete-confirm:',
  askDeleteChars: 'adm:ask-delete-chars:',
  pickChar: 'adm:pick-char:',
  charsPage: 'adm:chars-page:',
  deleteCharConfirm: 'adm:delete-char-confirm:',
  renameModal: 'adm:modal:rename:',
  resetModal: 'adm:modal:reset:',
  blockModal: 'adm:modal:block:',
});

export const ADMIN_FIELDS = Object.freeze({
  searchUcp: 'adm_search_ucp',
  renameOld: 'adm_rename_old',
  renameNew: 'adm_rename_new',
  resetUcp: 'adm_reset_ucp',
  resetPassword: 'adm_reset_password',
  resetConfirm: 'adm_reset_confirm',
  deleteUcp: 'adm_delete_ucp',
  deleteCharsUcp: 'adm_delete_chars_ucp',
  blockReason: 'adm_block_reason',
});

const DANGER_COLOR = 0xed4245;

function truncate(text, max) {
  const value = String(text ?? '');
  return value.length > max ? `${value.slice(0, max - 1)}…` : value;
}

function modalTitle(brandName, suffix) {
  return truncate(`${brandName} — ${suffix}`, 45);
}

function ucpTextInput(customId, label, placeholder, { maxLength = UCP_MAX_LENGTH } = {}) {
  return new TextInputBuilder()
    .setCustomId(customId)
    .setLabel(truncate(label, 45))
    .setPlaceholder(truncate(placeholder, 100))
    .setStyle(TextInputStyle.Short)
    .setMinLength(UCP_MIN_LENGTH)
    .setMaxLength(maxLength)
    .setRequired(true);
}

function passwordTextInput(customId, label, placeholder) {
  return new TextInputBuilder()
    .setCustomId(customId)
    .setLabel(truncate(label, 45))
    .setPlaceholder(truncate(placeholder, 100))
    .setStyle(TextInputStyle.Short)
    .setMinLength(PASSWORD_MIN_LENGTH)
    .setMaxLength(PASSWORD_MAX_LENGTH)
    .setRequired(true);
}

export function buildAdminPanel(brandName, color) {
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`${brandName} — Panel Admin UCP`)
    .setDescription(
      [
        'Kelola akun UCP langsung dari Discord tanpa mengubah database secara manual.',
        '',
        '• **Cari UCP** — lihat detail akun, karakter, verifikasi, dan status blokir.',
        '• **Daftar UCP** — pilih UCP dari daftar untuk melihat detail.',
        '• **Ganti Nama** — ubah nama UCP di whitelists, player_ucp, dan karakter.',
        '• **Reset Sandi** — ganti kata sandi akun UCP.',
        '• **Hapus UCP** — hapus akun, whitelist, dan seluruh karakter UCP.',
        '• **Hapus Karakter** — hapus karakter yang terhubung ke nama UCP tanpa menghapus akun UCP.',
        '',
        'Semua aksi hanya untuk admin server dan tercatat di log bot.',
      ].join('\n'),
    )
    .setFooter({ text: 'Panel admin · aksi tertentu bersifat permanen' });

  const row1 = new ActionRowBuilder().addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.search).setLabel('Cari UCP').setStyle(ButtonStyle.Primary),
    new ButtonBuilder().setCustomId(ADMIN_IDS.list + ':0').setLabel('Daftar UCP').setStyle(ButtonStyle.Secondary),
  );
  const row2 = new ActionRowBuilder().addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.rename).setLabel('Ganti Nama').setStyle(ButtonStyle.Secondary),
    new ButtonBuilder().setCustomId(ADMIN_IDS.reset).setLabel('Reset Sandi').setStyle(ButtonStyle.Secondary),
    new ButtonBuilder()
      .setCustomId(ADMIN_IDS.deleteChars)
      .setLabel('Hapus Karakter')
      .setStyle(ButtonStyle.Danger),
    new ButtonBuilder().setCustomId(ADMIN_IDS.delete).setLabel('Hapus UCP').setStyle(ButtonStyle.Danger),
  );

  return { embeds: [embed], components: [row1, row2] };
}

export function buildAdminSearchModal(brandName) {
  return new ModalBuilder()
    .setCustomId(ADMIN_IDS.searchModal)
    .setTitle(modalTitle(brandName, 'Cari UCP'))
    .addComponents(
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.searchUcp, 'Nama UCP', 'Contoh: LeoPatra'),
      ),
    );
}

export function buildAdminRenameModal(brandName, ucp = null) {
  if (ucp) {
    return new ModalBuilder()
      .setCustomId(ADMIN_PREFIX.renameModal + ucp)
      .setTitle(modalTitle(brandName, 'Ganti Nama UCP'))
      .addComponents(
        new ActionRowBuilder().addComponents(
          ucpTextInput(ADMIN_FIELDS.renameNew, `Nama baru untuk ${ucp}`, 'Contoh: LeoPatra'),
        ),
      );
  }

  return new ModalBuilder()
    .setCustomId(ADMIN_IDS.renameModal)
    .setTitle(modalTitle(brandName, 'Ganti Nama UCP'))
    .addComponents(
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.renameOld, 'Nama UCP saat ini', 'Contoh: LeoPatra'),
      ),
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.renameNew, 'Nama UCP baru', 'Contoh: LeoPatraNew'),
      ),
    );
}

export function buildAdminResetModal(brandName, ucp = null) {
  const passwordRow = new ActionRowBuilder().addComponents(
    passwordTextInput(
      ADMIN_FIELDS.resetPassword,
      'Kata sandi baru',
      `${PASSWORD_MIN_LENGTH}-${PASSWORD_MAX_LENGTH} karakter`,
    ),
  );
  const confirmRow = new ActionRowBuilder().addComponents(
    passwordTextInput(
      ADMIN_FIELDS.resetConfirm,
      'Ulangi kata sandi baru',
      'Ketik ulang kata sandi baru',
    ),
  );

  if (ucp) {
    return new ModalBuilder()
      .setCustomId(ADMIN_PREFIX.resetModal + ucp)
      .setTitle(modalTitle(brandName, `Reset Sandi ${ucp}`))
      .addComponents(passwordRow, confirmRow);
  }

  return new ModalBuilder()
    .setCustomId(ADMIN_IDS.resetModal)
    .setTitle(modalTitle(brandName, 'Reset Sandi UCP'))
    .addComponents(
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.resetUcp, 'Nama UCP', 'Contoh: LeoPatra'),
      ),
      passwordRow,
      confirmRow,
    );
}

export function buildAdminDeleteModal(brandName) {
  return new ModalBuilder()
    .setCustomId(ADMIN_IDS.deleteModal)
    .setTitle(modalTitle(brandName, 'Hapus UCP'))
    .addComponents(
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.deleteUcp, 'Nama UCP yang akan dihapus', 'Contoh: LeoPatra'),
      ),
    );
}

export function buildAdminDeleteCharsModal(brandName) {
  return new ModalBuilder()
    .setCustomId(ADMIN_IDS.deleteCharsModal)
    .setTitle(modalTitle(brandName, 'Hapus Karakter UCP'))
    .addComponents(
      new ActionRowBuilder().addComponents(
        ucpTextInput(ADMIN_FIELDS.deleteCharsUcp, 'Nama UCP pemilik karakter', 'Contoh: LeoPatra'),
      ),
    );
}

export function buildAdminBlockModal(brandName, ucp) {
  return new ModalBuilder()
    .setCustomId(ADMIN_PREFIX.blockModal + ucp)
    .setTitle(modalTitle(brandName, `Blokir UCP ${ucp}`))
    .addComponents(
      new ActionRowBuilder().addComponents(
        new TextInputBuilder()
          .setCustomId(ADMIN_FIELDS.blockReason)
          .setLabel('Alasan blokir')
          .setPlaceholder('Contoh: pelanggaran aturan server')
          .setStyle(TextInputStyle.Short)
          .setMaxLength(128)
          .setRequired(true),
      ),
    );
}

function formatCharacters(characters, characterCount) {
  if (!characterCount) return 'Tidak ada';
  const names = characters.map((character) => character.Char_Name).filter(Boolean);
  const shown = names.slice(0, 10).map((name) => `\`${name}\``).join(', ');
  const rest = characterCount > 10 ? ', …' : '';
  return shown ? `${characterCount} karakter — ${shown}${rest}` : `${characterCount} karakter`;
}

export function buildAdminDetailMessage({ brandName, color, detail, notice = null }) {
  const { whitelist, account, characters = [], characterCount = 0 } = detail;
  const ucp = account?.account_ucp ?? whitelist?.whitelist_ucp ?? '-';
  const verified = whitelist ? Number(whitelist.verify) === -1 : false;
  const blocked = account ? Number(account.Blocked) === 1 : false;
  const discordId = whitelist?.discordid || '';

  const lines = [];
  if (notice) lines.push(`**${notice}**`, '');
  lines.push('Pilih aksi di bawah untuk mengelola UCP ini.');

  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`${brandName} — Detail UCP`)
    .setDescription(lines.join('\n'))
    .addFields(
      { name: 'Nama UCP', value: `\`${ucp}\``, inline: true },
      {
        name: 'Verifikasi',
        value: whitelist ? (verified ? 'Terverifikasi' : 'Belum verifikasi') : 'Tidak ada whitelist',
        inline: true,
      },
      { name: 'Blokir', value: account ? (blocked ? 'Diblokir' : 'Tidak') : '-', inline: true },
      {
        name: 'Discord',
        value: discordId ? `<@${discordId}> (\`${discordId}\`)` : 'Belum terhubung',
        inline: false,
      },
      {
        name: 'Akun player_ucp',
        value: account
          ? `ID #${account.account_id} · daftar ${account.Register_Date || '-'} · login terakhir ${account.Last_Login || '-'}`
          : 'Tidak ada di player_ucp',
        inline: false,
      },
      {
        name: 'Whitelist',
        value: whitelist
          ? `ID #${whitelist.whitelist_id} · tanggal ${whitelist.whitelist_date || '-'}`
          : 'Tidak ada di whitelists',
        inline: false,
      },
      { name: 'Karakter', value: formatCharacters(characters, characterCount), inline: false },
    );

  if (blocked) {
    embed.addFields({
      name: 'Detail blokir',
      value: truncate(
        `Alasan: ${account.Block_Reason || '-'} · Oleh: ${account.Block_AdminName || '-'} · Sejak: ${account.Block_IssuedDate || '-'}`,
        1024,
      ),
      inline: false,
    });
  }

  embed.setFooter({ text: 'Semua aksi admin tercatat di log bot.' });

  const row1 = new ActionRowBuilder().addComponents(
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.renameOpen + ucp)
      .setLabel('Ganti Nama')
      .setStyle(ButtonStyle.Secondary),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.resetOpen + ucp)
      .setLabel('Reset Sandi')
      .setStyle(ButtonStyle.Secondary),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.verify + ucp)
      .setLabel(verified ? 'Sudah Terverifikasi' : 'Verifikasi')
      .setStyle(ButtonStyle.Success)
      .setDisabled(!whitelist || verified),
    new ButtonBuilder()
      .setCustomId((blocked ? ADMIN_PREFIX.unblock : ADMIN_PREFIX.blockOpen) + ucp)
      .setLabel(blocked ? 'Buka Blokir' : 'Blokir')
      .setStyle(blocked ? ButtonStyle.Secondary : ButtonStyle.Danger)
      .setDisabled(!account),
  );

  const row2 = new ActionRowBuilder().addComponents(
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.unlink + ucp)
      .setLabel('Lepas Discord')
      .setStyle(ButtonStyle.Secondary)
      .setDisabled(!discordId),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.askDeleteChars + ucp)
      .setLabel('Hapus Karakter')
      .setStyle(ButtonStyle.Danger)
      .setDisabled(characterCount === 0),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.askDelete + ucp)
      .setLabel('Hapus UCP')
      .setStyle(ButtonStyle.Danger),
    new ButtonBuilder().setCustomId(ADMIN_IDS.home).setLabel('Panel Utama').setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row1, row2] };
}

export function buildAdminDeleteConfirm({ brandName, detail }) {
  const { whitelist, account, characters = [], characterCount = 0 } = detail;
  const ucp = account?.account_ucp ?? whitelist?.whitelist_ucp ?? '-';
  const discordId = whitelist?.discordid || '';

  const embed = new EmbedBuilder()
    .setColor(DANGER_COLOR)
    .setTitle(`${brandName} — Konfirmasi Hapus UCP`)
    .setDescription(
      `Kamu akan menghapus **permanen** UCP \`${ucp}\`. Semua data berikut akan dihapus dari database dan tidak dapat dibatalkan.`,
    )
    .addFields(
      { name: 'Akun player_ucp', value: account ? `ID #${account.account_id}` : 'Tidak ada', inline: true },
      { name: 'Whitelist', value: whitelist ? `ID #${whitelist.whitelist_id}` : 'Tidak ada', inline: true },
      { name: 'Discord', value: discordId ? `<@${discordId}>` : 'Belum terhubung', inline: false },
      { name: 'Karakter ikut dihapus', value: formatCharacters(characters, characterCount), inline: false },
    )
    .setFooter({ text: 'Klik "Ya, Hapus Permanen" untuk melanjutkan.' });

  const row = new ActionRowBuilder().addComponents(
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.deleteConfirm + ucp)
      .setLabel('Ya, Hapus Permanen')
      .setStyle(ButtonStyle.Danger),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.detail + ucp)
      .setLabel('Batal')
      .setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row] };
}

export function buildAdminDeleteResult({ brandName, result }) {
  const embed = new EmbedBuilder()
    .setColor(DANGER_COLOR)
    .setTitle(`${brandName} — UCP Dihapus`)
    .setDescription(`UCP **${result.ucp}** berhasil dihapus permanen.`)
    .addFields(
      { name: 'player_ucp', value: result.hadAccount ? 'Dihapus' : 'Tidak ada', inline: true },
      { name: 'whitelists', value: result.hadWhitelist ? 'Dihapus' : 'Tidak ada', inline: true },
      { name: 'Karakter dihapus', value: String(result.deletedCharacters ?? 0), inline: true },
    )
    .setFooter({ text: 'Aksi admin tercatat di log bot.' });

  const row = new ActionRowBuilder().addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.home).setLabel('Panel Utama').setStyle(ButtonStyle.Secondary),
    new ButtonBuilder().setCustomId(ADMIN_IDS.list + ':0').setLabel('Daftar UCP').setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row] };
}

export function buildAdminCharPicker({
  brandName,
  color,
  ucp,
  characters = [],
  characterCount = 0,
  page = 0,
  totalPages = 1,
  hasAccount = false,
}) {
  const pageInfo = totalPages > 1 ? ` · Halaman **${page + 1}/${totalPages}**` : '';
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`${brandName} — Pilih Karakter`)
    .setDescription(
      `Karakter yang terhubung ke UCP \`${ucp}\` lewat \`player_characters.Char_UCP\`${pageInfo}.\n` +
        `Total **${characterCount}** karakter. Pilih **satu** karakter dari menu di bawah untuk dihapus.`,
    )
    .setFooter({ text: 'Hanya karakter yang dipilih yang akan dihapus.' });

  const components = [];
  if (characters.length > 0) {
    const options = characters.map((character) => ({
      label: truncate(character.Char_Name, 100),
      description: truncate(
        `pID #${character.pID} · Level ${Number(character.Char_Level) || 0} · UCP ${character.Char_UCP ?? ucp}`,
        100,
      ),
      value: String(character.pID).slice(0, 100),
    }));
    const select = new StringSelectMenuBuilder()
      .setCustomId(ADMIN_PREFIX.pickChar + ucp)
      .setPlaceholder('Pilih karakter yang akan dihapus')
      .addOptions(options);
    components.push(new ActionRowBuilder().addComponents(select));
  }

  const navRow = new ActionRowBuilder();
  if (totalPages > 1) {
    navRow.addComponents(
      new ButtonBuilder()
        .setCustomId(`${ADMIN_PREFIX.charsPage}${ucp}:${Math.max(page - 1, 0)}`)
        .setLabel('Sebelumnya')
        .setStyle(ButtonStyle.Secondary)
        .setDisabled(page <= 0),
      new ButtonBuilder()
        .setCustomId(`${ADMIN_PREFIX.charsPage}${ucp}:${Math.min(page + 1, totalPages - 1)}`)
        .setLabel('Berikutnya')
        .setStyle(ButtonStyle.Secondary)
        .setDisabled(page >= totalPages - 1),
    );
  }
  if (hasAccount) {
    navRow.addComponents(
      new ButtonBuilder()
        .setCustomId(ADMIN_PREFIX.detail + ucp)
        .setLabel('Kembali ke Detail')
        .setStyle(ButtonStyle.Secondary),
    );
  }
  navRow.addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.home).setLabel('Panel Utama').setStyle(ButtonStyle.Secondary),
  );
  components.push(navRow);

  return { embeds: [embed], components };
}

export function buildAdminDeleteCharConfirm({ brandName, ucp, character }) {
  const embed = new EmbedBuilder()
    .setColor(DANGER_COLOR)
    .setTitle(`${brandName} — Konfirmasi Hapus Karakter`)
    .setDescription(
      `Kamu akan menghapus karakter \`${character.Char_Name}\` (pID #${character.pID}) milik UCP \`${ucp}\`.\n` +
        'Hanya karakter ini yang dihapus; akun UCP dan whitelist **tidak** ikut dihapus. Tindakan ini tidak dapat dibatalkan.',
    )
    .addFields(
      { name: 'Nama Karakter', value: `\`${character.Char_Name}\``, inline: true },
      { name: 'pID', value: `#${character.pID}`, inline: true },
      { name: 'Level', value: String(Number(character.Char_Level) || 0), inline: true },
      { name: 'Char_UCP', value: `\`${character.Char_UCP ?? ucp}\``, inline: true },
      { name: 'Terdaftar', value: character.Char_RegisterDate || '-', inline: true },
      { name: 'Login terakhir', value: character.Char_LastLogin || '-', inline: true },
    )
    .setFooter({ text: 'Klik "Ya, Hapus Karakter" untuk melanjutkan.' });

  const row = new ActionRowBuilder().addComponents(
    new ButtonBuilder()
      .setCustomId(`${ADMIN_PREFIX.deleteCharConfirm}${ucp}:${character.pID}`)
      .setLabel('Ya, Hapus Karakter')
      .setStyle(ButtonStyle.Danger),
    new ButtonBuilder()
      .setCustomId(ADMIN_PREFIX.askDeleteChars + ucp)
      .setLabel('Batal')
      .setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row] };
}

export function buildAdminDeleteCharResult({
  brandName,
  result,
  remainingCharacters = 0,
  hasAccount = false,
}) {
  const embed = new EmbedBuilder()
    .setColor(DANGER_COLOR)
    .setTitle(`${brandName} — Karakter Dihapus`)
    .setDescription(
      `Karakter **${result.characterName}** (pID #${result.pID}) milik UCP **${result.ucp}** berhasil dihapus. Akun UCP dan whitelist tidak diubah.`,
    )
    .addFields(
      { name: 'Nama UCP', value: `\`${result.ucp}\``, inline: true },
      {
        name: 'Karakter dihapus',
        value: truncate(`\`${result.characterName}\` (pID #${result.pID})`, 1024),
        inline: true,
      },
      { name: 'Sisa karakter UCP', value: String(remainingCharacters), inline: true },
    )
    .setFooter({ text: 'Aksi admin tercatat di log bot.' });

  const row = new ActionRowBuilder();
  if (remainingCharacters > 0) {
    row.addComponents(
      new ButtonBuilder()
        .setCustomId(ADMIN_PREFIX.askDeleteChars + result.ucp)
        .setLabel('Hapus Karakter Lain')
        .setStyle(ButtonStyle.Danger),
    );
  }
  if (hasAccount) {
    row.addComponents(
      new ButtonBuilder()
        .setCustomId(ADMIN_PREFIX.detail + result.ucp)
        .setLabel('Kembali ke Detail')
        .setStyle(ButtonStyle.Secondary),
    );
  }
  row.addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.home).setLabel('Panel Utama').setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row] };
}

export function buildAdminListMessage({ brandName, color, rows, page, pageSize, total, totalPages }) {
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`${brandName} — Daftar UCP`)
    .setDescription(
      total > 0
        ? `Total **${total}** UCP · Halaman **${page + 1}/${totalPages}**\nPilih UCP dari menu di bawah untuk melihat detail dan aksi admin.`
        : 'Belum ada UCP yang terdaftar di whitelists.',
    )
    .setFooter({ text: 'Hanya menampilkan data whitelists dan player_ucp.' });

  const components = [];
  if (rows.length > 0) {
    const options = rows.map((row) => {
      const bits = [];
      if (row.whitelist_id) {
        bits.push(Number(row.verify) === -1 ? 'Terverifikasi' : 'Belum verifikasi');
      } else {
        bits.push('Tanpa whitelist');
      }
      if (row.account_id) {
        if (Number(row.Blocked) === 1) bits.push('Diblokir');
      } else {
        bits.push('Tanpa akun');
      }
      bits.push(row.discordid ? 'Discord terhubung' : 'Discord kosong');
      bits.push(`${Number(row.characters) || 0} karakter`);
      return {
        label: truncate(row.ucp, 100),
        description: truncate(bits.join(' · '), 100),
        value: truncate(row.ucp, 100),
      };
    });

    const select = new StringSelectMenuBuilder()
      .setCustomId(ADMIN_IDS.pick)
      .setPlaceholder('Pilih UCP untuk melihat detail')
      .addOptions(options);
    components.push(new ActionRowBuilder().addComponents(select));
  }

  const navRow = new ActionRowBuilder();
  if (totalPages > 1) {
    navRow.addComponents(
      new ButtonBuilder()
        .setCustomId(ADMIN_PREFIX.list + Math.max(page - 1, 0))
        .setLabel('Sebelumnya')
        .setStyle(ButtonStyle.Secondary)
        .setDisabled(page <= 0),
      new ButtonBuilder()
        .setCustomId(ADMIN_PREFIX.list + Math.min(page + 1, totalPages - 1))
        .setLabel('Berikutnya')
        .setStyle(ButtonStyle.Secondary)
        .setDisabled(page >= totalPages - 1),
    );
  }
  navRow.addComponents(
    new ButtonBuilder().setCustomId(ADMIN_IDS.home).setLabel('Panel Utama').setStyle(ButtonStyle.Secondary),
  );
  components.push(navRow);

  return { embeds: [embed], components };
}
