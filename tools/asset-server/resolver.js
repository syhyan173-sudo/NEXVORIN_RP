'use strict';

const fs = require('fs');
const path = require('path');

const MIME_TYPES = Object.freeze({
    '.dff': 'application/octet-stream',
    '.txd': 'application/octet-stream',
    '.col': 'application/octet-stream',
    '.ifp': 'application/octet-stream',
    '.dat': 'application/octet-stream',
    '.wav': 'audio/wav',
    '.ogg': 'audio/ogg',
    '.mp3': 'audio/mpeg',
    '.png': 'image/png',
    '.jpg': 'image/jpeg',
    '.jpeg': 'image/jpeg',
    '.webp': 'image/webp',
    '.svg': 'image/svg+xml',
    '.html': 'text/html; charset=utf-8',
    '.css': 'text/css; charset=utf-8',
    '.js': 'application/javascript; charset=utf-8',
    '.ttf': 'font/ttf',
    '.woff': 'font/woff',
    '.woff2': 'font/woff2',
});

const CARRIER_SKINS = Object.freeze([
    'male.dff', 'male.txd',
    'female.dff', 'female.txd',
    'male_police.dff', 'male_police.txd',
    'female_police.dff', 'female_police.txd',
]);

// Explicit allowlist of CEF UI directories served over HTTP to keep Cef.so JoinResponsePacket under one UDP MTU.
const ALLOWED_HTTP_CEF_UIS = new Set([
    'ui_announce',
    'ui_atm',
    'ui_banlogin',
    'ui_banpop',
    'ui_cardealer',
    'ui_clothesshop',
    'ui_compass',
    'ui_docs',
    'ui_fuelbar',
    'ui_garage',
    'ui_gas',
    'ui_insurance',
    'ui_inv_v2',
    'ui_knockdown',
    'ui_newbie',
    'ui_notify_cam',
    'ui_phone',
    'ui_progressbar',
    'ui_settinghud',
    'ui_shop_electronic',
    'ui_shop_warung1',
    'ui_speedo',
    'ui_target',
    'ui_toll',
    'ui_warn',
]);

const CEF_UI_EXT_RE = /\.(html|css|js|json|png|jpg|jpeg|webp|svg|gif|ico|ttf|woff|woff2|mp3|ogg|wav)$/i;

function isSafeRelativePath(rel) {
    if (!rel || rel.includes('\0') || rel.includes('\\')) return false;
    const segments = rel.split('/');
    for (const seg of segments) {
        if (!seg || seg === '.' || seg === '..' || seg.startsWith('.')) return false;
    }
    return true;
}

function containPath(baseDir, relPath) {
    const resolved = path.resolve(baseDir, relPath);
    const prefix = baseDir.endsWith(path.sep) ? baseDir : baseDir + path.sep;
    return resolved.startsWith(prefix) ? resolved : null;
}

function createResolver(modelsDir, options = {}) {
    const dirs = {
        skins: path.join(modelsDir, 'skins'),
        clothes: path.join(modelsDir, 'clothes'),
        interior: path.join(modelsDir, 'interior'),
        vehicles: path.join(modelsDir, 'vehicles'),
        anims: path.join(modelsDir, 'anims'),
        timecy: path.join(modelsDir, 'timecy'),
    };
    const jpegFallback = options.jpegFallback !== false;
    const cefUiRootDir = options.cefUiRootDir || null;
    const customClothesUiDir = options.customClothesUiDir || null;

    function resolveWithFallback(candidate) {
        if (fs.existsSync(candidate)) return candidate;
        // 300 legacy textures in models/clothes/ are .jpeg while sampx_char.inc requests .png
        if (jpegFallback && /\.png$/i.test(candidate)) {
            const altJpeg = candidate.replace(/\.png$/i, '.jpeg');
            if (fs.existsSync(altJpeg)) return altJpeg;
            const altJpg = candidate.replace(/\.png$/i, '.jpg');
            if (fs.existsSync(altJpg)) return altJpg;
        }
        return null;
    }

    function resolve(rawUrl) {
        let decoded;
        try {
            decoded = decodeURIComponent(String(rawUrl || '/').split('?')[0]);
        } catch {
            return null;
        }

        const trimmed = decoded.replace(/^\/+/, '');
        if (!isSafeRelativePath(trimmed)) return null;

        if (customClothesUiDir && trimmed.toLowerCase().startsWith('ui/custom-clothes/')) {
            const rel = trimmed.slice('ui/custom-clothes/'.length);
            if (!/\.(html|css|js|png|jpg|jpeg|webp|svg|ttf|woff|woff2)$/i.test(rel)) return null;
            return containPath(customClothesUiDir, rel);
        }

        if (cefUiRootDir && trimmed.toLowerCase().startsWith('ui/')) {
            const rest = trimmed.slice(3);
            const slashIdx = rest.indexOf('/');
            if (slashIdx > 0) {
                const uiName = rest.slice(0, slashIdx).toLowerCase();
                const rel = rest.slice(slashIdx + 1);
                if (ALLOWED_HTTP_CEF_UIS.has(uiName) && CEF_UI_EXT_RE.test(rel)) {
                    return containPath(path.join(cefUiRootDir, uiName), rel);
                }
            }
        }

        if (trimmed.toLowerCase().startsWith('clothes/')) {
            const rel = trimmed.slice('clothes/'.length);
            if (!/\.(png|jpg|jpeg|webp)$/i.test(rel)) return null;
            const target = containPath(dirs.clothes, rel);
            return target ? resolveWithFallback(target) : null;
        }

        if (trimmed.includes('/')) return null;

        let match = trimmed.match(/^(male|female|male_police|female_police)\.(dff|txd)$/i);
        if (match) {
            const fileName = `${match[1].toLowerCase()}.${match[2].toLowerCase()}`;
            return containPath(dirs.skins, fileName);
        }

        match = trimmed.match(/^skin_(\d+)\.(dff|txd)$/i);
        if (match) {
            return containPath(dirs.skins, `${match[1]}.${match[2].toLowerCase()}`);
        }

        match = trimmed.match(/^veh_(\d+)\.(dff|txd)$/i);
        if (match) {
            return containPath(dirs.vehicles, `${match[1]}/model.${match[2].toLowerCase()}`);
        }

        match = trimmed.match(/^veh_(\d+)_(engine|acceleration|deacceleration)\.(wav|ogg)$/i);
        if (match) {
            return containPath(dirs.vehicles, `${match[1]}/${match[2].toLowerCase()}.${match[3].toLowerCase()}`);
        }

        if (/^[a-z0-9_-]+\.(dff|txd|col|ifp)$/i.test(trimmed)) {
            const interiorCandidate = containPath(dirs.interior, trimmed);
            if (interiorCandidate && fs.existsSync(interiorCandidate)) {
                return interiorCandidate;
            }
        }

        if (/^[a-z0-9_-]+\.ifp$/i.test(trimmed)) {
            return containPath(dirs.anims, trimmed);
        }

        if (/^[a-z0-9_-]+\.dat$/i.test(trimmed)) {
            return containPath(dirs.timecy, trimmed);
        }

        return null;
    }

    function getMimeType(filePath) {
        return MIME_TYPES[path.extname(filePath).toLowerCase()] || 'application/octet-stream';
    }

    function getHealthReport() {
        const missingCarrierSkins = CARRIER_SKINS.filter(
            (name) => !fs.existsSync(path.join(dirs.skins, name))
        );
        return {
            dirs: Object.fromEntries(
                Object.entries(dirs).map(([k, v]) => [k, fs.existsSync(v)])
            ),
            missingCarrierSkins,
        };
    }

    return { resolve, getMimeType, getHealthReport, dirs };
}

module.exports = { createResolver, CARRIER_SKINS };
