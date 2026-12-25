import { PermissionFlagsBits, SlashCommandBuilder } from 'discord.js';

export const panelAdminCommandData = new SlashCommandBuilder()
  .setName('paneladmin')
  .setDescription('Buka panel admin untuk mengelola akun UCP (khusus admin)')
  .setDefaultMemberPermissions(PermissionFlagsBits.Administrator)
  .setDMPermission(false)
  .toJSON();
