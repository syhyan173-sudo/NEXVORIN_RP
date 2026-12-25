import { config } from './config.js';
import { closePool, pool } from './db.js';
import { createBot } from './discord/client.js';
import { createLogger } from './logger.js';
import { Cooldown } from './services/cooldown.js';

const logger = createLogger(config.logLevel);
const cooldowns = new Cooldown();
const client = createBot({ config, logger, cooldowns });
let shuttingDown = false;

async function shutdown(signal) {
  if (shuttingDown) return;
  shuttingDown = true;
  logger.info(`Menerima sinyal ${signal}, mematikan bot...`);
  try {
    client.destroy();
    await closePool();
  } catch (error) {
    logger.error('Gagal mematikan bot dengan bersih.', { error });
  } finally {
    process.exit(0);
  }
}

process.on('SIGINT', () => void shutdown('SIGINT'));
process.on('SIGTERM', () => void shutdown('SIGTERM'));

async function main() {
  await pool.query('SELECT 1');
  logger.info('Koneksi database berhasil.');
  await client.login(config.discord.token);
}

main().catch(async (error) => {
  logger.error('Gagal memulai bot.', { error });
  try {
    client.destroy();
  } catch {
    // abaikan error saat cleanup
  }
  try {
    await closePool();
  } catch {
    // abaikan error saat cleanup
  }
  process.exit(1);
});
