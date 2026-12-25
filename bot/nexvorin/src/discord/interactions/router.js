import { MessageFlags, PermissionFlagsBits } from 'discord.js';
import { generateVerificationCode } from '../../services/codeService.js';
import { hashPassword } from '../../services/passwordService.js';
import { hasAdminPanelAccess, memberRoleIdsOf } from '../adminAccess.js';
import {
  UCP_ERROR_MESSAGES,
  UcpError,
  adminResetPassword,
  deleteUcp,
  deleteUcpCharacter,
  getAccountByDiscordId,
  getUcpCharacter,
  getUcpCharacters,
  getUcpDetail,
  linkLegacyUcp,
  listUcps,
  registerUcp,
  renameUcp,
  resetPassword,
  resendVerificationCode,
  revertResend,
  rollbackRegistration,
  setUcpBlocked,
  unlinkDiscord,
  verifyUcp,
} from '../../services/ucpService.js';
import { validatePassword, validateUcpName } from '../../validators/ucp.js';
import {
  ADMIN_FIELDS,
  ADMIN_IDS,
  ADMIN_PAGE_SIZE,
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
} from '../ui/adminPanel.js';
import {
  FORGOT_FIELD_IDS,
  FORGOT_MODAL_ID,
  PANEL_BUTTON_IDS,
  REGISTER_FIELD_IDS,
  REGISTER_MODAL_ID,
  buildCheckMessage,
  buildForgotPasswordModal,
  buildPanel,
  buildPasswordResetDm,
  buildRegisterModal,
  buildVerificationDm,
} from '../ui/panel.js';

const EPHEMERAL = MessageFlags.Ephemeral;
const NO_MENTIONS = { parse: [] };

function cooldownMessage(remaining, action) {
  return `Tunggu ${remaining} detik sebelum ${action} lagi.`;
}

function dmFailedMessage() {
  return 'DM tidak dapat dikirim. Aktifkan Direct Messages dari anggota server ini, lalu coba lagi.';
}

function handleUcpError(error) {
  if (error instanceof UcpError) return UCP_ERROR_MESSAGES[error.code] ?? error.message;
  throw error;
}

export function createInteractionRouter({ config, logger, cooldowns }) {
  async function handlePanel(interaction) {
    if (interaction.channelId !== config.discord.panelChannelId) {
      await interaction.reply({
        content: 'Command ini hanya dapat digunakan di channel panel UCP yang sudah ditentukan.',
        flags: EPHEMERAL,
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    const key = `panel:${interaction.user.id}`;
    const remaining = cooldowns.remainingSeconds(key);
    if (remaining > 0) {
      await interaction.reply({
        content: cooldownMessage(remaining, 'membuka panel'),
        flags: EPHEMERAL,
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    await interaction.reply({ ...buildPanel(config.brand.name, config.brand.color), allowedMentions: NO_MENTIONS });
    cooldowns.start(key, config.cooldown.panelSeconds);
  }

  async function handleRegisterButton(interaction) {
    await interaction.showModal(buildRegisterModal(config.brand.name));
  }

  async function handleRegisterModal(interaction) {
    await interaction.deferReply({ flags: EPHEMERAL });

    const nameResult = validateUcpName(interaction.fields.getTextInputValue(REGISTER_FIELD_IDS.name));
    if (!nameResult.ok) {
      await interaction.editReply({ content: nameResult.error, allowedMentions: NO_MENTIONS });
      return;
    }

    const passwordResult = validatePassword(
      interaction.fields.getTextInputValue(REGISTER_FIELD_IDS.password),
      interaction.fields.getTextInputValue(REGISTER_FIELD_IDS.passwordConfirm),
    );
    if (!passwordResult.ok) {
      await interaction.editReply({ content: passwordResult.error, allowedMentions: NO_MENTIONS });
      return;
    }

    const key = `register:${interaction.user.id}`;
    const remaining = cooldowns.remainingSeconds(key);
    if (remaining > 0) {
      await interaction.editReply({
        content: cooldownMessage(remaining, 'mendaftar'),
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    const ucp = nameResult.value;
    const code = generateVerificationCode();
    const passwordHash = await hashPassword(passwordResult.value, config.security.bcryptCost);

    let registration;
    try {
      registration = await registerUcp({
        discordId: interaction.user.id,
        ucp,
        passwordHash,
        code,
        maxUcpPerDiscord: config.security.maxUcpPerDiscord,
      });
    } catch (error) {
      await interaction.editReply({ content: handleUcpError(error), allowedMentions: NO_MENTIONS });
      return;
    }

    try {
      await interaction.user.send(
        buildVerificationDm({ brandName: config.brand.name, color: config.brand.color, ucp, code }),
      );
    } catch (error) {
      logger.warn('DM verifikasi gagal dikirim saat registrasi.', {
        discordId: interaction.user.id,
        ucp,
        error,
      });
      try {
        await rollbackRegistration(registration);
      } catch (rollbackError) {
        logger.error('Gagal membatalkan registrasi setelah DM gagal.', {
          discordId: interaction.user.id,
          ucp,
          error: rollbackError,
        });
      }
      await interaction.editReply({ content: dmFailedMessage(), allowedMentions: NO_MENTIONS });
      return;
    }

    cooldowns.start(key, config.cooldown.registerSeconds);
    logger.info('Registrasi UCP berhasil.', { discordId: interaction.user.id, ucp });
    await interaction.editReply({
      content: `Registrasi UCP **${ucp}** berhasil. Kode verifikasi telah dikirim ke DM Discord kamu. Di game, masukkan kode tersebut terlebih dahulu, lalu login menggunakan password yang kamu buat.`,
      allowedMentions: NO_MENTIONS,
    });
  }

  async function handleCheckButton(interaction) {
    await interaction.deferReply({ flags: EPHEMERAL });

    const key = `check:${interaction.user.id}`;
    const remaining = cooldowns.remainingSeconds(key);
    if (remaining > 0) {
      await interaction.editReply({
        content: cooldownMessage(remaining, 'mengecek UCP'),
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    const account = await getAccountByDiscordId(interaction.user.id);
    const payload = buildCheckMessage({
      brandName: config.brand.name,
      color: config.brand.color,
      account,
      discordId: interaction.user.id,
    });
    await interaction.editReply({ ...payload, allowedMentions: NO_MENTIONS });
    cooldowns.start(key, config.cooldown.checkSeconds);
  }

  async function handleResendButton(interaction) {
    await interaction.deferReply({ flags: EPHEMERAL });

    const key = `resend:${interaction.user.id}`;
    const remaining = cooldowns.remainingSeconds(key);
    if (remaining > 0) {
      await interaction.editReply({
        content: cooldownMessage(remaining, 'meminta kode baru'),
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    const code = generateVerificationCode();
    let result;
    try {
      result = await resendVerificationCode({ discordId: interaction.user.id, code });
    } catch (error) {
      await interaction.editReply({ content: handleUcpError(error), allowedMentions: NO_MENTIONS });
      return;
    }

    try {
      await interaction.user.send(
        buildVerificationDm({ brandName: config.brand.name, color: config.brand.color, ucp: result.ucp, code }),
      );
    } catch (error) {
      logger.warn('DM verifikasi gagal dikirim saat resend.', {
        discordId: interaction.user.id,
        ucp: result.ucp,
        error,
      });
      try {
        await revertResend(result);
      } catch (revertError) {
        logger.error('Gagal mengembalikan kode verifikasi lama.', {
          discordId: interaction.user.id,
          ucp: result.ucp,
          error: revertError,
        });
      }
      await interaction.editReply({ content: dmFailedMessage(), allowedMentions: NO_MENTIONS });
      return;
    }

    cooldowns.start(key, config.cooldown.resendSeconds);
    logger.info('Kode verifikasi dikirim ulang.', { discordId: interaction.user.id, ucp: result.ucp });
    await interaction.editReply({
      content: `Kode verifikasi baru untuk UCP **${result.ucp}** telah dikirim ke DM Discord kamu. Kode lama sudah tidak berlaku.`,
      allowedMentions: NO_MENTIONS,
    });
  }

  async function handleForgotButton(interaction) {
    await interaction.showModal(buildForgotPasswordModal(config.brand.name));
  }

  async function handleForgotModal(interaction) {
    await interaction.deferReply({ flags: EPHEMERAL });

    const passwordResult = validatePassword(
      interaction.fields.getTextInputValue(FORGOT_FIELD_IDS.password),
      interaction.fields.getTextInputValue(FORGOT_FIELD_IDS.passwordConfirm),
    );
    if (!passwordResult.ok) {
      await interaction.editReply({ content: passwordResult.error, allowedMentions: NO_MENTIONS });
      return;
    }

    const key = `reset:${interaction.user.id}`;
    const remaining = cooldowns.remainingSeconds(key);
    if (remaining > 0) {
      await interaction.editReply({
        content: cooldownMessage(remaining, 'mereset kata sandi'),
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    const passwordHash = await hashPassword(passwordResult.value, config.security.bcryptCost);

    let result;
    try {
      result = await resetPassword({ discordId: interaction.user.id, passwordHash });
    } catch (error) {
      await interaction.editReply({ content: handleUcpError(error), allowedMentions: NO_MENTIONS });
      return;
    }

    cooldowns.start(key, config.cooldown.resetSeconds);
    logger.info('Kata sandi UCP direset.', { discordId: interaction.user.id, ucp: result.ucp });

    try {
      await interaction.user.send(
        buildPasswordResetDm({ brandName: config.brand.name, color: config.brand.color, ucp: result.ucp }),
      );
    } catch (error) {
      logger.warn('DM notifikasi reset kata sandi gagal dikirim.', {
        discordId: interaction.user.id,
        ucp: result.ucp,
        error,
      });
    }

    await interaction.editReply({
      content: `Kata sandi UCP **${result.ucp}** berhasil direset. Silakan login di game menggunakan kata sandi baru.`,
      allowedMentions: NO_MENTIONS,
    });
  }

  async function handleLinkUcp(interaction) {
    if (!interaction.memberPermissions?.has(PermissionFlagsBits.Administrator)) {
      await interaction.reply({
        content: 'Command ini hanya dapat digunakan oleh admin server.',
        flags: EPHEMERAL,
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    await interaction.deferReply({ flags: EPHEMERAL });

    const nameResult = validateUcpName(interaction.options.getString('ucp', true));
    if (!nameResult.ok) {
      await interaction.editReply({ content: nameResult.error, allowedMentions: NO_MENTIONS });
      return;
    }

    const targetUser = interaction.options.getUser('member', true);
    if (targetUser.bot) {
      await interaction.editReply({
        content: 'UCP tidak dapat dihubungkan ke akun bot.',
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    try {
      await interaction.guild.members.fetch(targetUser.id);
    } catch {
      await interaction.editReply({
        content: 'Member tersebut tidak ditemukan di server ini.',
        allowedMentions: NO_MENTIONS,
      });
      return;
    }

    let result;
    try {
      result = await linkLegacyUcp({
        ucp: nameResult.value,
        discordId: targetUser.id,
        maxUcpPerDiscord: config.security.maxUcpPerDiscord,
      });
    } catch (error) {
      await interaction.editReply({ content: handleUcpError(error), allowedMentions: NO_MENTIONS });
      return;
    }

    logger.info('UCP lama dihubungkan ke Discord.', {
      adminDiscordId: interaction.user.id,
      discordId: targetUser.id,
      ucp: result.ucp,
    });

    const content = result.alreadyLinked
      ? `UCP **${result.ucp}** sudah terhubung ke <@${targetUser.id}>.`
      : `UCP **${result.ucp}** berhasil dihubungkan ke <@${targetUser.id}>. Pemilik sekarang bisa klik **Lupa Sandi** di panel untuk membuat kata sandi baru.`;
    await interaction.editReply({ content, allowedMentions: NO_MENTIONS });
  }

  function isValidUcpTarget(value) {
    return typeof value === 'string' && /^[A-Za-z][A-Za-z0-9]{2,19}$/.test(value);
  }

  async function collectMemberRoleInfo(interaction) {
    const member = interaction.member;
    const roleIds = memberRoleIdsOf(member);
    if (roleIds.length === 0) return { roleIds, roleNames: [] };

    if (member?.roles && !Array.isArray(member.roles) && member.roles.cache) {
      const roleNames = [...member.roles.cache.values()].map((role) => role.name);
      return { roleIds, roleNames };
    }

    if (config.discord.adminPanelRoleIds.length > 0) return { roleIds, roleNames: [] };

    const guild = interaction.guild;
    if (!guild) return { roleIds, roleNames: [] };

    const roleNames = [];
    for (const id of roleIds) {
      let role = guild.roles.cache.get(id);
      if (!role) {
        try {
          role = await guild.roles.fetch(id);
        } catch {
          role = null;
        }
      }
      if (role) roleNames.push(role.name);
    }
    return { roleIds, roleNames };
  }

  async function requireAdmin(interaction) {
    const { roleIds, roleNames } = await collectMemberRoleInfo(interaction);
    const allowed = hasAdminPanelAccess({
      roleIds,
      roleNames,
      allowedRoleIds: config.discord.adminPanelRoleIds,
      allowedRoleNames: config.discord.adminPanelRoleNames,
    });
    if (allowed) return true;

    const payload = {
      content: 'Panel ini hanya dapat digunakan oleh role Owner, Founder, atau Developer.',
      flags: EPHEMERAL,
      allowedMentions: NO_MENTIONS,
    };
    if (interaction.deferred || interaction.replied) await interaction.followUp(payload);
    else await interaction.reply(payload);
    return false;
  }

  async function handleAdminAction(interaction, work, { defer = 'update' } = {}) {
    if (!(await requireAdmin(interaction))) return;
    if (defer === 'update') await interaction.deferUpdate();
    else await interaction.deferReply({ flags: EPHEMERAL });

    try {
      const payload = await work();
      await interaction.editReply({ ...payload, allowedMentions: NO_MENTIONS });
    } catch (error) {
      if (error instanceof UcpError) {
        await interaction.editReply({ content: handleUcpError(error), allowedMentions: NO_MENTIONS });
        return;
      }
      throw error;
    }
  }

  async function handleAdminOpenModal(interaction, buildModal) {
    if (!(await requireAdmin(interaction))) return;
    await interaction.showModal(buildModal());
  }

  async function handleAdminOpenContextModal(interaction, rawUcp, buildModal) {
    if (!(await requireAdmin(interaction))) return;
    const ucp = String(rawUcp ?? '').trim();
    if (!isValidUcpTarget(ucp)) {
      await interaction.reply({
        content: 'Target UCP tidak valid.',
        flags: EPHEMERAL,
        allowedMentions: NO_MENTIONS,
      });
      return;
    }
    await interaction.showModal(buildModal(ucp));
  }

  async function adminDetailPayload(ucp, notice = null) {
    const detail = await getUcpDetail(ucp);
    if (!detail) {
      return { content: notice ?? `UCP **${ucp}** tidak ditemukan.` };
    }
    return buildAdminDetailMessage({
      brandName: config.brand.name,
      color: config.brand.color,
      detail,
      notice,
    });
  }

  async function handleAdminPanel(interaction) {
    if (!(await requireAdmin(interaction))) return;
    await interaction.reply({
      ...buildAdminPanel(config.brand.name, config.brand.color),
      flags: EPHEMERAL,
      allowedMentions: NO_MENTIONS,
    });
  }

  async function handleAdminHome(interaction) {
    await handleAdminAction(interaction, async () => buildAdminPanel(config.brand.name, config.brand.color));
  }

  async function handleAdminOpenSearch(interaction) {
    await handleAdminOpenModal(interaction, () => buildAdminSearchModal(config.brand.name));
  }

  async function handleAdminOpenRename(interaction) {
    await handleAdminOpenModal(interaction, () => buildAdminRenameModal(config.brand.name));
  }

  async function handleAdminOpenReset(interaction) {
    await handleAdminOpenModal(interaction, () => buildAdminResetModal(config.brand.name));
  }

  async function handleAdminOpenDelete(interaction) {
    await handleAdminOpenModal(interaction, () => buildAdminDeleteModal(config.brand.name));
  }

  async function handleAdminOpenDeleteChars(interaction) {
    await handleAdminOpenModal(interaction, () => buildAdminDeleteCharsModal(config.brand.name));
  }

  async function handleAdminList(interaction, rawPage) {
    await handleAdminAction(interaction, async () => {
      const page = Number.isInteger(rawPage) ? rawPage : 0;
      const list = await listUcps({ page, pageSize: ADMIN_PAGE_SIZE });
      return buildAdminListMessage({
        brandName: config.brand.name,
        color: config.brand.color,
        ...list,
      });
    });
  }

  async function handleAdminDetail(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      return adminDetailPayload(ucp);
    });
  }

  async function handleAdminPick(interaction) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(interaction.values?.[0] ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Pilihan UCP tidak valid.' };
      return adminDetailPayload(ucp);
    });
  }

  async function handleAdminVerify(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const result = await verifyUcp({ ucp });
      logger.info('Admin memverifikasi UCP secara manual.', {
        adminDiscordId: interaction.user.id,
        ucp: result.ucp,
      });
      return adminDetailPayload(result.ucp, `UCP **${result.ucp}** berhasil diverifikasi manual.`);
    });
  }

  async function handleAdminUnblock(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const result = await setUcpBlocked({ ucp, blocked: false });
      logger.info('Admin membuka blokir UCP.', {
        adminDiscordId: interaction.user.id,
        ucp: result.ucp,
      });
      return adminDetailPayload(result.ucp, `Blokir UCP **${result.ucp}** berhasil dibuka.`);
    });
  }

  async function handleAdminUnlink(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const result = await unlinkDiscord({ ucp });
      if (!result.changed) {
        return { content: `UCP **${result.ucp}** memang belum terhubung ke akun Discord.` };
      }
      logger.info('Admin melepas tautan Discord UCP.', {
        adminDiscordId: interaction.user.id,
        ucp: result.ucp,
        previousDiscordId: result.discordId,
      });
      return adminDetailPayload(result.ucp, `Tautan Discord UCP **${result.ucp}** berhasil dilepas.`);
    });
  }

  async function handleAdminAskDelete(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const detail = await getUcpDetail(ucp);
      if (!detail) return { content: `UCP **${ucp}** tidak ditemukan.` };
      return buildAdminDeleteConfirm({ brandName: config.brand.name, detail });
    });
  }

  async function handleAdminDeleteConfirm(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const result = await deleteUcp({ ucp });
      logger.info('Admin menghapus UCP.', {
        adminDiscordId: interaction.user.id,
        ucp: result.ucp,
        deletedCharacters: result.deletedCharacters,
      });
      return buildAdminDeleteResult({ brandName: config.brand.name, result });
    });
  }

  async function buildAdminCharPickerPayload(ucp, page = 0) {
    const [detail, list] = await Promise.all([
      getUcpDetail(ucp),
      getUcpCharacters(ucp, { page }),
    ]);
    if (list.characterCount === 0) {
      return { content: `Tidak ada karakter yang terhubung ke UCP **${ucp}**.` };
    }
    return buildAdminCharPicker({
      brandName: config.brand.name,
      color: config.brand.color,
      ucp,
      characters: list.characters,
      characterCount: list.characterCount,
      page: list.page,
      totalPages: list.totalPages,
      hasAccount: Boolean(detail?.whitelist || detail?.account),
    });
  }

  async function handleAdminAskDeleteChars(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      return buildAdminCharPickerPayload(ucp, 0);
    });
  }

  async function handleAdminCharsPage(interaction, rawPayload) {
    await handleAdminAction(interaction, async () => {
      const separator = rawPayload.lastIndexOf(':');
      const ucp = separator >= 0 ? rawPayload.slice(0, separator).trim() : '';
      const page = separator >= 0 ? Number.parseInt(rawPayload.slice(separator + 1), 10) : 0;
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      return buildAdminCharPickerPayload(ucp, Number.isInteger(page) ? page : 0);
    });
  }

  async function handleAdminPickChar(interaction, rawUcp) {
    await handleAdminAction(interaction, async () => {
      const ucp = String(rawUcp ?? '').trim();
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      const pID = Number.parseInt(String(interaction.values?.[0] ?? ''), 10);
      if (!Number.isInteger(pID) || pID <= 0) return { content: 'Pilihan karakter tidak valid.' };
      const character = await getUcpCharacter({ ucp, pID });
      if (!character) {
        return { content: `Karakter pID #${pID} tidak ditemukan atau bukan milik UCP **${ucp}**.` };
      }
      return buildAdminDeleteCharConfirm({ brandName: config.brand.name, ucp, character });
    });
  }

  async function handleAdminDeleteCharConfirm(interaction, rawPayload) {
    await handleAdminAction(interaction, async () => {
      const separator = rawPayload.lastIndexOf(':');
      const ucp = separator >= 0 ? rawPayload.slice(0, separator).trim() : '';
      const pID = separator >= 0 ? Number.parseInt(rawPayload.slice(separator + 1), 10) : NaN;
      if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
      if (!Number.isInteger(pID) || pID <= 0) return { content: 'Target karakter tidak valid.' };
      const result = await deleteUcpCharacter({ ucp, pID });
      if (!result.deleted) {
        return { content: `Karakter pID #${pID} tidak ditemukan atau bukan milik UCP **${ucp}**.` };
      }
      logger.info('Admin menghapus satu karakter berdasarkan relasi UCP.', {
        adminDiscordId: interaction.user.id,
        ucp: result.ucp,
        pID: result.pID,
        characterName: result.characterName,
      });
      const [detail, remaining] = await Promise.all([
        getUcpDetail(ucp),
        getUcpCharacters(ucp, { page: 0 }),
      ]);
      return buildAdminDeleteCharResult({
        brandName: config.brand.name,
        result,
        remainingCharacters: remaining.characterCount,
        hasAccount: Boolean(detail?.whitelist || detail?.account),
      });
    });
  }

  async function handleAdminDeleteCharsModal(interaction) {
    await handleAdminAction(
      interaction,
      async () => {
        const parsed = validateUcpName(
          interaction.fields.getTextInputValue(ADMIN_FIELDS.deleteCharsUcp).trim(),
        );
        if (!parsed.ok) return { content: parsed.error };
        return buildAdminCharPickerPayload(parsed.value, 0);
      },
      { defer: 'reply' },
    );
  }

  async function handleAdminSearchModal(interaction) {
    await handleAdminAction(
      interaction,
      async () => {
        const result = validateUcpName(interaction.fields.getTextInputValue(ADMIN_FIELDS.searchUcp).trim());
        if (!result.ok) return { content: result.error };
        const detail = await getUcpDetail(result.value);
        if (!detail) return { content: `UCP **${result.value}** tidak ditemukan.` };
        return buildAdminDetailMessage({
          brandName: config.brand.name,
          color: config.brand.color,
          detail,
        });
      },
      { defer: 'reply' },
    );
  }

  async function handleAdminRenameModal(interaction) {
    const contextual = interaction.customId.startsWith(ADMIN_PREFIX.renameModal);
    const rawOld = contextual
      ? interaction.customId.slice(ADMIN_PREFIX.renameModal.length)
      : interaction.fields.getTextInputValue(ADMIN_FIELDS.renameOld);

    await handleAdminAction(
      interaction,
      async () => {
        const oldResult = validateUcpName(rawOld.trim());
        if (!oldResult.ok) return { content: oldResult.error };
        const newResult = validateUcpName(
          interaction.fields.getTextInputValue(ADMIN_FIELDS.renameNew).trim(),
        );
        if (!newResult.ok) return { content: newResult.error };
        if (oldResult.value === newResult.value) {
          return { content: 'Nama UCP baru sama dengan nama lama.' };
        }
        const result = await renameUcp({ currentUcp: oldResult.value, newUcp: newResult.value });
        logger.info('Admin mengganti nama UCP.', {
          adminDiscordId: interaction.user.id,
          oldUcp: result.oldUcp,
          newUcp: result.newUcp,
          charactersUpdated: result.characters,
        });
        return adminDetailPayload(
          result.newUcp,
          `Nama UCP **${result.oldUcp}** berhasil diganti menjadi **${result.newUcp}** (${result.characters} karakter diperbarui).`,
        );
      },
      { defer: 'reply' },
    );
  }

  async function handleAdminResetModal(interaction) {
    const contextual = interaction.customId.startsWith(ADMIN_PREFIX.resetModal);
    const rawUcp = contextual
      ? interaction.customId.slice(ADMIN_PREFIX.resetModal.length)
      : interaction.fields.getTextInputValue(ADMIN_FIELDS.resetUcp);

    await handleAdminAction(
      interaction,
      async () => {
        const ucpResult = validateUcpName(rawUcp.trim());
        if (!ucpResult.ok) return { content: ucpResult.error };
        const passwordResult = validatePassword(
          interaction.fields.getTextInputValue(ADMIN_FIELDS.resetPassword),
          interaction.fields.getTextInputValue(ADMIN_FIELDS.resetConfirm),
        );
        if (!passwordResult.ok) return { content: passwordResult.error };
        const passwordHash = await hashPassword(passwordResult.value, config.security.bcryptCost);
        const result = await adminResetPassword({ ucp: ucpResult.value, passwordHash });
        logger.info('Admin mereset kata sandi UCP.', {
          adminDiscordId: interaction.user.id,
          ucp: result.ucp,
        });
        return adminDetailPayload(
          result.ucp,
          `Kata sandi UCP **${result.ucp}** berhasil diganti. Kata sandi tidak ditampilkan di Discord.`,
        );
      },
      { defer: 'reply' },
    );
  }

  async function handleAdminDeleteModal(interaction) {
    await handleAdminAction(
      interaction,
      async () => {
        const result = validateUcpName(interaction.fields.getTextInputValue(ADMIN_FIELDS.deleteUcp).trim());
        if (!result.ok) return { content: result.error };
        const detail = await getUcpDetail(result.value);
        if (!detail) return { content: `UCP **${result.value}** tidak ditemukan.` };
        return buildAdminDeleteConfirm({ brandName: config.brand.name, detail });
      },
      { defer: 'reply' },
    );
  }

  async function handleAdminBlockModal(interaction) {
    const ucp = interaction.customId.slice(ADMIN_PREFIX.blockModal.length).trim();
    await handleAdminAction(
      interaction,
      async () => {
        if (!isValidUcpTarget(ucp)) return { content: 'Target UCP tidak valid.' };
        const reason = interaction.fields.getTextInputValue(ADMIN_FIELDS.blockReason).trim();
        if (!reason) return { content: 'Alasan blokir wajib diisi.' };
        const adminName = String(interaction.user.username || 'Admin').slice(0, 24);
        const result = await setUcpBlocked({
          ucp,
          blocked: true,
          reason: reason.slice(0, 128),
          adminName,
        });
        logger.info('Admin memblokir UCP.', {
          adminDiscordId: interaction.user.id,
          ucp: result.ucp,
          reason: reason.slice(0, 128),
        });
        return adminDetailPayload(result.ucp, `UCP **${result.ucp}** berhasil diblokir.`);
      },
      { defer: 'reply' },
    );
  }

  async function route(interaction) {
    if (!interaction.inGuild() || interaction.guildId !== config.discord.guildId) {
      if (interaction.isRepliable()) {
        await interaction.reply({
          content: 'Bot ini hanya dapat digunakan di server Discord yang terdaftar.',
          flags: EPHEMERAL,
          allowedMentions: NO_MENTIONS,
        });
      }
      return;
    }

    if (interaction.isChatInputCommand()) {
      if (interaction.commandName === 'buatpanelucp') await handlePanel(interaction);
      else if (interaction.commandName === 'linkucp') await handleLinkUcp(interaction);
      else if (interaction.commandName === 'paneladmin') await handleAdminPanel(interaction);
      return;
    }

    if (interaction.isButton()) {
      const id = interaction.customId;
      if (id === PANEL_BUTTON_IDS.register) await handleRegisterButton(interaction);
      else if (id === PANEL_BUTTON_IDS.check) await handleCheckButton(interaction);
      else if (id === PANEL_BUTTON_IDS.resend) await handleResendButton(interaction);
      else if (id === PANEL_BUTTON_IDS.forgot) await handleForgotButton(interaction);
      else if (id === ADMIN_IDS.home) await handleAdminHome(interaction);
      else if (id === ADMIN_IDS.search) await handleAdminOpenSearch(interaction);
      else if (id === ADMIN_IDS.rename) await handleAdminOpenRename(interaction);
      else if (id === ADMIN_IDS.reset) await handleAdminOpenReset(interaction);
      else if (id === ADMIN_IDS.delete) await handleAdminOpenDelete(interaction);
      else if (id === ADMIN_IDS.deleteChars) await handleAdminOpenDeleteChars(interaction);
      else if (id.startsWith(ADMIN_PREFIX.list)) {
        await handleAdminList(interaction, Number.parseInt(id.slice(ADMIN_PREFIX.list.length), 10));
      } else if (id.startsWith(ADMIN_PREFIX.detail)) {
        await handleAdminDetail(interaction, id.slice(ADMIN_PREFIX.detail.length));
      } else if (id.startsWith(ADMIN_PREFIX.renameOpen)) {
        await handleAdminOpenContextModal(
          interaction,
          id.slice(ADMIN_PREFIX.renameOpen.length),
          (ucp) => buildAdminRenameModal(config.brand.name, ucp),
        );
      } else if (id.startsWith(ADMIN_PREFIX.resetOpen)) {
        await handleAdminOpenContextModal(
          interaction,
          id.slice(ADMIN_PREFIX.resetOpen.length),
          (ucp) => buildAdminResetModal(config.brand.name, ucp),
        );
      } else if (id.startsWith(ADMIN_PREFIX.blockOpen)) {
        await handleAdminOpenContextModal(
          interaction,
          id.slice(ADMIN_PREFIX.blockOpen.length),
          (ucp) => buildAdminBlockModal(config.brand.name, ucp),
        );
      } else if (id.startsWith(ADMIN_PREFIX.verify)) {
        await handleAdminVerify(interaction, id.slice(ADMIN_PREFIX.verify.length));
      } else if (id.startsWith(ADMIN_PREFIX.unblock)) {
        await handleAdminUnblock(interaction, id.slice(ADMIN_PREFIX.unblock.length));
      } else if (id.startsWith(ADMIN_PREFIX.unlink)) {
        await handleAdminUnlink(interaction, id.slice(ADMIN_PREFIX.unlink.length));
      } else if (id.startsWith(ADMIN_PREFIX.askDelete)) {
        await handleAdminAskDelete(interaction, id.slice(ADMIN_PREFIX.askDelete.length));
      } else if (id.startsWith(ADMIN_PREFIX.deleteConfirm)) {
        await handleAdminDeleteConfirm(interaction, id.slice(ADMIN_PREFIX.deleteConfirm.length));
      } else if (id.startsWith(ADMIN_PREFIX.askDeleteChars)) {
        await handleAdminAskDeleteChars(interaction, id.slice(ADMIN_PREFIX.askDeleteChars.length));
      } else if (id.startsWith(ADMIN_PREFIX.charsPage)) {
        await handleAdminCharsPage(interaction, id.slice(ADMIN_PREFIX.charsPage.length));
      } else if (id.startsWith(ADMIN_PREFIX.deleteCharConfirm)) {
        await handleAdminDeleteCharConfirm(
          interaction,
          id.slice(ADMIN_PREFIX.deleteCharConfirm.length),
        );
      }
      return;
    }

    if (interaction.isStringSelectMenu()) {
      if (interaction.customId === ADMIN_IDS.pick) await handleAdminPick(interaction);
      else if (interaction.customId.startsWith(ADMIN_PREFIX.pickChar)) {
        await handleAdminPickChar(interaction, interaction.customId.slice(ADMIN_PREFIX.pickChar.length));
      }
      return;
    }

    if (interaction.isModalSubmit()) {
      const id = interaction.customId;
      if (id === REGISTER_MODAL_ID) await handleRegisterModal(interaction);
      else if (id === FORGOT_MODAL_ID) await handleForgotModal(interaction);
      else if (id === ADMIN_IDS.searchModal) await handleAdminSearchModal(interaction);
      else if (id === ADMIN_IDS.renameModal || id.startsWith(ADMIN_PREFIX.renameModal)) {
        await handleAdminRenameModal(interaction);
      } else if (id === ADMIN_IDS.resetModal || id.startsWith(ADMIN_PREFIX.resetModal)) {
        await handleAdminResetModal(interaction);
      } else if (id === ADMIN_IDS.deleteModal) await handleAdminDeleteModal(interaction);
      else if (id === ADMIN_IDS.deleteCharsModal) await handleAdminDeleteCharsModal(interaction);
      else if (id.startsWith(ADMIN_PREFIX.blockModal)) await handleAdminBlockModal(interaction);
    }
  }

  return async function onInteractionCreate(interaction) {
    try {
      await route(interaction);
    } catch (error) {
      logger.error('Terjadi kesalahan saat memproses interaction.', {
        error,
        type: interaction.type,
        commandName: interaction.commandName,
        customId: interaction.customId,
        discordId: interaction.user?.id,
      });

      const payload = {
        content: 'Terjadi kesalahan saat memproses permintaan. Silakan coba lagi beberapa saat lagi.',
        allowedMentions: NO_MENTIONS,
      };

      try {
        if (interaction.isRepliable() && !interaction.replied && !interaction.deferred) {
          await interaction.reply({ ...payload, flags: EPHEMERAL });
        } else if (interaction.deferred) {
          await interaction.editReply(payload);
        }
      } catch {
        // interaction mungkin sudah kedaluwarsa
      }
    }
  };
}
