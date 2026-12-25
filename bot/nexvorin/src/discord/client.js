import { Client, Events, GatewayIntentBits } from 'discord.js';
import { createInteractionRouter } from './interactions/router.js';

export function createBot({ config, logger, cooldowns }) {
  const client = new Client({ intents: [GatewayIntentBits.Guilds] });
  const onInteractionCreate = createInteractionRouter({ config, logger, cooldowns });

  client.once(Events.ClientReady, (readyClient) => {
    logger.info(`Bot login sebagai ${readyClient.user.tag}.`, { guildId: config.discord.guildId });
  });

  client.on(Events.InteractionCreate, onInteractionCreate);
  client.on(Events.Error, (error) => logger.error('Discord client error.', { error }));

  return client;
}
