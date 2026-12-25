
#if defined _PHONE_WA_INC
	#endinput
#endif
#define _PHONE_WA_INC

#define WA_MAX_PARTS		1500
#define WA_FETCH_BATCH		150
#define WA_NUMBER_MAX		32
#define WA_STATUS_TTL		86400
#define WA_CHAT_MEDIA_TTL	2592000

forward OnPhoneWaUp(playerid, browserid, mid, idx, c0, c1, c2, c3, c4, c5, c6, c7);
forward OnPhoneWaUpDone(playerid, browserid, mid, parts, mkind);
forward OnPhoneWaSendMedia(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, mid, btype, pid);
forward OnPhoneWaFetch(playerid, browserid, mid);
forward OnPhoneWaFetchMeta(playerid, mid);
forward OnPhoneWaPartRows(playerid, mid, afterIdx);
forward PhoneWaFetchBatch(playerid, mid, afterIdx);
forward OnPhoneWaStatusPost(playerid, browserid, mid, kind, bg, capMid);
forward OnPhoneWaStatusEdit(playerid, browserid, pid, mid, field);
forward OnPhoneWaStatusDelete(playerid, browserid, pid);
forward OnPhoneWaStatusList(playerid, browserid);
forward OnPhoneWaStatusRows(playerid);
forward OnPhoneWaBioSet(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneWaBioReq(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneWaBioLoaded(playerid, const num[]);
forward OnPhoneWaAvSet(playerid, browserid, mid, midBig);
forward OnPhoneWaAvSetOld(playerid, mid, midBig);
forward OnPhoneWaAvReq(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneWaAvLoaded(playerid, const num[]);
forward OnPhoneWaLike(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, pid, isOn);
forward OnPhoneWaView(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, pid);
forward PhoneWaCleanup();
forward PhoneWaCreateTables();

stock PhoneWaMyNumber(playerid, dest[], size)
{
	format(dest, size, "%s", PlayerPhoneData[playerid][phoneNumber]);
	PhoneDigitsOnly(dest);
	return 1;
}

stock bool:PhoneWaIsContact(playerid, const number[])
{
	for(new i = 0; i < MAX_CONTACTS; i++)
	{
		if(!ContactData[playerid][i][contactExists]) continue;

		new digits[64];
		format(digits, sizeof(digits), "%s", ContactData[playerid][i][contactNumber]);
		PhoneDigitsOnly(digits);

		if(!strcmp(digits, number)) return true;
	}
	return false;
}

stock PhoneWaAllowed(playerid, browserid)
{
	if(browserid != PHONE_CEF_BROWSER) return 0;
	if(!PhoneCefReady[playerid]) return 0;
	return PlayerHasItem(playerid, "Smartphone");
}

PhoneWaCreateTables()
{
	static bool:created = false;
	if(created) return 1;
	created = true;

	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_media` (`id` INT NOT NULL, `sender` VARCHAR(32) NOT NULL DEFAULT '', `kind` TINYINT NOT NULL DEFAULT 0, `parts` INT NOT NULL DEFAULT 0, `created` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_kind_created` (`kind`, `created`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_media_part` (`mid` INT NOT NULL, `idx` INT NOT NULL, `part` VARCHAR(40) NOT NULL DEFAULT '', PRIMARY KEY (`mid`, `idx`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_posts` (`id` INT NOT NULL AUTO_INCREMENT, `owner` VARCHAR(32) NOT NULL, `kind` TINYINT NOT NULL DEFAULT 0, `bg` TINYINT NOT NULL DEFAULT 0, `mid` INT NOT NULL, `cap_mid` INT NOT NULL DEFAULT 0, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_owner` (`owner`), KEY `idx_posted` (`posted`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_post_like` (`pid` INT NOT NULL, `liker` VARCHAR(32) NOT NULL, PRIMARY KEY (`pid`, `liker`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_post_view` (`pid` INT NOT NULL, `viewer` VARCHAR(32) NOT NULL, PRIMARY KEY (`pid`, `viewer`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_chat_hidden` (`owner` VARCHAR(32) NOT NULL, `peer` VARCHAR(32) NOT NULL, `hidden_at` INT NOT NULL DEFAULT 0, PRIMARY KEY (`owner`, `peer`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_chat_state` (`owner` VARCHAR(32) NOT NULL, `peer` VARCHAR(32) NOT NULL, `delivered_upto` INT NOT NULL DEFAULT 0, `read_upto` INT NOT NULL DEFAULT 0, PRIMARY KEY (`owner`, `peer`), KEY `idx_peer` (`peer`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_presence` (`number` VARCHAR(32) NOT NULL, `last_seen` INT NOT NULL DEFAULT 0, PRIMARY KEY (`number`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_unread` (`owner` VARCHAR(32) NOT NULL, `peer` VARCHAR(32) NOT NULL, `cnt` INT NOT NULL DEFAULT 0, PRIMARY KEY (`owner`, `peer`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_bio` (`number` VARCHAR(32) NOT NULL, `bio` VARCHAR(32) NOT NULL DEFAULT '', PRIMARY KEY (`number`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `wa_avatar` (`number` VARCHAR(32) NOT NULL, `mid` INT NOT NULL DEFAULT 0, `mid_big` INT NOT NULL DEFAULT 0, PRIMARY KEY (`number`))");

	SetTimer("PhoneWaCleanup", 1800000, true);
	return 1;
}


public OnPhoneWaUp(playerid, browserid, mid, idx, c0, c1, c2, c3, c4, c5, c6, c7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || idx < 0 || idx >= WA_MAX_PARTS) return 1;

	new part[PHONE_TEXT_MAX], query[256];
	PhoneTextFromCells(part, sizeof(part), c0, c1, c2, c3, c4, c5, c6, c7);
	if(!strlen(part)) return 1;

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `wa_media_part` (`mid`, `idx`, `part`) VALUES (%d, %d, '%e')", mid, idx, part);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaUpDone(playerid, browserid, mid, parts, mkind)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || parts <= 0 || parts > WA_MAX_PARTS) return 1;
	if(mkind < 0 || mkind > 2) return 1;

	new sender[WA_NUMBER_MAX], query[320];
	PhoneWaMyNumber(playerid, sender, sizeof(sender));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `wa_media` (`id`, `sender`, `kind`, `parts`, `created`) VALUES (%d, '%e', %d, %d, %d)",
		mid, sender, mkind, parts, gettime());
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}


public OnPhoneWaSendMedia(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, mid, btype, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || (btype != 0 && btype != 1)) return 1;

	new number[PHONE_TEXT_MAX], senderPhone[WA_NUMBER_MAX], body[32], query[356];
	PhoneTextFromCells(number, sizeof(number), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneDigitsOnly(number);
	if(strlen(number) < 3) return 1;

	PhoneWaMyNumber(playerid, senderPhone, sizeof(senderPhone));
	if(btype && pid > 0) format(body, sizeof(body), "[Balas]#%d#%d", mid, pid);
	else if(btype) format(body, sizeof(body), "[Balas]#%d", mid);
	else format(body, sizeof(body), "[Foto]#%d", mid);

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `messages` (`TextTo`, `TextFrom`, `Message`, `Time`) VALUES('%e', '%e', '%e', '%d')",
		number, senderPhone, body, gettime());
	mysql_tquery(g_SQL, query, "", "");

	new bodyCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];
	PhonePackText(body, bodyCells);
	PhonePackText(senderPhone, numCells);

	foreach(new i : Player)
	{
		if(!IsPlayerConnected(i) || !PhoneCefReady[i]) continue;
		if(strcmp(PlayerPhoneData[i][phoneNumber], number, false)) continue;

		new fromName[32], nameCells[PHONE_TEXT_CELLS];
		PhoneNameForNumber(i, senderPhone, fromName, sizeof(fromName));
		PhonePackText(fromName, nameCells);

		CEF_EmitEvent(i, PHONE_CEF_BROWSER, "phone:receiveMessage",
			PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(bodyCells), PHONE_EMIT_TEXT(numCells));
	}
	return 1;
}


public OnPhoneWaFetch(playerid, browserid, mid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0) return 1;

	new query[128];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `parts` FROM `wa_media` WHERE `id` = %d LIMIT 1", mid);
	mysql_tquery(g_SQL, query, "OnPhoneWaFetchMeta", "ii", playerid, mid);
	return 1;
}

public OnPhoneWaFetchMeta(playerid, mid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	if(cache_num_rows() <= 0)
	{
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waMeta", PHONE_ARG_INT(mid), PHONE_ARG_INT(-1));
		return 1;
	}

	new parts;
	cache_get_value_name_int(0, "parts", parts);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waMeta", PHONE_ARG_INT(mid), PHONE_ARG_INT(parts));
	if(parts <= 0) return 1;

	PhoneWaFetchBatch(playerid, mid, -1);
	return 1;
}

stock PhoneWaFetchBatch(playerid, mid, afterIdx)
{
	new query[200];
	mysql_format(g_SQL, query, sizeof(query),
		"SELECT `idx`, `part` FROM `wa_media_part` WHERE `mid` = %d AND `idx` > %d ORDER BY `idx` ASC LIMIT %d",
		mid, afterIdx, WA_FETCH_BATCH);
	mysql_tquery(g_SQL, query, "OnPhoneWaPartRows", "iii", playerid, mid, afterIdx);
	return 1;
}

public OnPhoneWaPartRows(playerid, mid, afterIdx)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows(), last = afterIdx;
	for(new i = 0; i < rows; i++)
	{
		new idx, part[PHONE_TEXT_MAX], cells[PHONE_TEXT_CELLS];
		cache_get_value_name_int(i, "idx", idx);
		cache_get_value_name(i, "part", part);
		PhonePackText(part, cells);
		last = idx;

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waChunkIn",
			PHONE_ARG_INT(mid), PHONE_ARG_INT(idx), PHONE_EMIT_TEXT(cells));
	}

	if(rows >= WA_FETCH_BATCH) PhoneWaFetchBatch(playerid, mid, last);
	return 1;
}


public OnPhoneWaStatusPost(playerid, browserid, mid, kind, bg, capMid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || capMid < 0) return 1;
	if(kind != 0 && kind != 1) return 1;
	if(bg < 0 || bg > 7) bg = 0;

	new owner[WA_NUMBER_MAX], query[320];
	PhoneWaMyNumber(playerid, owner, sizeof(owner));
	if(!strlen(owner)) return 1;

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `wa_posts` (`owner`, `kind`, `bg`, `mid`, `cap_mid`, `posted`) VALUES ('%e', %d, %d, %d, %d, %d)",
		owner, kind, bg, mid, capMid, gettime());
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaStatusEdit(playerid, browserid, pid, mid, field)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;
	if(field == 0 && mid <= 0) return 1;
	if(field != 0 && field != 1) return 1;

	new owner[WA_NUMBER_MAX], query[256];
	PhoneWaMyNumber(playerid, owner, sizeof(owner));

	if(field == 0)
		mysql_format(g_SQL, query, sizeof(query), "UPDATE `wa_posts` SET `mid` = %d WHERE `id` = %d AND `owner` = '%e'", mid, pid, owner);
	else
		mysql_format(g_SQL, query, sizeof(query), "UPDATE `wa_posts` SET `cap_mid` = %d WHERE `id` = %d AND `owner` = '%e'", mid, pid, owner);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaStatusDelete(playerid, browserid, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new owner[WA_NUMBER_MAX], query[160];
	PhoneWaMyNumber(playerid, owner, sizeof(owner));

	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_posts` WHERE `id` = %d AND `owner` = '%e'", pid, owner);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaStatusList(playerid, browserid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waStatusClear");

	new me[WA_NUMBER_MAX], query[1200];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT p.id, p.owner, p.kind, p.bg, p.mid, p.cap_mid, p.posted, (SELECT COUNT(*) FROM `wa_post_like` l WHERE l.pid = p.id) AS likes, (SELECT COUNT(*) FROM `wa_post_like` l WHERE l.pid = p.id AND l.liker = '%e') AS liked, (SELECT COUNT(*) FROM `wa_post_view` v WHERE v.pid = p.id) AS viewers, (SELECT COUNT(*) FROM `wa_post_view` v2 WHERE v2.pid = p.id AND v2.viewer = '%e') AS seen FROM `wa_posts` p JOIN `wa_media` m ON m.id = p.mid WHERE p.posted > %d ORDER BY p.posted ASC",
		me, me, gettime() - WA_STATUS_TTL);
	mysql_tquery(g_SQL, query, "OnPhoneWaStatusRows", "i", playerid);
	return 1;
}

public OnPhoneWaStatusRows(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new me[WA_NUMBER_MAX], rows = cache_num_rows();
	PhoneWaMyNumber(playerid, me, sizeof(me));

	for(new i = 0; i < rows; i++)
	{
		new owner[WA_NUMBER_MAX];
		cache_get_value_name(i, "owner", owner);

		if(strcmp(owner, me) && !PhoneWaIsContact(playerid, owner)) continue;

		new pid, kind, bg, mid, capMid, posted, likes, liked, viewers, seen, cells[PHONE_TEXT_CELLS];
		cache_get_value_name_int(i, "id", pid);
		cache_get_value_name_int(i, "kind", kind);
		cache_get_value_name_int(i, "bg", bg);
		cache_get_value_name_int(i, "mid", mid);
		cache_get_value_name_int(i, "cap_mid", capMid);
		cache_get_value_name_int(i, "posted", posted);
		cache_get_value_name_int(i, "likes", likes);
		cache_get_value_name_int(i, "liked", liked);
		cache_get_value_name_int(i, "viewers", viewers);
		cache_get_value_name_int(i, "seen", seen);

		PhonePackText(owner, cells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waStatusItem",
			PHONE_EMIT_TEXT(cells), PHONE_ARG_INT(pid), PHONE_ARG_INT(kind), PHONE_ARG_INT(bg),
			PHONE_ARG_INT(mid), PHONE_ARG_INT(capMid), PHONE_ARG_INT(likes), PHONE_ARG_INT(liked),
			PHONE_ARG_INT(viewers), PHONE_ARG_INT(posted), PHONE_ARG_INT(seen));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waStatusCommit");
	return 1;
}

public OnPhoneWaLike(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, pid, isOn)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new owner[WA_NUMBER_MAX], liker[WA_NUMBER_MAX], query[256];
	PhoneTextFromCells(owner, sizeof(owner), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneDigitsOnly(owner);
	PhoneWaMyNumber(playerid, liker, sizeof(liker));
	if(!strlen(owner) || !strcmp(owner, liker)) return 1;

	if(isOn)
		mysql_format(g_SQL, query, sizeof(query), "INSERT IGNORE INTO `wa_post_like` (`pid`, `liker`) VALUES (%d, '%e')", pid, liker);
	else
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_post_like` WHERE `pid` = %d AND `liker` = '%e'", pid, liker);
	mysql_tquery(g_SQL, query, "", "");

	if(isOn)
	{
		new target = GetNumberOwner(owner);
		if(target != INVALID_PLAYER_ID && IsPlayerConnected(target) && PhoneCefReady[target])
		{
			new name[32], msg[PHONE_TEXT_MAX], cells[PHONE_TEXT_CELLS];
			PhoneNameForNumber(target, liker, name, sizeof(name));
			format(msg, sizeof(msg), "%s suka status Anda", name);
			PhonePackText(msg, cells);
			CEF_EmitEvent(target, PHONE_CEF_BROWSER, "phone:notify", PHONE_EMIT_TEXT(cells));
		}
	}
	return 1;
}

public OnPhoneWaView(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new owner[WA_NUMBER_MAX], viewer[WA_NUMBER_MAX], query[256];
	PhoneTextFromCells(owner, sizeof(owner), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneDigitsOnly(owner);
	PhoneWaMyNumber(playerid, viewer, sizeof(viewer));
	if(!strlen(owner) || !strcmp(owner, viewer)) return 1;

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `wa_post_view` (`pid`, `viewer`) VALUES (%d, '%e')", pid, viewer);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}


public PhoneWaCleanup()
{
	new query[256], now = gettime();

	mysql_format(g_SQL, query, sizeof(query), "DELETE p FROM `wa_media_part` p JOIN `wa_media` m ON m.id = p.mid WHERE m.kind = 1 AND m.created < %d", now - WA_STATUS_TTL);
	mysql_tquery(g_SQL, query, "", "");
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_media` WHERE `kind` = 1 AND `created` < %d", now - WA_STATUS_TTL);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query), "DELETE p FROM `wa_media_part` p JOIN `wa_media` m ON m.id = p.mid WHERE m.kind = 0 AND m.created < %d", now - WA_CHAT_MEDIA_TTL);
	mysql_tquery(g_SQL, query, "", "");
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_media` WHERE `kind` = 0 AND `created` < %d", now - WA_CHAT_MEDIA_TTL);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_posts` WHERE `posted` < %d", now - WA_STATUS_TTL);
	mysql_tquery(g_SQL, query, "", "");
	mysql_tquery(g_SQL, "DELETE FROM `wa_post_like` WHERE `pid` NOT IN (SELECT `id` FROM `wa_posts`)", "", "");
	mysql_tquery(g_SQL, "DELETE FROM `wa_post_view` WHERE `pid` NOT IN (SELECT `id` FROM `wa_posts`)", "", "");
	return 1;
}

public OnPhoneWaBioSet(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new bio[PHONE_TEXT_MAX], me[WA_NUMBER_MAX], query[256];
	PhoneTextFromCells(bio, sizeof(bio), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneWaMyNumber(playerid, me, sizeof(me));
	if(!strlen(me)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_bio` (`number`, `bio`) VALUES ('%e', '%e') ON DUPLICATE KEY UPDATE `bio`=VALUES(`bio`)", me, bio);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaBioReq(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new num[WA_NUMBER_MAX], query[160];
	PhoneTextFromCells(num, sizeof(num), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneDigitsOnly(num);
	if(!strlen(num)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `bio` FROM `wa_bio` WHERE `number`='%e' LIMIT 1", num);
	mysql_tquery(g_SQL, query, "OnPhoneWaBioLoaded", "is", playerid, num);
	return 1;
}

public OnPhoneWaBioLoaded(playerid, const num[])
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new bio[PHONE_TEXT_MAX] = "";
	if(cache_num_rows() > 0) cache_get_value_name(0, "bio", bio);

	new numStr[PHONE_TEXT_MAX], numCells[PHONE_TEXT_CELLS], bioCells[PHONE_TEXT_CELLS];
	format(numStr, sizeof(numStr), "%s", num);
	PhonePackText(numStr, numCells);
	PhonePackText(bio, bioCells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waBio", PHONE_EMIT_TEXT(numCells), PHONE_EMIT_TEXT(bioCells));
	return 1;
}


public OnPhoneWaAvSet(playerid, browserid, mid, midBig)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid < 0 || midBig < 0) return 1;
	if((mid == 0) != (midBig == 0)) return 1;
	if(mid != 0 && mid == midBig) return 1;

	new me[WA_NUMBER_MAX], query[160];
	PhoneWaMyNumber(playerid, me, sizeof(me));
	if(!strlen(me)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `mid`, `mid_big` FROM `wa_avatar` WHERE `number` = '%e' LIMIT 1", me);
	mysql_tquery(g_SQL, query, "OnPhoneWaAvSetOld", "iii", playerid, mid, midBig);
	return 1;
}

public OnPhoneWaAvSetOld(playerid, mid, midBig)
{
	if(!IsPlayerConnected(playerid)) return 1;

	new me[WA_NUMBER_MAX], query[512], oldMid, oldBig;
	PhoneWaMyNumber(playerid, me, sizeof(me));
	if(!strlen(me)) return 1;

	if(cache_num_rows() > 0)
	{
		cache_get_value_name_int(0, "mid", oldMid);
		cache_get_value_name_int(0, "mid_big", oldBig);
	}

	if(mid == 0)
	{
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_avatar` WHERE `number` = '%e'", me);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query),
			"INSERT INTO `wa_avatar` (`number`, `mid`, `mid_big`) SELECT '%e', %d, %d FROM DUAL WHERE (SELECT COUNT(*) FROM `wa_media` WHERE `id` IN (%d, %d) AND `sender` = '%e' AND `kind` = 2) = 2 ON DUPLICATE KEY UPDATE `mid` = VALUES(`mid`), `mid_big` = VALUES(`mid_big`)",
			me, mid, midBig, mid, midBig, me);
	}
	mysql_tquery(g_SQL, query, "", "");

	if(oldMid > 0 && oldMid != mid)
	{
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_media_part` WHERE `mid` IN (%d, %d)", oldMid, oldBig);
		mysql_tquery(g_SQL, query, "", "");
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `wa_media` WHERE `id` IN (%d, %d) AND `kind` = 2 AND `sender` = '%e'", oldMid, oldBig, me);
		mysql_tquery(g_SQL, query, "", "");
	}
	return 1;
}

public OnPhoneWaAvReq(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new num[WA_NUMBER_MAX], query[160];
	PhoneTextFromCells(num, sizeof(num), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneDigitsOnly(num);
	if(!strlen(num)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `mid`, `mid_big` FROM `wa_avatar` WHERE `number` = '%e' LIMIT 1", num);
	mysql_tquery(g_SQL, query, "OnPhoneWaAvLoaded", "is", playerid, num);
	return 1;
}

public OnPhoneWaAvLoaded(playerid, const num[])
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new mid, midBig;
	if(cache_num_rows() > 0)
	{
		cache_get_value_name_int(0, "mid", mid);
		cache_get_value_name_int(0, "mid_big", midBig);
	}

	new numStr[PHONE_TEXT_MAX], numCells[PHONE_TEXT_CELLS];
	format(numStr, sizeof(numStr), "%s", num);
	PhonePackText(numStr, numCells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waAv", PHONE_EMIT_TEXT(numCells), PHONE_ARG_INT(mid), PHONE_ARG_INT(midBig));
	return 1;
}
