import dotenv from 'dotenv';

dotenv.config({ path: new URL('../.env', import.meta.url), quiet: true });

function required(name) {
  const value = process.env[name]?.trim();
  if (!value) throw new Error(`Konfigurasi ${name} wajib diisi di file .env.`);
  return value;
}

function parseInteger(name, fallback, { min, max } = {}) {
  const raw = process.env[name];
  if (raw === undefined || raw.trim() === '') return fallback;
  const value = Number(raw);
  if (!Number.isInteger(value)) throw new Error(`Konfigurasi ${name} harus berupa bilangan bulat.`);
  if (min !== undefined && value < min) throw new Error(`Konfigurasi ${name} minimal ${min}.`);
  if (max !== undefined && value > max) throw new Error(`Konfigurasi ${name} maksimal ${max}.`);
  return value;
}

function parseSnowflake(name) {
  const value = required(name);
  if (!/^\d{15,22}$/.test(value)) throw new Error(`Konfigurasi ${name} harus berupa Discord ID yang valid.`);
  return value;
}

const DEFAULT_ADMIN_PANEL_ROLE_NAMES = Object.freeze([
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
]);

function normalizeRoleName(name) {
  return String(name ?? '')
    .toLowerCase()
    .replace(/[^a-z0-9]/g, '');
}

function parseRoleIds(name) {
  const raw = process.env[name];
  if (raw === undefined || raw.trim() === '') return [];
  const items = raw
    .split(',')
    .map((item) => item.trim())
    .filter(Boolean);
  for (const item of items) {
    if (!/^\d{15,22}$/.test(item)) {
      throw new Error(`Konfigurasi ${name} harus berisi Discord role ID dipisahkan koma.`);
    }
  }
  return items;
}

function parseRoleNames(name, fallback) {
  const raw = process.env[name];
  const source = raw === undefined || raw.trim() === '' ? fallback : raw.split(',');
  const items = source.map(normalizeRoleName).filter(Boolean);
  return [...new Set(items.length > 0 ? items : fallback)];
}

function parseColor(name, fallback) {
  const raw = (process.env[name] ?? fallback).trim();
  const match = /^#?([0-9a-fA-F]{6})$/.exec(raw);
  if (!match) throw new Error(`Konfigurasi ${name} harus berupa warna hex, contoh #FF4D4D.`);
  return Number.parseInt(match[1], 16);
}

const logLevel = (process.env.LOG_LEVEL ?? 'info').trim().toLowerCase();
if (!['error', 'warn', 'info', 'debug'].includes(logLevel)) {
  throw new Error('Konfigurasi LOG_LEVEL harus salah satu dari: error, warn, info, debug.');
}

export const config = Object.freeze({
  discord: Object.freeze({
    token: required('DISCORD_TOKEN'),
    clientId: parseSnowflake('DISCORD_CLIENT_ID'),
    guildId: parseSnowflake('DISCORD_GUILD_ID'),
    panelChannelId: parseSnowflake('DISCORD_PANEL_CHANNEL_ID'),
    adminPanelRoleIds: Object.freeze(parseRoleIds('ADMIN_PANEL_ROLE_IDS')),
    adminPanelRoleNames: Object.freeze(
      parseRoleNames('ADMIN_PANEL_ROLE_NAMES', DEFAULT_ADMIN_PANEL_ROLE_NAMES),
    ),
  }),
  brand: Object.freeze({
    name: required('BRAND_NAME'),
    color: parseColor('BRAND_COLOR', '#FF4D4D'),
  }),
  mysql: Object.freeze({
    host: (process.env.MYSQL_HOST ?? '127.0.0.1').trim(),
    port: parseInteger('MYSQL_PORT', 3306, { min: 1, max: 65535 }),
    user: required('MYSQL_USER'),
    password: process.env.MYSQL_PASSWORD ?? '',
    database: required('MYSQL_DATABASE'),
    connectionLimit: parseInteger('MYSQL_CONNECTION_LIMIT', 5, { min: 1, max: 50 }),
  }),
  security: Object.freeze({
    bcryptCost: parseInteger('BCRYPT_COST', 12, { min: 10, max: 15 }),
    maxUcpPerDiscord: parseInteger('MAX_UCP_PER_DISCORD', 1, { min: 1, max: 10 }),
  }),
  cooldown: Object.freeze({
    registerSeconds: parseInteger('REGISTER_COOLDOWN_SECONDS', 60, { min: 0, max: 3600 }),
    resetSeconds: parseInteger('RESET_COOLDOWN_SECONDS', 60, { min: 0, max: 3600 }),
    resendSeconds: parseInteger('RESEND_COOLDOWN_SECONDS', 60, { min: 0, max: 3600 }),
    checkSeconds: parseInteger('CHECK_COOLDOWN_SECONDS', 5, { min: 0, max: 3600 }),
    panelSeconds: parseInteger('PANEL_COOLDOWN_SECONDS', 10, { min: 0, max: 3600 }),
  }),
  logLevel,
});
