'use strict';

const http = require('http');
const fs = require('fs');
const crypto = require('crypto');
const zlib = require('zlib');
const { pipeline } = require('stream');
const { loadConfig } = require('./config');
const { createResolver } = require('./resolver');

const config = loadConfig();
const resolver = createResolver(config.modelsDir, {
    jpegFallback: config.jpegFallback,
    cefUiRootDir: config.cefUiRootDir,
    customClothesUiDir: config.customClothesUiDir,
});

const LOG_PRIORITY = { silent: 0, error: 1, warn: 2, info: 3, debug: 4 };
const activeLevel = LOG_PRIORITY[config.logLevel] ?? LOG_PRIORITY.info;

function log(level, message, meta) {
    if ((LOG_PRIORITY[level] ?? 0) > activeLevel) return;
    const line = { ts: new Date().toISOString(), level, msg: message, ...(meta || {}) };
    process.stdout.write(`${JSON.stringify(line)}\n`);
}

function buildEtag(stats) {
    const raw = `${stats.size}-${Math.floor(stats.mtimeMs)}`;
    const hash = crypto.createHash('sha1').update(raw).digest('hex').slice(0, 16);
    return `"${hash}"`;
}

function sendJson(res, statusCode, payload) {
    const body = Buffer.from(JSON.stringify(payload));
    res.writeHead(statusCode, {
        'Content-Type': 'application/json; charset=utf-8',
        'Content-Length': body.length,
        'Cache-Control': 'no-store',
    });
    res.end(body);
}

function sendPlain(res, statusCode, text) {
    const body = Buffer.from(text);
    res.writeHead(statusCode, {
        'Content-Type': 'text/plain; charset=utf-8',
        'Content-Length': body.length,
    });
    res.end(body);
}

function isUiAsset(urlPath) {
    const clean = String(urlPath || '').split('?')[0].toLowerCase();
    return clean.startsWith('/ui/custom-clothes/') && /\.(html|css|js)$/.test(clean);
}

const COMPRESSIBLE_TYPE_RE = /^(text\/|application\/(javascript|json)|image\/svg\+xml)/;
const GZIP_MIN_BYTES = 1024;

function matchesEtag(ifNoneMatch, etag) {
    if (!ifNoneMatch) return false;
    return String(ifNoneMatch).split(',').some((tag) => tag.trim().replace(/^W\//, '') === etag);
}

function canGzip(req, contentType, size) {
    return req.method === 'GET'
        && !req.headers.range
        && COMPRESSIBLE_TYPE_RE.test(contentType)
        && size >= GZIP_MIN_BYTES
        && /\bgzip\b/i.test(String(req.headers['accept-encoding'] || ''));
}

function serveFile(req, res, filePath, startedAt) {
    fs.stat(filePath, (err, stats) => {
        if (err || !stats.isFile()) {
            sendPlain(res, 404, 'Not Found');
            log('warn', 'asset_miss', { url: req.url, status: 404, ms: Date.now() - startedAt });
            return;
        }

        const noCache = isUiAsset(req.url);
        const contentType = resolver.getMimeType(filePath);
        const etag = buildEtag(stats);
        const gzip = canGzip(req, contentType, stats.size);
        const headers = {
            'Content-Type': contentType,
            'Cache-Control': noCache ? 'no-cache' : `public, max-age=${config.cacheMaxAge}`,
            'Accept-Ranges': 'bytes',
            'ETag': gzip ? `W/${etag}` : etag,
            'Last-Modified': stats.mtime.toUTCString(),
        };
        if (COMPRESSIBLE_TYPE_RE.test(contentType)) headers['Vary'] = 'Accept-Encoding';

        if (matchesEtag(req.headers['if-none-match'], etag)) {
            res.writeHead(304, headers);
            res.end();
            log('debug', 'asset_304', { url: req.url, status: 304, ms: Date.now() - startedAt });
            return;
        }

        const rangeHeader = req.headers.range;
        if (rangeHeader && req.method === 'GET') {
            const m = /^bytes=(\d*)-(\d*)$/.exec(String(rangeHeader).trim());
            if (m) {
                const start = m[1] ? Number.parseInt(m[1], 10) : 0;
                const end = m[2] ? Number.parseInt(m[2], 10) : stats.size - 1;
                if (start >= 0 && end >= start && end < stats.size) {
                    headers['Content-Range'] = `bytes ${start}-${end}/${stats.size}`;
                    headers['Content-Length'] = end - start + 1;
                    res.writeHead(206, headers);
                    const partial = fs.createReadStream(filePath, { start, end });
                    partial.on('error', () => res.destroy());
                    partial.pipe(res);
                    return;
                }
                res.writeHead(416, { 'Content-Range': `bytes */${stats.size}` });
                res.end();
                return;
            }
        }

        if (gzip) {
            headers['Content-Encoding'] = 'gzip';
            res.writeHead(200, headers);
            pipeline(fs.createReadStream(filePath), zlib.createGzip({ level: 6 }), res, (pipeErr) => {
                if (pipeErr) res.destroy();
            });
            log('debug', 'asset_ok', { url: req.url, bytes: stats.size, encoding: 'gzip', status: 200, ms: Date.now() - startedAt });
            return;
        }

        headers['Content-Length'] = stats.size;
        res.writeHead(200, headers);

        if (req.method === 'HEAD') {
            res.end();
            return;
        }

        const stream = fs.createReadStream(filePath);
        stream.on('error', () => {
            if (!res.headersSent) sendPlain(res, 500, 'Internal Server Error');
            else res.destroy();
        });
        stream.pipe(res);
        log('debug', 'asset_ok', { url: req.url, bytes: stats.size, status: 200, ms: Date.now() - startedAt });
    });
}

const server = http.createServer((req, res) => {
    const startedAt = Date.now();
    const pathOnly = String(req.url || '/').split('?')[0];
    if (req.method !== 'GET' && req.method !== 'HEAD') {
        sendPlain(res, 405, 'Method Not Allowed');
        return;
    }

    const reqPath = String(req.url || '/').split('?')[0];
    if (reqPath === '/health') {
        const report = resolver.getHealthReport();
        sendJson(res, 200, {
            status: report.missingCarrierSkins.length === 0 ? 'ok' : 'degraded',
            uptimeSec: Math.floor(process.uptime()),
            modelsDir: config.modelsDir,
            jpegFallback: config.jpegFallback,
            ...report,
        });
        return;
    }

    const filePath = resolver.resolve(req.url);
    if (!filePath) {
        sendPlain(res, 404, 'Not Found');
        log('warn', 'asset_reject', { url: req.url, status: 404 });
        return;
    }

    serveFile(req, res, filePath, startedAt);
});

server.maxConnections = config.maxConnections;
server.requestTimeout = config.requestTimeoutMs;
server.headersTimeout = Math.min(config.requestTimeoutMs, 15000);

function shutdown(signal) {
    log('info', 'server_stopping', { signal });
    server.close(() => process.exit(0));
    setTimeout(() => process.exit(1), 5000).unref();
}

process.on('SIGINT', () => shutdown('SIGINT'));
process.on('SIGTERM', () => shutdown('SIGTERM'));

server.listen(config.port, config.host, () => {
    const report = resolver.getHealthReport();
    log('info', 'server_started', {
        url: `http://${config.host}:${config.port}/`,
        modelsDir: config.modelsDir,
        jpegFallback: config.jpegFallback,
        dirs: report.dirs,
    });
    if (report.missingCarrierSkins.length > 0) {
        log('warn', 'missing_carrier_skins', {
            expectedDir: resolver.dirs.skins,
            files: report.missingCarrierSkins,
        });
    }
});
