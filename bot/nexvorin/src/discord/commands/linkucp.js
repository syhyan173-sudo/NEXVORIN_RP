import { PermissionFlagsBits, SlashCommandBuilder } from 'discord.js';

export const linkUcpCommandData = new SlashCommandBuilder()
  .setName('linkucp')
  .setDescription('Hubungkan UCP lama ke akun Discord (khusus admin)')
  .setDefaultMemberPermissions(PermissionFlagsBits.Administrator)
  .setDMPermission(false)
  .addStringOption((option) =>
    option
      .setName('ucp')
      .setDescription('Nama UCP lama yang belum terhubung ke Discord')
      .setRequired(true)
      .setMinLength(3)
      .setMaxLength(20),
  )
  .addUserOption((option) =>
    option.setName('member').setDescription('Anggota Discord pemilik UCP tersebut').setRequired(true),
  )
  .toJSON();
