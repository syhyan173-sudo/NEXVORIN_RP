'use strict';

const path = require('path');

function parseBool(value, fallback) {
    if (value === undefined || value === '') return fallback;
    return ['1', 'true', 'yes', 'on'].includes(String(value).trim().toLowerCase());
}

function parseIntClamped(value, fallback, min, max) {
    const parsed = Number.parseInt(value, 10);
    if (!Number.isFinite(parsed)) return fallback;
    return Math.min(max, Math.max(min, parsed));
}

function parseArgs(argv) {
    const out = {};
    for (let i = 0; i < argv.length; i++) {
        const arg = argv[i];
        if (!arg.startsWith('--')) continue;
        const eq = arg.indexOf('=');
        if (eq !== -1) {
            out[arg.slice(2, eq)] = arg.slice(eq + 1);
        } else if (i + 1 < argv.length && !argv[i + 1].startsWith('--')) {
            out[arg.slice(2)] = argv[++i];
        } else {
            out[arg.slice(2)] = 'true';
        }
    }
    return out;
}

function loadConfig(argv = process.argv.slice(2), env = process.env) {
    const args = parseArgs(argv);
    const defaultModelsDir = path.resolve(__dirname, '..', '..', 'models');
    const defaultCefUiRootDir = path.resolve(__dirname, '..', '..', 'scriptfiles', 'cef');
    const defaultCustomClothesDir = path.resolve(defaultCefUiRootDir, 'custom-clothes');

    return Object.freeze({
        host: args.host || env.SAMPX_ASSET_HOST || '0.0.0.0',
        port: parseIntClamped(args.port || env.SAMPX_ASSET_PORT, 7877, 1, 65535),
        modelsDir: path.resolve(args.models || env.SAMPX_MODELS_DIR || defaultModelsDir),
        cefUiRootDir: path.resolve(args['cef-ui-dir'] || env.SAMPX_CEF_UI_DIR || defaultCefUiRootDir),
        customClothesUiDir: path.resolve(args['ui-dir'] || env.SAMPX_CUSTOMCHAR_UI_DIR || defaultCustomClothesDir),
        cacheMaxAge: parseIntClamped(args['cache-max-age'] || env.SAMPX_CACHE_MAX_AGE, 3600, 0, 31536000),
        maxConnections: parseIntClamped(args['max-connections'] || env.SAMPX_MAX_CONNECTIONS, 256, 8, 4096),
        requestTimeoutMs: parseIntClamped(args.timeout || env.SAMPX_REQUEST_TIMEOUT_MS, 30000, 1000, 300000),
        jpegFallback: parseBool(args['jpeg-fallback'] ?? env.SAMPX_JPEG_FALLBACK, true),
        logLevel: String(args['log-level'] || env.SAMPX_ASSET_LOG || 'info').toLowerCase(),
    });
}

module.exports = { loadConfig };
