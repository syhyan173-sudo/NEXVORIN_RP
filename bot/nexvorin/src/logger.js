const LEVELS = { error: 0, warn: 1, info: 2, debug: 3 };
const SECRET_KEY = /token|password|passwd|hash|secret|code/i;

function redact(value, depth = 0) {
  if (depth > 4) return '[terlalu dalam]';
  if (value === null || value === undefined) return value;
  if (value instanceof Error) {
    return { name: value.name, message: value.message, code: value.code };
  }
  if (Array.isArray(value)) return value.map((item) => redact(item, depth + 1));
  if (typeof value === 'object') {
    const out = {};
    for (const [key, item] of Object.entries(value)) {
      out[key] = SECRET_KEY.test(key) ? '[redacted]' : redact(item, depth + 1);
    }
    return out;
  }
  return value;
}

export function createLogger(level = 'info') {
  const threshold = LEVELS[level] ?? LEVELS.info;

  function write(levelName, message, meta) {
    if (LEVELS[levelName] > threshold) return;
    const line = `[${new Date().toISOString()}] [${levelName.toUpperCase()}] ${message}`;
    const output = levelName === 'error' ? console.error : levelName === 'warn' ? console.warn : console.log;
    if (meta === undefined) output(line);
    else output(line, JSON.stringify(redact(meta)));
  }

  return {
    error: (message, meta) => write('error', message, meta),
    warn: (message, meta) => write('warn', message, meta),
    info: (message, meta) => write('info', message, meta),
    debug: (message, meta) => write('debug', message, meta),
  };
}
