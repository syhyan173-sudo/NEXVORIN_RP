import {
  ActionRowBuilder,
  ButtonBuilder,
  ButtonStyle,
  EmbedBuilder,
  ModalBuilder,
  TextInputBuilder,
  TextInputStyle,
} from 'discord.js';
import { PASSWORD_MAX_LENGTH, PASSWORD_MIN_LENGTH, UCP_MAX_LENGTH, UCP_MIN_LENGTH } from '../../validators/ucp.js';

export const PANEL_BUTTON_IDS = Object.freeze({
  register: 'ucp:register',
  check: 'ucp:check',
  resend: 'ucp:resend',
  forgot: 'ucp:forgot-password',
});

export const REGISTER_MODAL_ID = 'ucp:register-modal';
export const FORGOT_MODAL_ID = 'ucp:forgot-modal';

export const REGISTER_FIELD_IDS = Object.freeze({
  name: 'ucp_name',
  password: 'ucp_password',
  passwordConfirm: 'ucp_password_confirm',
});

export const FORGOT_FIELD_IDS = Object.freeze({
  password: 'forgot_new_password',
  passwordConfirm: 'forgot_password_confirm',
});

export function buildPanel(brandName, color) {
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`${brandName} — Registrasi UCP`)
    .setDescription(
      [
        'Buat akun UCP kamu langsung dari Discord.',
        '',
        '**Cara daftar:**',
        '1. Klik **Daftar UCP**.',
        `2. Masukkan nama UCP tanpa spasi atau underscore (contoh: \`LeoPatra\`), ${UCP_MIN_LENGTH}–${UCP_MAX_LENGTH} karakter.`,
        `3. Buat kata sandi ${PASSWORD_MIN_LENGTH}–${PASSWORD_MAX_LENGTH} karakter.`,
        '4. Cek DM Discord kamu untuk menerima kode verifikasi.',
        '5. Di game, masuk menggunakan nama UCP tersebut. Masukkan kode verifikasi dari DM terlebih dahulu, lalu login menggunakan password yang kamu buat.',
        '',
        'Pastikan kamu mengizinkan DM dari anggota server ini.',
        '',
        '**Lupa kata sandi?**',
        'Klik **Lupa Sandi**, lalu masukkan kata sandi baru. Fitur ini hanya untuk akun Discord yang sudah terdaftar UCP-nya.',
      ].join('\n'),
    )
    .setFooter({ text: 'Gunakan tombol di bawah untuk memulai.' });

  const row = new ActionRowBuilder().addComponents(
    new ButtonBuilder().setCustomId(PANEL_BUTTON_IDS.register).setLabel('Daftar UCP').setStyle(ButtonStyle.Success),
    new ButtonBuilder().setCustomId(PANEL_BUTTON_IDS.check).setLabel('Check UCP').setStyle(ButtonStyle.Secondary),
    new ButtonBuilder().setCustomId(PANEL_BUTTON_IDS.resend).setLabel('Resend Code').setStyle(ButtonStyle.Secondary),
    new ButtonBuilder().setCustomId(PANEL_BUTTON_IDS.forgot).setLabel('Lupa Sandi').setStyle(ButtonStyle.Secondary),
  );

  return { embeds: [embed], components: [row] };
}

export function buildRegisterModal(brandName) {
  const nameInput = new TextInputBuilder()
    .setCustomId(REGISTER_FIELD_IDS.name)
    .setLabel('Nama UCP')
    .setPlaceholder('Contoh: LeoPatra')
    .setStyle(TextInputStyle.Short)
    .setMinLength(UCP_MIN_LENGTH)
    .setMaxLength(UCP_MAX_LENGTH)
    .setRequired(true);

  const passwordInput = new TextInputBuilder()
    .setCustomId(REGISTER_FIELD_IDS.password)
    .setLabel('Kata sandi')
    .setPlaceholder(`${PASSWORD_MIN_LENGTH}-${PASSWORD_MAX_LENGTH} karakter`)
    .setStyle(TextInputStyle.Short)
    .setMinLength(PASSWORD_MIN_LENGTH)
    .setMaxLength(PASSWORD_MAX_LENGTH)
    .setRequired(true);

  const confirmInput = new TextInputBuilder()
    .setCustomId(REGISTER_FIELD_IDS.passwordConfirm)
    .setLabel('Ulangi kata sandi')
    .setPlaceholder('Ketik ulang kata sandi')
    .setStyle(TextInputStyle.Short)
    .setMinLength(PASSWORD_MIN_LENGTH)
    .setMaxLength(PASSWORD_MAX_LENGTH)
    .setRequired(true);

  return new ModalBuilder()
    .setCustomId(REGISTER_MODAL_ID)
    .setTitle(`${brandName} — Daftar UCP`)
    .addComponents(
      new ActionRowBuilder().addComponents(nameInput),
      new ActionRowBuilder().addComponents(passwordInput),
      new ActionRowBuilder().addComponents(confirmInput),
    );
}

export function buildForgotPasswordModal(brandName) {
  const passwordInput = new TextInputBuilder()
    .setCustomId(FORGOT_FIELD_IDS.password)
    .setLabel('Kata sandi baru')
    .setPlaceholder(`${PASSWORD_MIN_LENGTH}-${PASSWORD_MAX_LENGTH} karakter`)
    .setStyle(TextInputStyle.Short)
    .setMinLength(PASSWORD_MIN_LENGTH)
    .setMaxLength(PASSWORD_MAX_LENGTH)
    .setRequired(true);

  const confirmInput = new TextInputBuilder()
    .setCustomId(FORGOT_FIELD_IDS.passwordConfirm)
    .setLabel('Ulangi kata sandi baru')
    .setPlaceholder('Ketik ulang kata sandi baru')
    .setStyle(TextInputStyle.Short)
    .setMinLength(PASSWORD_MIN_LENGTH)
    .setMaxLength(PASSWORD_MAX_LENGTH)
    .setRequired(true);

  return new ModalBuilder()
    .setCustomId(FORGOT_MODAL_ID)
    .setTitle(`${brandName} — Lupa Sandi`)
    .addComponents(
      new ActionRowBuilder().addComponents(passwordInput),
      new ActionRowBuilder().addComponents(confirmInput),
    );
}

export function buildPasswordResetDm({ brandName, color, ucp }) {
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`Kata Sandi UCP ${brandName} Direset`)
    .setDescription(
      [
        `Kata sandi untuk UCP **${ucp}** berhasil direset melalui Discord.`,
        '',
        'Silakan login di game menggunakan kata sandi baru yang kamu buat.',
        'Jika kamu tidak merasa melakukan reset, segera hubungi admin.',
      ].join('\n'),
    )
    .addFields({ name: 'Nama UCP', value: `\`${ucp}\``, inline: true })
    .setFooter({ text: 'Kata sandi baru tidak pernah ditampilkan di Discord.' });

  return { embeds: [embed] };
}

export function buildVerificationDm({ brandName, color, ucp, code }) {
  const embed = new EmbedBuilder()
    .setColor(color)
    .setTitle(`Verifikasi UCP ${brandName}`)
    .setDescription(
      [
        `Halo, akun UCP **${ucp}** berhasil dibuat.`,
        '',
        '**Kode verifikasi kamu:**',
        `\`\`\`\n${code}\n\`\`\``,
        'Di game, masuk menggunakan nama UCP di atas, masukkan kode verifikasi ini, lalu login menggunakan password yang kamu buat.',
      ].join('\n'),
    )
    .addFields({ name: 'Nama UCP', value: `\`${ucp}\``, inline: true })
    .setFooter({ text: 'Jangan bagikan kode ini kepada siapa pun.' });

  return { embeds: [embed] };
}

export function buildCheckMessage({ brandName, color, account, discordId }) {
  const embed = new EmbedBuilder().setColor(color).setTitle(`${brandName} — Status UCP`);

  if (!account) {
    embed
      .setDescription('Kamu belum terdaftar. Klik tombol **Daftar UCP** pada panel untuk membuat akun.')
      .setFooter({ text: 'Kode verifikasi tidak pernah ditampilkan di sini.' });
    return { embeds: [embed] };
  }

  const ucp = account.account_ucp ?? account.whitelist_ucp;
  let status;
  let description;

  if (!account.account_id) {
    status = 'Belum ada akun UCP';
    description = 'Data whitelist ditemukan, tetapi akun UCP belum lengkap. Silakan hubungi admin.';
  } else if (Number(account.verify) !== -1) {
    status = 'Menunggu verifikasi';
    description =
      'Akun UCP sudah dibuat dan masih menunggu verifikasi. Di game, masukkan kode verifikasi dari DM Discord terlebih dahulu, lalu login menggunakan password yang kamu buat.';
  } else {
    status = 'Terverifikasi';
    description = 'Akun UCP sudah terverifikasi. Kamu bisa langsung login di game menggunakan password yang kamu buat.';
  }

  embed.setDescription(description).addFields(
    { name: 'Nama UCP', value: `\`${ucp}\``, inline: true },
    { name: 'Status', value: status, inline: true },
    { name: 'Tanggal daftar', value: account.Register_Date || '-', inline: true },
    { name: 'Discord', value: `\`${discordId}\``, inline: false },
  );

  if (Number(account.Blocked) === 1) {
    embed.addFields({ name: 'Peringatan', value: 'Akun UCP sedang diblokir.' });
  }

  embed.setFooter({ text: 'Kode verifikasi tidak pernah ditampilkan di sini.' });
  return { embeds: [embed] };
}
