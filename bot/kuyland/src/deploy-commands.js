import { REST, Routes } from 'discord.js';
import { config } from './config.js';
import { ucpCommandData } from './discord/commands/ucp.js';
import { linkUcpCommandData } from './discord/commands/linkucp.js';
import { panelAdminCommandData } from './discord/commands/paneladmin.js';

const rest = new REST({ version: '10' }).setToken(config.discord.token);
const guildCommandsRoute = Routes.applicationGuildCommands(config.discord.clientId, config.discord.guildId);
const commands = [ucpCommandData, linkUcpCommandData, panelAdminCommandData];

try {
  const existing = await rest.get(guildCommandsRoute);

  for (const command of commands) {
    const current = existing.find((item) => item.name === command.name);
    if (current) {
      await rest.patch(
        Routes.applicationGuildCommand(config.discord.clientId, config.discord.guildId, current.id),
        { body: command },
      );
    } else {
      await rest.post(guildCommandsRoute, { body: command });
    }
    console.log(`Command /${command.name} berhasil didaftarkan ke guild ${config.discord.guildId}.`);
  }

  const legacy = existing.find((item) => item.name === 'ucp');
  if (legacy) {
    await rest.delete(Routes.applicationGuildCommand(config.discord.clientId, config.discord.guildId, legacy.id));
  }
} catch (error) {
  console.error('Gagal mendaftarkan slash command:', error.message);
  process.exitCode = 1;
}
