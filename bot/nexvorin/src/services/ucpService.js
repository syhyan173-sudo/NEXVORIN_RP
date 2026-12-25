import { pool, withTransaction } from '../db.js';

export class UcpError extends Error {
  constructor(code, message) {
    super(message);
    this.name = 'UcpError';
    this.code = code;
  }
}

export const UCP_ERROR_MESSAGES = Object.freeze({
  UCP_TAKEN: 'Nama UCP tersebut sudah terdaftar. Gunakan **Check UCP** untuk melihat status akunmu.',
  UCP_LINKED_OTHER_DISCORD: 'Nama UCP tersebut sudah terhubung ke akun Discord lain.',
  DISCORD_LIMIT: 'Akun Discord ini sudah mencapai batas jumlah UCP yang diizinkan.',
  BUSY: 'Sistem sedang memproses pendaftaran lain. Silakan coba lagi beberapa detik lagi.',
  NOT_REGISTERED: 'Kamu belum terdaftar. Klik **Daftar UCP** terlebih dahulu.',
  INCOMPLETE_ACCOUNT: 'Data akun UCP belum lengkap. Silakan hubungi admin.',
  ALREADY_VERIFIED: 'Akun UCP kamu sudah terverifikasi. Silakan login di game.',
  UCP_NOT_FOUND: 'UCP tersebut tidak ditemukan di whitelist.',
  UCP_NAME_TAKEN: 'Nama UCP tersebut sudah digunakan oleh akun lain.',
  ACCOUNT_NOT_FOUND: 'Akun UCP tidak ditemukan di player_ucp.',
});

function ucpTaken() {
  return new UcpError('UCP_TAKEN', UCP_ERROR_MESSAGES.UCP_TAKEN);
}

export async function getAccountByDiscordId(discordId) {
  const [rows] = await pool.execute(
    `SELECT w.ucp AS whitelist_ucp,
            w.verify,
            w.discordid,
            w.date AS whitelist_date,
            u.ID AS account_id,
            u.UCP AS account_ucp,
            u.Register_Date,
            u.Last_Login,
            u.Blocked
       FROM whitelists w
       LEFT JOIN player_ucp u ON u.UCP = w.ucp
      WHERE w.discordid = ?
      ORDER BY (u.ID IS NOT NULL) DESC, w.id DESC
      LIMIT 1`,
    [discordId],
  );
  return rows[0] ?? null;
}

export async function registerUcp({ discordId, ucp, passwordHash, code, maxUcpPerDiscord }) {
  const lockName = `ucp_register:${ucp.toLowerCase()}`;
  const connection = await pool.getConnection();
  let locked = false;
  let transactionStarted = false;

  try {
    const [lockRows] = await connection.execute('SELECT GET_LOCK(?, 5) AS acquired', [lockName]);
    if (Number(lockRows[0]?.acquired) !== 1) {
      throw new UcpError('BUSY', UCP_ERROR_MESSAGES.BUSY);
    }
    locked = true;

    await connection.beginTransaction();
    transactionStarted = true;

    const [existingAccounts] = await connection.execute(
      'SELECT ID FROM player_ucp WHERE UCP = ? LIMIT 1 FOR UPDATE',
      [ucp],
    );
    if (existingAccounts.length > 0) throw ucpTaken();

    const [linkedRows] = await connection.execute(
      'SELECT ucp FROM whitelists WHERE discordid = ? FOR UPDATE',
      [discordId],
    );
    const otherLinks = linkedRows.filter((row) => String(row.ucp).toLowerCase() !== ucp.toLowerCase());
    if (otherLinks.length >= maxUcpPerDiscord) {
      throw new UcpError('DISCORD_LIMIT', UCP_ERROR_MESSAGES.DISCORD_LIMIT);
    }

    const [existingWhitelist] = await connection.execute(
      'SELECT id, ucp, discordid, verify, recovery FROM whitelists WHERE ucp = ? LIMIT 1 FOR UPDATE',
      [ucp],
    );

    let createdWhitelist = false;
    let previousWhitelist = null;

    if (existingWhitelist.length > 0) {
      const row = existingWhitelist[0];
      if (row.discordid && row.discordid !== discordId) {
        throw new UcpError('UCP_LINKED_OTHER_DISCORD', UCP_ERROR_MESSAGES.UCP_LINKED_OTHER_DISCORD);
      }
      previousWhitelist = {
        discordid: row.discordid,
        verify: row.verify,
        recovery: row.recovery,
      };
      await connection.execute(
        'UPDATE whitelists SET discordid = ?, verify = ?, recovery = -1 WHERE id = ?',
        [discordId, code, row.id],
      );
    } else {
      await connection.execute(
        'INSERT INTO whitelists (ucp, verify, recovery, discordid, `date`) VALUES (?, ?, -1, ?, NOW())',
        [ucp, code, discordId],
      );
      createdWhitelist = true;
    }

    await connection.execute(
      "INSERT INTO player_ucp (UCP, IP, Password, Register_Date, Last_Login) VALUES (?, '', ?, NOW(), NOW())",
      [ucp, passwordHash],
    );

    await connection.commit();
    transactionStarted = false;

    return { ucp, discordId, passwordHash, code, createdWhitelist, previousWhitelist };
  } catch (error) {
    if (transactionStarted) {
      try {
        await connection.rollback();
      } catch {
        // rollback failure tidak boleh menutupi error asli
      }
    }
    if (error?.code === 'ER_DUP_ENTRY') throw ucpTaken();
    throw error;
  } finally {
    if (locked) {
      try {
        await connection.execute('SELECT RELEASE_LOCK(?)', [lockName]);
      } catch {
        // lock akan lepas saat koneksi ditutup jika RELEASE_LOCK gagal
      }
    }
    connection.release();
  }
}

export async function rollbackRegistration(registration) {
  const { ucp, discordId, passwordHash, code, createdWhitelist, previousWhitelist } = registration;
  await withTransaction(async (connection) => {
    await connection.execute('DELETE FROM player_ucp WHERE UCP = ? AND Password = ?', [ucp, passwordHash]);
    if (createdWhitelist) {
      await connection.execute(
        'DELETE FROM whitelists WHERE ucp = ? AND discordid = ? AND verify = ?',
        [ucp, discordId, code],
      );
    } else {
      await connection.execute(
        'UPDATE whitelists SET discordid = ?, verify = ?, recovery = ? WHERE ucp = ? AND discordid = ? AND verify = ?',
        [previousWhitelist.discordid, previousWhitelist.verify, previousWhitelist.recovery, ucp, discordId, code],
      );
    }
  });
}

export async function linkLegacyUcp({ ucp, discordId, maxUcpPerDiscord }) {
  return withTransaction(async (connection) => {
    const [whitelistRows] = await connection.execute(
      'SELECT id, ucp, discordid FROM whitelists WHERE LOWER(ucp) = LOWER(?) LIMIT 1 FOR UPDATE',
      [ucp],
    );
    if (whitelistRows.length === 0) {
      throw new UcpError('UCP_NOT_FOUND', UCP_ERROR_MESSAGES.UCP_NOT_FOUND);
    }

    const row = whitelistRows[0];
    const [accountRows] = await connection.execute(
      'SELECT ID FROM player_ucp WHERE UCP = ? LIMIT 1 FOR UPDATE',
      [row.ucp],
    );
    if (accountRows.length === 0) {
      throw new UcpError('INCOMPLETE_ACCOUNT', UCP_ERROR_MESSAGES.INCOMPLETE_ACCOUNT);
    }

    if (row.discordid === discordId) {
      return { ucp: row.ucp, alreadyLinked: true };
    }
    if (row.discordid) {
      throw new UcpError('UCP_LINKED_OTHER_DISCORD', UCP_ERROR_MESSAGES.UCP_LINKED_OTHER_DISCORD);
    }

    const [linkedRows] = await connection.execute(
      'SELECT ucp FROM whitelists WHERE discordid = ? FOR UPDATE',
      [discordId],
    );
    if (linkedRows.length >= maxUcpPerDiscord) {
      throw new UcpError('DISCORD_LIMIT', UCP_ERROR_MESSAGES.DISCORD_LIMIT);
    }

    await connection.execute('UPDATE whitelists SET discordid = ? WHERE id = ?', [discordId, row.id]);
    return { ucp: row.ucp, alreadyLinked: false };
  });
}

export async function resetPassword({ discordId, passwordHash }) {
  return withTransaction(async (connection) => {
    const [rows] = await connection.execute(
      `SELECT w.ucp AS ucp, u.ID AS account_id
         FROM whitelists w
         LEFT JOIN player_ucp u ON u.UCP = w.ucp
        WHERE w.discordid = ?
        ORDER BY (u.ID IS NOT NULL) DESC, w.id DESC
        LIMIT 1
        FOR UPDATE`,
      [discordId],
    );
    if (rows.length === 0) {
      throw new UcpError('NOT_REGISTERED', UCP_ERROR_MESSAGES.NOT_REGISTERED);
    }

    const row = rows[0];
    if (!row.account_id) {
      throw new UcpError('INCOMPLETE_ACCOUNT', UCP_ERROR_MESSAGES.INCOMPLETE_ACCOUNT);
    }

    await connection.execute('UPDATE player_ucp SET Password = ? WHERE ID = ?', [
      passwordHash,
      row.account_id,
    ]);
    return { ucp: row.ucp };
  });
}

export async function resendVerificationCode({ discordId, code }) {
  return withTransaction(async (connection) => {
    const [rows] = await connection.execute(
      'SELECT ucp, verify FROM whitelists WHERE discordid = ? ORDER BY id DESC LIMIT 1 FOR UPDATE',
      [discordId],
    );
    if (rows.length === 0) {
      throw new UcpError('NOT_REGISTERED', UCP_ERROR_MESSAGES.NOT_REGISTERED);
    }

    const row = rows[0];
    const [accounts] = await connection.execute('SELECT ID FROM player_ucp WHERE UCP = ? LIMIT 1', [row.ucp]);
    if (accounts.length === 0) {
      throw new UcpError('INCOMPLETE_ACCOUNT', UCP_ERROR_MESSAGES.INCOMPLETE_ACCOUNT);
    }
    if (Number(row.verify) === -1) {
      throw new UcpError('ALREADY_VERIFIED', UCP_ERROR_MESSAGES.ALREADY_VERIFIED);
    }

    await connection.execute(
      'UPDATE whitelists SET verify = ? WHERE ucp = ? AND discordid = ?',
      [code, row.ucp, discordId],
    );
    return { ucp: row.ucp, discordId, oldCode: row.verify, newCode: code };
  });
}

export async function revertResend({ ucp, discordId, oldCode, newCode }) {
  await withTransaction(async (connection) => {
    await connection.execute(
      'UPDATE whitelists SET verify = ? WHERE ucp = ? AND discordid = ? AND verify = ?',
      [oldCode, ucp, discordId, newCode],
    );
  });
}

async function selectWhitelistForUpdate(connection, ucp) {
  const [rows] = await connection.execute(
    'SELECT id, ucp, verify, discordid FROM whitelists WHERE ucp = ? LIMIT 1 FOR UPDATE',
    [ucp],
  );
  return rows[0] ?? null;
}

async function selectAccountForUpdate(connection, ucp) {
  const [rows] = await connection.execute(
    'SELECT ID, UCP FROM player_ucp WHERE UCP = ? LIMIT 1 FOR UPDATE',
    [ucp],
  );
  return rows[0] ?? null;
}

export async function getUcpDetail(ucp) {
  const connection = await pool.getConnection();
  try {
    const [whitelistRows] = await connection.execute(
      'SELECT id AS whitelist_id, ucp AS whitelist_ucp, verify, recovery, discordid, `date` AS whitelist_date, allowed FROM whitelists WHERE ucp = ? LIMIT 1',
      [ucp],
    );
    const [accountRows] = await connection.execute(
      `SELECT ID AS account_id, UCP AS account_ucp, Register_Date, Last_Login, Blocked,
              Block_Duration, Block_Reason, Block_AdminName, Block_IssuedDate
         FROM player_ucp
        WHERE UCP = ?
        LIMIT 1`,
      [ucp],
    );

    const whitelist = whitelistRows[0] ?? null;
    const account = accountRows[0] ?? null;
    if (!whitelist && !account) return null;

    const names = [...new Set([whitelist?.whitelist_ucp, account?.account_ucp].filter(Boolean))];
    const placeholders = names.map(() => '?').join(',');
    const [characters] = await connection.execute(
      `SELECT pID, Char_Name, Char_Level
         FROM player_characters
        WHERE Char_UCP IN (${placeholders})
        ORDER BY pID ASC
        LIMIT 25`,
      names,
    );
    const [[countRow]] = await connection.execute(
      `SELECT COUNT(*) AS total FROM player_characters WHERE Char_UCP IN (${placeholders})`,
      names,
    );

    return { whitelist, account, characters, characterCount: Number(countRow.total) };
  } finally {
    connection.release();
  }
}

export async function listUcps({ page = 0, pageSize = 25 } = {}) {
  const size = Math.min(Math.max(Number.parseInt(pageSize, 10) || 25, 1), 25);
  const [[countRow]] = await pool.execute('SELECT COUNT(*) AS total FROM whitelists');
  const total = Number(countRow.total);
  const totalPages = Math.max(1, Math.ceil(total / size));
  const current = Math.min(Math.max(Number.parseInt(page, 10) || 0, 0), totalPages - 1);
  const offset = current * size;

  const [rows] = await pool.execute(
    `SELECT w.id AS whitelist_id, w.ucp, w.verify, w.discordid, w.date AS whitelist_date,
            u.ID AS account_id, u.Blocked,
            (SELECT COUNT(*) FROM player_characters c WHERE c.Char_UCP = w.ucp) AS characters
       FROM whitelists w
       LEFT JOIN player_ucp u ON u.UCP = w.ucp
      ORDER BY w.id DESC
      LIMIT ${size} OFFSET ${offset}`,
  );

  return { rows, total, page: current, pageSize: size, totalPages };
}

export async function renameUcp({ currentUcp, newUcp }) {
  return withTransaction(async (connection) => {
    const whitelist = await selectWhitelistForUpdate(connection, currentUcp);
    const account = await selectAccountForUpdate(connection, currentUcp);
    if (!whitelist && !account) {
      throw new UcpError('UCP_NOT_FOUND', UCP_ERROR_MESSAGES.UCP_NOT_FOUND);
    }

    const [takenWhitelists] = await connection.execute(
      'SELECT id FROM whitelists WHERE ucp = ? LIMIT 1 FOR UPDATE',
      [newUcp],
    );
    const [takenAccounts] = await connection.execute(
      'SELECT ID FROM player_ucp WHERE UCP = ? LIMIT 1 FOR UPDATE',
      [newUcp],
    );
    const whitelistConflict = takenWhitelists.some((row) => !whitelist || row.id !== whitelist.id);
    const accountConflict = takenAccounts.some((row) => !account || row.ID !== account.ID);
    if (whitelistConflict || accountConflict) {
      throw new UcpError('UCP_NAME_TAKEN', UCP_ERROR_MESSAGES.UCP_NAME_TAKEN);
    }

    const oldNames = [...new Set([whitelist?.ucp, account?.UCP].filter(Boolean))];
    const placeholders = oldNames.map(() => '?').join(',');

    if (whitelist) {
      await connection.execute('UPDATE whitelists SET ucp = ? WHERE id = ?', [newUcp, whitelist.id]);
    }
    if (account) {
      await connection.execute('UPDATE player_ucp SET UCP = ? WHERE ID = ?', [newUcp, account.ID]);
    }
    const [characterResult] = await connection.execute(
      `UPDATE player_characters SET Char_UCP = ?, Char_AdminName = ? WHERE Char_UCP IN (${placeholders})`,
      [newUcp, newUcp, ...oldNames],
    );

    return {
      oldUcp: whitelist?.ucp ?? account.UCP,
      newUcp,
      characters: characterResult.affectedRows,
    };
  });
}

export async function deleteUcp({ ucp }) {
  return withTransaction(async (connection) => {
    const whitelist = await selectWhitelistForUpdate(connection, ucp);
    const account = await selectAccountForUpdate(connection, ucp);
    if (!whitelist && !account) {
      throw new UcpError('UCP_NOT_FOUND', UCP_ERROR_MESSAGES.UCP_NOT_FOUND);
    }

    const names = [...new Set([whitelist?.ucp, account?.UCP].filter(Boolean))];
    const placeholders = names.map(() => '?').join(',');
    let deletedCharacters = 0;
    if (names.length > 0) {
      const [characterResult] = await connection.execute(
        `DELETE FROM player_characters WHERE Char_UCP IN (${placeholders})`,
        names,
      );
      deletedCharacters = characterResult.affectedRows;
    }
    if (whitelist) {
      await connection.execute('DELETE FROM whitelists WHERE id = ?', [whitelist.id]);
    }
    if (account) {
      await connection.execute('DELETE FROM player_ucp WHERE ID = ?', [account.ID]);
    }

    return {
      ucp: whitelist?.ucp ?? account.UCP,
      deletedCharacters,
      hadWhitelist: Boolean(whitelist),
      hadAccount: Boolean(account),
    };
  });
}

export async function verifyUcp({ ucp }) {
  return withTransaction(async (connection) => {
    const whitelist = await selectWhitelistForUpdate(connection, ucp);
    if (!whitelist) {
      throw new UcpError('UCP_NOT_FOUND', UCP_ERROR_MESSAGES.UCP_NOT_FOUND);
    }
    await connection.execute('UPDATE whitelists SET verify = -1 WHERE id = ?', [whitelist.id]);
    return { ucp: whitelist.ucp };
  });
}

export async function setUcpBlocked({ ucp, blocked, reason = '', adminName = '' }) {
  return withTransaction(async (connection) => {
    const account = await selectAccountForUpdate(connection, ucp);
    if (!account) {
      throw new UcpError('ACCOUNT_NOT_FOUND', UCP_ERROR_MESSAGES.ACCOUNT_NOT_FOUND);
    }

    if (blocked) {
      await connection.execute(
        'UPDATE player_ucp SET Blocked = 1, Block_Duration = 0, Block_Reason = ?, Block_AdminName = ?, Block_IssuedDate = NOW() WHERE ID = ?',
        [String(reason).slice(0, 128), String(adminName).slice(0, 24), account.ID],
      );
    } else {
      await connection.execute(
        "UPDATE player_ucp SET Blocked = 0, Block_Duration = 0, Block_Reason = '', Block_AdminName = '', Block_IssuedDate = '' WHERE ID = ?",
        [account.ID],
      );
    }
    return { ucp: account.UCP, blocked: Boolean(blocked) };
  });
}

export async function adminResetPassword({ ucp, passwordHash }) {
  return withTransaction(async (connection) => {
    const account = await selectAccountForUpdate(connection, ucp);
    if (!account) {
      throw new UcpError('ACCOUNT_NOT_FOUND', UCP_ERROR_MESSAGES.ACCOUNT_NOT_FOUND);
    }
    await connection.execute('UPDATE player_ucp SET Password = ? WHERE ID = ?', [passwordHash, account.ID]);
    return { ucp: account.UCP };
  });
}

async function selectUcpRelationNames(connection, ucp, { lock = false } = {}) {
  const suffix = lock ? ' FOR UPDATE' : '';
  const [whitelistRows] = await connection.execute(
    `SELECT ucp FROM whitelists WHERE ucp = ? LIMIT 1${suffix}`,
    [ucp],
  );
  const [accountRows] = await connection.execute(
    `SELECT UCP FROM player_ucp WHERE UCP = ? LIMIT 1${suffix}`,
    [ucp],
  );
  return [...new Set([ucp, whitelistRows[0]?.ucp, accountRows[0]?.UCP].filter(Boolean))];
}

export async function getUcpCharacters(ucp, { page = 0, pageSize = 25 } = {}) {
  const size = Math.min(Math.max(Number.parseInt(pageSize, 10) || 25, 1), 25);
  const connection = await pool.getConnection();
  try {
    const names = await selectUcpRelationNames(connection, ucp);
    const placeholders = names.map(() => '?').join(',');
    const [[countRow]] = await connection.execute(
      `SELECT COUNT(*) AS total FROM player_characters WHERE Char_UCP IN (${placeholders})`,
      names,
    );
    const total = Number(countRow.total);
    const totalPages = Math.max(1, Math.ceil(total / size));
    const current = Math.min(Math.max(Number.parseInt(page, 10) || 0, 0), totalPages - 1);
    const offset = current * size;
    const [characters] = await connection.execute(
      `SELECT pID, Char_Name, Char_Level, Char_UCP
         FROM player_characters
        WHERE Char_UCP IN (${placeholders})
        ORDER BY pID ASC
        LIMIT ${size} OFFSET ${offset}`,
      names,
    );
    return { characters, characterCount: total, page: current, pageSize: size, totalPages };
  } finally {
    connection.release();
  }
}

export async function getUcpCharacter({ ucp, pID }) {
  const connection = await pool.getConnection();
  try {
    const names = await selectUcpRelationNames(connection, ucp);
    const placeholders = names.map(() => '?').join(',');
    const [rows] = await connection.execute(
      `SELECT pID, Char_Name, Char_Level, Char_UCP, Char_RegisterDate, Char_LastLogin
         FROM player_characters
        WHERE pID = ? AND Char_UCP IN (${placeholders})
        LIMIT 1`,
      [pID, ...names],
    );
    return rows[0] ?? null;
  } finally {
    connection.release();
  }
}

export async function deleteUcpCharacter({ ucp, pID }) {
  return withTransaction(async (connection) => {
    const names = await selectUcpRelationNames(connection, ucp, { lock: true });
    const placeholders = names.map(() => '?').join(',');
    const [rows] = await connection.execute(
      `SELECT pID, Char_Name
         FROM player_characters
        WHERE pID = ? AND Char_UCP IN (${placeholders})
        LIMIT 1
        FOR UPDATE`,
      [pID, ...names],
    );
    if (rows.length === 0) {
      return { ucp, pID, characterName: null, deleted: false };
    }

    await connection.execute(
      `DELETE FROM player_characters WHERE pID = ? AND Char_UCP IN (${placeholders})`,
      [pID, ...names],
    );
    return { ucp, pID, characterName: rows[0].Char_Name, deleted: true };
  });
}

export async function unlinkDiscord({ ucp }) {
  return withTransaction(async (connection) => {
    const whitelist = await selectWhitelistForUpdate(connection, ucp);
    if (!whitelist) {
      throw new UcpError('UCP_NOT_FOUND', UCP_ERROR_MESSAGES.UCP_NOT_FOUND);
    }
    if (!whitelist.discordid) {
      return { ucp: whitelist.ucp, discordId: '', changed: false };
    }
    await connection.execute("UPDATE whitelists SET discordid = '' WHERE id = ?", [whitelist.id]);
    return { ucp: whitelist.ucp, discordId: whitelist.discordid, changed: true };
  });
}
