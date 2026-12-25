
#if defined _PHONE_X_INC
	#endinput
#endif
#define _PHONE_X_INC

#define PX_MEDIA_KIND		2
#define PX_FEED_LIMIT		50
#define PX_USER_LIMIT		40
#define PX_COMMENT_LIMIT	200
#define PX_ACTIVITY_LIMIT	60
#define PX_POST_COOLDOWN	3000
#define PX_NAME_MAX		32

#define PX_FEED_ALL		0
#define PX_FEED_FOLLOWING	1

#define PX_SCOPE_FEED		0
#define PX_SCOPE_PROFILE	1
#define PX_SCOPE_ONE		2

#define PX_ACT_LIKE		0
#define PX_ACT_COMMENT		1
#define PX_ACT_DM		3
#define PX_ACT_FOLLOW		2

#define PX_USERS_FOLLOWERS	0
#define PX_USERS_FOLLOWING	1
#define PX_USERS_SUGGEST	3
#define PX_USERS_SEARCH		2

new PX_LastPost[MAX_PLAYERS];

forward OnPhoneXList(playerid, browserid, mode);
forward OnPhoneXMe(playerid, mode);
forward OnPhoneXFeedRows(playerid, scope);
forward OnPhoneXPost(playerid, browserid, textMid, imgMid, bg);
forward OnPhoneXLike(playerid, browserid, pid, isOn);
forward OnPhoneXComment(playerid, browserid, pid, textMid);
forward OnPhoneXComments(playerid, browserid, pid);
forward OnPhoneXCommentRows(playerid, pid);
forward OnPhoneXDelete(playerid, browserid, pid);
forward OnPhoneXPostOne(playerid, browserid, pid);
forward OnPhoneXFollow(playerid, browserid, uid, isOn);
forward OnPhoneXProfile(playerid, browserid, uid);
forward OnPhoneXProfileRows(playerid, uid);
forward OnPhoneXUsers(playerid, browserid, uid, mode);
forward OnPhoneXSearch(playerid, browserid, q0, q1, q2, q3, q4, q5, q6, q7);
forward OnPhoneXUserRows(playerid, mode);
forward OnPhoneXActivity(playerid, browserid);
forward OnPhoneXActivityRows(playerid);
forward OnPhoneXNotifyTarget(playerid, kind);
forward OnPhoneXChanged(playerid);
forward PhoneXCreateTables();

stock PhoneXTouch(playerid)
{
	new num[32], name[PX_NAME_MAX], query[320];

	PhoneWaMyNumber(playerid, num, sizeof(num));
	if(!strlen(num)) return 0;

	format(name, sizeof(name), "%s", AccountData[playerid][pName]);

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `x_users` (`num`, `uname`) VALUES ('%e', '%e') ON DUPLICATE KEY UPDATE `uname` = IF(`uname` = `num`, VALUES(`uname`), `uname`)",
		num, name);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

stock PhoneXEmitNotifyApp(playerid, const title[], const body[])
{
	NotifCam_Push(playerid, NOTIFCAM_APP_X, title, body);
	new appCells[PHONE_TEXT_CELLS], titleCells[PHONE_TEXT_CELLS], bodyCells[PHONE_TEXT_CELLS];

	PhonePackText("X", appCells);
	PhonePackText(title, titleCells);
	PhonePackText(body, bodyCells);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:notifyApp",
		PHONE_EMIT_TEXT(appCells), PHONE_EMIT_TEXT(titleCells), PHONE_EMIT_TEXT(bodyCells));
	return 1;
}

stock PhoneXNotifyPost(playerid, pid, kind)
{
	new query[320];

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT u.num FROM `x_posts` p JOIN `x_users` u ON u.uid = p.uid WHERE p.id = %d LIMIT 1", pid);
	mysql_tquery(g_SQL, query, "OnPhoneXNotifyTarget", "ii", playerid, kind);
	return 1;
}

stock PhoneXNotifyUser(playerid, uid, kind)
{
	new query[320];

	mysql_format(g_SQL, query, sizeof(query), "SELECT u.num FROM `x_users` u WHERE u.uid = %d LIMIT 1", uid);
	mysql_tquery(g_SQL, query, "OnPhoneXNotifyTarget", "ii", playerid, kind);
	return 1;
}

stock PhoneXBroadcast()
{
	foreach(new i : Player)
	{
		if(!IsPlayerConnected(i) || !PhoneCefReady[i]) continue;
		CEF_EmitEvent(i, PHONE_CEF_BROWSER, "phone:xRefresh");
	}
	return 1;
}

stock PhoneXQueryFeed(playerid, scope, mode, value)
{
	new me[32], query[2000], where[512];

	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT p.id, p.uid, p.text_mid, p.img_mid, p.posted, u.uname, u.avatar_mid, p.bg, (SELECT COUNT(*) FROM `x_likes` l WHERE l.pid = p.id) AS likes, (SELECT COUNT(*) FROM `x_likes` l JOIN `x_users` lu ON lu.uid = l.uid WHERE l.pid = p.id AND lu.num = '%e') AS liked, (SELECT COUNT(*) FROM `x_comments` c WHERE c.pid = p.id) AS comments, (SELECT COUNT(*) FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = p.uid) AS following, (u.num = '%e') AS mine, (SELECT COUNT(*) FROM `x_views` vw WHERE vw.pid = p.id) AS views FROM `x_posts` p JOIN `x_users` u ON u.uid = p.uid ",
		me, me, me);

	if(scope == PX_SCOPE_PROFILE)
		mysql_format(g_SQL, where, sizeof(where), "WHERE p.uid = %d", value);
	else if(scope == PX_SCOPE_ONE)
		mysql_format(g_SQL, where, sizeof(where), "WHERE p.id = %d", value);
	else if(mode == PX_FEED_FOLLOWING)
		mysql_format(g_SQL, where, sizeof(where), "WHERE p.uid = (SELECT x.uid FROM `x_users` x WHERE x.num = '%e') OR p.uid IN (SELECT f.followee FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e')", me, me);
	else
		format(where, sizeof(where), "WHERE p.id > 0");
	strcat(query, where, sizeof(query));

	format(where, sizeof(where), " ORDER BY p.posted DESC, p.id DESC LIMIT %d", PX_FEED_LIMIT);
	strcat(query, where, sizeof(query));

	mysql_tquery(g_SQL, query, "OnPhoneXFeedRows", "ii", playerid, scope);
	return 1;
}

stock PhoneXQueryUsers(playerid, mode, uid, const search[])
{
	new me[32], query[900];

	PhoneWaMyNumber(playerid, me, sizeof(me));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserClear", PHONE_ARG_INT(mode));

	if(mode == PX_USERS_SEARCH)
	{
		mysql_format(g_SQL, query, sizeof(query),
			"SELECT u.uid, u.uname, u.avatar_mid, (SELECT COUNT(*) FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid) AS isfollow, (u.num = '%e') AS isme FROM `x_users` u WHERE u.uname LIKE '%e' ORDER BY u.uname ASC LIMIT %d",
			me, me, search, PX_USER_LIMIT);
	}
	else if(mode == PX_USERS_FOLLOWERS)
	{
		mysql_format(g_SQL, query, sizeof(query),
			"SELECT u.uid, u.uname, u.avatar_mid, (SELECT COUNT(*) FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid) AS isfollow, (u.num = '%e') AS isme FROM `x_follows` f JOIN `x_users` u ON u.uid = f.follower WHERE f.followee = %d ORDER BY f.posted DESC LIMIT %d",
			me, me, uid, PX_USER_LIMIT);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query),
			"SELECT u.uid, u.uname, u.avatar_mid, (SELECT COUNT(*) FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid) AS isfollow, (u.num = '%e') AS isme FROM `x_follows` f JOIN `x_users` u ON u.uid = f.followee WHERE f.follower = %d ORDER BY f.posted DESC LIMIT %d",
			me, me, uid, PX_USER_LIMIT);
	}
	mysql_tquery(g_SQL, query, "OnPhoneXUserRows", "ii", playerid, mode);
	return 1;
}


public OnPhoneXList(playerid, browserid, mode)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mode != PX_FEED_ALL && mode != PX_FEED_FOLLOWING) mode = PX_FEED_ALL;
	if(!PhoneXTouch(playerid)) return 1;

	new me[32], query[320];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query), "SELECT `uid` FROM `x_users` WHERE `num` = '%e' LIMIT 1", me);
	mysql_tquery(g_SQL, query, "OnPhoneXMe", "ii", playerid, mode);
	return 1;
}

public OnPhoneXMe(playerid, mode)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new uid = 0;
	if(cache_num_rows() > 0) cache_get_value_name_int(0, "uid", uid);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xMe", PHONE_ARG_INT(uid));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xFeedClear", PHONE_ARG_INT(PX_SCOPE_FEED));
	PhoneXQueryFeed(playerid, PX_SCOPE_FEED, mode, 0);
	return 1;
}

public OnPhoneXFeedRows(playerid, scope)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();

	for(new i = 0; i < rows; i++)
	{
		new pid, uid, textMid, imgMid, posted, likes, liked, comments, following, mine, avatar, bg, views;
		new name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];

		cache_get_value_name_int(i, "id", pid);
		cache_get_value_name_int(i, "uid", uid);
		cache_get_value_name_int(i, "text_mid", textMid);
		cache_get_value_name_int(i, "img_mid", imgMid);
		cache_get_value_name_int(i, "posted", posted);
		cache_get_value_name_int(i, "likes", likes);
		cache_get_value_name_int(i, "liked", liked);
		cache_get_value_name_int(i, "comments", comments);
		cache_get_value_name_int(i, "following", following);
		cache_get_value_name_int(i, "avatar_mid", avatar);
		cache_get_value_name_int(i, "bg", bg);
		cache_get_value_name_int(i, "views", views);
		cache_get_value_name_int(i, "mine", mine);
		cache_get_value_name(i, "uname", name);

		PhonePackText(name, cells);

		new flags = (liked ? 1 : 0) | (following ? 2 : 0) | (mine ? 4 : 0);
		new age = gettime() - posted;
		if(age < 0) age = 0;

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xFeedItem",
			PHONE_ARG_INT(scope), PHONE_ARG_INT(pid), PHONE_ARG_INT(uid), PHONE_ARG_INT(textMid),
			PHONE_ARG_INT(imgMid), PHONE_ARG_INT(age), PHONE_ARG_INT(likes), PHONE_ARG_INT(comments),
			PHONE_ARG_INT(flags), PHONE_EMIT_TEXT(cells), PHONE_ARG_INT(avatar), PHONE_ARG_INT(bg), PHONE_ARG_INT(views));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xFeedCommit", PHONE_ARG_INT(scope));
	return 1;
}

public OnPhoneXPost(playerid, browserid, textMid, imgMid, bg)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(textMid < 0 || imgMid < 0 || (textMid == 0 && imgMid == 0)) return 1;

	if(bg < 0 || bg > 7) bg = 0;
	if(imgMid > 0) bg = 0;

	if(PX_LastPost[playerid] && GetTickCount() - PX_LastPost[playerid] < PX_POST_COOLDOWN)
	{
		PhoneNotify(playerid, "Tunggu sebentar sebelum posting lagi");
		return 1;
	}
	PX_LastPost[playerid] = GetTickCount();

	if(!PhoneXTouch(playerid)) return 1;

	new me[32], query[900];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `x_posts` (`uid`, `text_mid`, `img_mid`, `posted`, `bg`) SELECT u.uid, %d, %d, %d, %d FROM `x_users` u WHERE u.num = '%e' AND (%d = 0 OR EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e')) AND (%d = 0 OR EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e'))",
		textMid, imgMid, gettime(), bg, me,
		textMid, textMid, PX_MEDIA_KIND, me,
		imgMid, imgMid, PX_MEDIA_KIND, me);
	mysql_tquery(g_SQL, query, "OnPhoneXChanged", "i", playerid);
	return 1;
}

public OnPhoneXChanged(playerid)
{
	PhoneXBroadcast();
	return 1;
}

public OnPhoneXLike(playerid, browserid, pid, isOn)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	if(isOn)
	{
		mysql_format(g_SQL, query, sizeof(query),
			"INSERT IGNORE INTO `x_likes` (`pid`, `uid`) SELECT p.id, u.uid FROM `x_posts` p, `x_users` u WHERE p.id = %d AND u.num = '%e'",
			pid, me);
		mysql_tquery(g_SQL, query, "", "");

		mysql_format(g_SQL, query, sizeof(query),
			"INSERT INTO `x_activity` (`target`, `actor`, `kind`, `pid`, `posted`) SELECT p.uid, u.uid, %d, p.id, %d FROM `x_posts` p, `x_users` u WHERE p.id = %d AND u.num = '%e' AND p.uid <> u.uid",
			PX_ACT_LIKE, gettime(), pid, me);
		mysql_tquery(g_SQL, query, "", "");

		PhoneXNotifyPost(playerid, pid, PX_ACT_LIKE);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query),
			"DELETE l FROM `x_likes` l JOIN `x_users` u ON u.uid = l.uid WHERE l.pid = %d AND u.num = '%e'",
			pid, me);
		mysql_tquery(g_SQL, query, "", "");

		mysql_format(g_SQL, query, sizeof(query),
			"DELETE a FROM `x_activity` a JOIN `x_users` u ON u.uid = a.actor WHERE a.pid = %d AND a.kind = %d AND u.num = '%e'",
			pid, PX_ACT_LIKE, me);
		mysql_tquery(g_SQL, query, "", "");
	}
	return 1;
}

public OnPhoneXComment(playerid, browserid, pid, textMid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0 || textMid <= 0) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `x_comments` (`pid`, `uid`, `text_mid`, `posted`) SELECT p.id, u.uid, %d, %d FROM `x_posts` p, `x_users` u WHERE p.id = %d AND u.num = '%e' AND EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e')",
		textMid, gettime(), pid, me, textMid, PX_MEDIA_KIND, me);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `x_activity` (`target`, `actor`, `kind`, `pid`, `posted`) SELECT p.uid, u.uid, %d, p.id, %d FROM `x_posts` p, `x_users` u WHERE p.id = %d AND u.num = '%e' AND p.uid <> u.uid AND EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e')",
		PX_ACT_COMMENT, gettime(), pid, me, textMid, PX_MEDIA_KIND, me);
	mysql_tquery(g_SQL, query, "", "");

	PhoneXNotifyPost(playerid, pid, PX_ACT_COMMENT);
	return 1;
}

public OnPhoneXComments(playerid, browserid, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xCmtClear", PHONE_ARG_INT(pid));

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT c.id, c.uid, c.text_mid, c.posted, u.uname, (u.num = '%e') AS mine FROM `x_comments` c JOIN `x_users` u ON u.uid = c.uid WHERE c.pid = %d ORDER BY c.posted ASC, c.id ASC LIMIT %d",
		me, pid, PX_COMMENT_LIMIT);
	mysql_tquery(g_SQL, query, "OnPhoneXCommentRows", "ii", playerid, pid);
	return 1;
}

public OnPhoneXCommentRows(playerid, pid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();

	for(new i = 0; i < rows; i++)
	{
		new cid, uid, textMid, posted, mine, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];

		cache_get_value_name_int(i, "id", cid);
		cache_get_value_name_int(i, "uid", uid);
		cache_get_value_name_int(i, "text_mid", textMid);
		cache_get_value_name_int(i, "posted", posted);
		cache_get_value_name_int(i, "mine", mine);
		cache_get_value_name(i, "uname", name);

		PhonePackText(name, cells);

		new age = gettime() - posted;
		if(age < 0) age = 0;

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xCmtItem",
			PHONE_ARG_INT(pid), PHONE_ARG_INT(cid), PHONE_ARG_INT(uid), PHONE_ARG_INT(textMid),
			PHONE_ARG_INT(age), PHONE_ARG_INT(mine), PHONE_EMIT_TEXT(cells));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xCmtCommit", PHONE_ARG_INT(pid));
	return 1;
}

public OnPhoneXDelete(playerid, browserid, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"DELETE l FROM `x_likes` l JOIN `x_posts` p ON p.id = l.pid JOIN `x_users` u ON u.uid = p.uid WHERE p.id = %d AND u.num = '%e'",
		pid, me);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query),
		"DELETE c FROM `x_comments` c JOIN `x_posts` p ON p.id = c.pid JOIN `x_users` u ON u.uid = p.uid WHERE p.id = %d AND u.num = '%e'",
		pid, me);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query),
		"DELETE a FROM `x_activity` a JOIN `x_posts` p ON p.id = a.pid JOIN `x_users` u ON u.uid = p.uid WHERE a.pid = %d AND a.kind <> %d AND u.num = '%e'",
		pid, PX_ACT_FOLLOW, me);
	mysql_tquery(g_SQL, query, "", "");

	mysql_format(g_SQL, query, sizeof(query),
		"DELETE p FROM `x_posts` p JOIN `x_users` u ON u.uid = p.uid WHERE p.id = %d AND u.num = '%e'",
		pid, me);
	mysql_tquery(g_SQL, query, "OnPhoneXChanged", "i", playerid);
	return 1;
}

public OnPhoneXPostOne(playerid, browserid, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xFeedClear", PHONE_ARG_INT(PX_SCOPE_ONE));
	PhoneXQueryFeed(playerid, PX_SCOPE_ONE, 0, pid);
	return 1;
}


public OnPhoneXFollow(playerid, browserid, uid, isOn)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(uid <= 0) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	if(isOn)
	{
		mysql_format(g_SQL, query, sizeof(query),
			"INSERT IGNORE INTO `x_follows` (`follower`, `followee`, `posted`) SELECT u.uid, t.uid, %d FROM `x_users` u, `x_users` t WHERE u.num = '%e' AND t.uid = %d AND u.uid <> t.uid",
			gettime(), me, uid);
		mysql_tquery(g_SQL, query, "", "");

		mysql_format(g_SQL, query, sizeof(query),
			"INSERT INTO `x_activity` (`target`, `actor`, `kind`, `pid`, `posted`) SELECT t.uid, u.uid, %d, 0, %d FROM `x_users` u, `x_users` t WHERE u.num = '%e' AND t.uid = %d AND u.uid <> t.uid",
			PX_ACT_FOLLOW, gettime(), me, uid);
		mysql_tquery(g_SQL, query, "", "");

		PhoneXNotifyUser(playerid, uid, PX_ACT_FOLLOW);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query),
			"DELETE f FROM `x_follows` f JOIN `x_users` u ON u.uid = f.follower WHERE u.num = '%e' AND f.followee = %d",
			me, uid);
		mysql_tquery(g_SQL, query, "", "");
	}
	return 1;
}

public OnPhoneXProfile(playerid, browserid, uid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(uid <= 0) return 1;

	new me[32], query[900];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT u.uid, u.uname, u.avatar_mid, (SELECT COUNT(*) FROM `x_follows` f WHERE f.followee = u.uid) AS followers, (SELECT COUNT(*) FROM `x_follows` f WHERE f.follower = u.uid) AS following, (SELECT COUNT(*) FROM `x_posts` p WHERE p.uid = u.uid) AS posts, (SELECT COUNT(*) FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid) AS isfollow, (u.num = '%e') AS isme, (SELECT COUNT(*) FROM `x_follows` f WHERE f.follower = u.uid AND f.followee = (SELECT x.uid FROM `x_users` x WHERE x.num = '%e')) AS theyfollow FROM `x_users` u WHERE u.uid = %d LIMIT 1",
		me, me, me, uid);
	mysql_tquery(g_SQL, query, "OnPhoneXProfileRows", "ii", playerid, uid);
	return 1;
}

public OnPhoneXProfileRows(playerid, uid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	if(cache_num_rows() <= 0)
	{
		PhoneNotify(playerid, "Profil tidak ditemukan");
		return 1;
	}

	new followers, following, posts, isfollow, isme, avatar, theyfollow, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];

	cache_get_value_name(0, "uname", name);
	cache_get_value_name_int(0, "followers", followers);
	cache_get_value_name_int(0, "following", following);
	cache_get_value_name_int(0, "posts", posts);
	cache_get_value_name_int(0, "isfollow", isfollow);
	cache_get_value_name_int(0, "isme", isme);
	cache_get_value_name_int(0, "avatar_mid", avatar);
	cache_get_value_name_int(0, "theyfollow", theyfollow);

	PhonePackText(name, cells);

	new flags = (isme ? 1 : 0) | (isfollow ? 2 : 0) | (theyfollow ? 4 : 0);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xProfile",
		PHONE_ARG_INT(uid), PHONE_ARG_INT(followers), PHONE_ARG_INT(following), PHONE_ARG_INT(posts),
		PHONE_ARG_INT(flags), PHONE_EMIT_TEXT(cells), PHONE_ARG_INT(avatar));

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xFeedClear", PHONE_ARG_INT(PX_SCOPE_PROFILE));
	PhoneXQueryFeed(playerid, PX_SCOPE_PROFILE, 0, uid);
	return 1;
}

public OnPhoneXUsers(playerid, browserid, uid, mode)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(uid <= 0) return 1;
	if(mode != PX_USERS_FOLLOWERS && mode != PX_USERS_FOLLOWING) return 1;

	PhoneXQueryUsers(playerid, mode, uid, "");
	return 1;
}

public OnPhoneXSearch(playerid, browserid, q0, q1, q2, q3, q4, q5, q6, q7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new raw[PHONE_TEXT_MAX], clean[PX_NAME_MAX + 1], pattern[PX_NAME_MAX + 4];
	new p = 0;

	PhoneTextFromCells(raw, sizeof(raw), q0, q1, q2, q3, q4, q5, q6, q7);

	for(new i = 0; raw[i] != EOS && p < sizeof(clean) - 1; i++)
	{
		if(raw[i] == 37 || raw[i] == 95 || raw[i] == 39 || raw[i] == 92 || raw[i] == 34) continue;
		clean[p++] = raw[i];
	}
	clean[p] = EOS;

	if(!strlen(clean))
	{
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserClear", PHONE_ARG_INT(PX_USERS_SEARCH));
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserCommit", PHONE_ARG_INT(PX_USERS_SEARCH));
		return 1;
	}

	format(pattern, sizeof(pattern), "%%%s%%", clean);
	PhoneXQueryUsers(playerid, PX_USERS_SEARCH, 0, pattern);
	return 1;
}

public OnPhoneXUserRows(playerid, mode)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();

	for(new i = 0; i < rows; i++)
	{
		new uid, isfollow, isme, avatar, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];

		cache_get_value_name_int(i, "uid", uid);
		cache_get_value_name_int(i, "isfollow", isfollow);
		cache_get_value_name_int(i, "isme", isme);
		cache_get_value_name_int(i, "avatar_mid", avatar);
		cache_get_value_name(i, "uname", name);

		PhonePackText(name, cells);

		new flags = (isfollow ? 1 : 0) | (isme ? 2 : 0);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserItem",
			PHONE_ARG_INT(mode), PHONE_ARG_INT(uid), PHONE_ARG_INT(flags), PHONE_EMIT_TEXT(cells), PHONE_ARG_INT(avatar));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserCommit", PHONE_ARG_INT(mode));
	return 1;
}

public OnPhoneXActivity(playerid, browserid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new me[32], query[640];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xActClear");

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT a.kind, a.actor, a.pid, a.posted, u.uname FROM `x_activity` a JOIN `x_users` u ON u.uid = a.actor JOIN `x_users` me ON me.uid = a.target WHERE me.num = '%e' ORDER BY a.posted DESC, a.id DESC LIMIT %d",
		me, PX_ACTIVITY_LIMIT);
	mysql_tquery(g_SQL, query, "OnPhoneXActivityRows", "i", playerid);
	return 1;
}

public OnPhoneXActivityRows(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();

	for(new i = 0; i < rows; i++)
	{
		new kind, actor, pid, posted, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];

		cache_get_value_name_int(i, "kind", kind);
		cache_get_value_name_int(i, "actor", actor);
		cache_get_value_name_int(i, "pid", pid);
		cache_get_value_name_int(i, "posted", posted);
		cache_get_value_name(i, "uname", name);

		PhonePackText(name, cells);

		new age = gettime() - posted;
		if(age < 0) age = 0;

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xActItem",
			PHONE_ARG_INT(kind), PHONE_ARG_INT(actor), PHONE_ARG_INT(pid), PHONE_ARG_INT(age), PHONE_EMIT_TEXT(cells));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xActCommit");
	return 1;
}


forward OnPhoneXRename(playerid, browserid, c0, c1, c2, c3, c4, c5, c6, c7);
public OnPhoneXRename(playerid, browserid, c0, c1, c2, c3, c4, c5, c6, c7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new raw[PHONE_TEXT_MAX], out[PX_NAME_MAX], me[32], query[320];
	PhoneTextFromCells(raw, sizeof(raw), c0, c1, c2, c3, c4, c5, c6, c7);

	new len = strlen(raw), s = 0, e = len, p = 0;
	while(s < len && raw[s] == ' ') s++;
	while(e > s && raw[e - 1] == ' ') e--;
	for(new i = s; i < e && p < PX_NAME_MAX - 1; i++) out[p++] = raw[i];
	out[p] = EOS;

	if(!strlen(out))
	{
		PhoneNotify(playerid, "Nama tidak boleh kosong");
		return 1;
	}

	PhoneWaMyNumber(playerid, me, sizeof(me));
	PhoneXTouch(playerid);

	mysql_format(g_SQL, query, sizeof(query), "UPDATE `x_users` SET `uname` = '%e' WHERE `num` = '%e'", out, me);
	mysql_tquery(g_SQL, query, "OnPhoneXChanged", "i", playerid);
	return 1;
}

forward OnPhoneXAvatar(playerid, browserid, mid);
public OnPhoneXAvatar(playerid, browserid, mid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0) return 1;

	new me[32], query[400];
	PhoneWaMyNumber(playerid, me, sizeof(me));
	PhoneXTouch(playerid);

	mysql_format(g_SQL, query, sizeof(query),
		"UPDATE `x_users` u JOIN `x_media` m ON m.id = %d AND m.kind = %d AND m.sender = '%e' SET u.avatar_mid = %d WHERE u.num = '%e'",
		mid, PX_MEDIA_KIND, me, mid, me);
	mysql_tquery(g_SQL, query, "OnPhoneXChanged", "i", playerid);
	return 1;
}


forward OnPhoneXDmListRows(playerid);
forward OnPhoneXDmHeadRows(playerid, partner);
forward OnPhoneXDmMsgRows(playerid, partner);
forward OnPhoneXDmSent(playerid, uid);

stock PhoneXQuerySuggest(playerid)
{
	new me[32], query[700];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xUserClear", PHONE_ARG_INT(PX_USERS_SUGGEST));
	mysql_format(g_SQL, query, sizeof(query),
		"SELECT u.uid, u.uname, u.avatar_mid, 0 AS isfollow, (u.num = '%e') AS isme FROM `x_users` u WHERE u.num <> '%e' AND NOT EXISTS (SELECT 1 FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid) ORDER BY RAND() LIMIT 10",
		me, me, me);
	mysql_tquery(g_SQL, query, "OnPhoneXUserRows", "ii", playerid, PX_USERS_SUGGEST);
	return 1;
}

forward OnPhoneXSuggest(playerid, browserid);
public OnPhoneXSuggest(playerid, browserid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	PhoneXQuerySuggest(playerid);
	return 1;
}

forward OnPhoneXDmList(playerid, browserid);
public OnPhoneXDmList(playerid, browserid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;

	new me[32], query[900];
	PhoneWaMyNumber(playerid, me, sizeof(me));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmClear");

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT p.partner, u.uname, u.avatar_mid, MAX(p.posted) AS lastp FROM (SELECT IF(m.from_uid = (SELECT a.uid FROM `x_users` a WHERE a.num = '%e'), m.to_uid, m.from_uid) AS partner, m.posted FROM `x_msgs` m WHERE m.from_uid = (SELECT b.uid FROM `x_users` b WHERE b.num = '%e') OR m.to_uid = (SELECT c.uid FROM `x_users` c WHERE c.num = '%e')) p JOIN `x_users` u ON u.uid = p.partner GROUP BY p.partner, u.uname, u.avatar_mid ORDER BY lastp DESC LIMIT 50",
		me, me, me);
	mysql_tquery(g_SQL, query, "OnPhoneXDmListRows", "i", playerid);
	return 1;
}

public OnPhoneXDmListRows(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new partner, avatar, lastp, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];
		cache_get_value_name_int(i, "partner", partner);
		cache_get_value_name_int(i, "avatar_mid", avatar);
		cache_get_value_name_int(i, "lastp", lastp);
		cache_get_value_name(i, "uname", name);
		PhonePackText(name, cells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmItem",
			PHONE_ARG_INT(partner), PHONE_ARG_INT(avatar), PHONE_ARG_INT(lastp), PHONE_EMIT_TEXT(cells));
	}
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmCommit");
	return 1;
}

forward OnPhoneXDmThread(playerid, browserid, partner);
public OnPhoneXDmThread(playerid, browserid, partner)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(partner <= 0) return 1;

	new me[32], query[900];
	PhoneWaMyNumber(playerid, me, sizeof(me));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmMsgClear", PHONE_ARG_INT(partner));

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT u.uid, u.uname, u.avatar_mid, (EXISTS (SELECT 1 FROM `x_follows` f JOIN `x_users` fu ON fu.uid = f.follower WHERE fu.num = '%e' AND f.followee = u.uid)) AS isfollow FROM `x_users` u WHERE u.uid = %d LIMIT 1",
		me, partner);
	mysql_tquery(g_SQL, query, "OnPhoneXDmHeadRows", "ii", playerid, partner);

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT m.text_mid, m.img_mid, m.posted, (m.from_uid = (SELECT x.uid FROM `x_users` x WHERE x.num = '%e')) AS mine FROM `x_msgs` m WHERE (m.from_uid = (SELECT y.uid FROM `x_users` y WHERE y.num = '%e') AND m.to_uid = %d) OR (m.to_uid = (SELECT z.uid FROM `x_users` z WHERE z.num = '%e') AND m.from_uid = %d) ORDER BY m.posted ASC, m.id ASC LIMIT 200",
		me, me, partner, me, partner);
	mysql_tquery(g_SQL, query, "OnPhoneXDmMsgRows", "ii", playerid, partner);
	return 1;
}

public OnPhoneXDmHeadRows(playerid, partner)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;
	if(cache_num_rows() <= 0) return 1;

	new avatar, isfollow, name[PX_NAME_MAX], cells[PHONE_TEXT_CELLS];
	cache_get_value_name_int(0, "avatar_mid", avatar);
	cache_get_value_name_int(0, "isfollow", isfollow);
	cache_get_value_name(0, "uname", name);
	PhonePackText(name, cells);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmHead",
		PHONE_ARG_INT(partner), PHONE_ARG_INT(avatar), PHONE_ARG_INT(isfollow), PHONE_EMIT_TEXT(cells));
	return 1;
}

public OnPhoneXDmMsgRows(playerid, partner)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new tm, im, posted, mine;
		cache_get_value_name_int(i, "text_mid", tm);
		cache_get_value_name_int(i, "img_mid", im);
		cache_get_value_name_int(i, "posted", posted);
		cache_get_value_name_int(i, "mine", mine);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmMsg",
			PHONE_ARG_INT(partner), PHONE_ARG_INT(mine), PHONE_ARG_INT(tm), PHONE_ARG_INT(im), PHONE_ARG_INT(posted));
	}
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:xDmMsgCommit", PHONE_ARG_INT(partner));
	return 1;
}

forward OnPhoneXDmSend(playerid, browserid, uid, tMid, iMid);
public OnPhoneXDmSend(playerid, browserid, uid, tMid, iMid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(uid <= 0 || tMid < 0 || iMid < 0 || (tMid == 0 && iMid == 0)) return 1;

	new me[32], query[900];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `x_msgs` (`from_uid`, `to_uid`, `text_mid`, `img_mid`, `posted`) SELECT a.uid, b.uid, %d, %d, %d FROM `x_users` a, `x_users` b WHERE a.num = '%e' AND b.uid = %d AND a.uid <> b.uid AND EXISTS (SELECT 1 FROM `x_follows` f WHERE f.follower = a.uid AND f.followee = b.uid) AND (%d = 0 OR EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e')) AND (%d = 0 OR EXISTS (SELECT 1 FROM `x_media` m WHERE m.id = %d AND m.kind = %d AND m.sender = '%e'))",
		tMid, iMid, gettime(), me, uid,
		tMid, tMid, PX_MEDIA_KIND, me,
		iMid, iMid, PX_MEDIA_KIND, me);
	mysql_tquery(g_SQL, query, "OnPhoneXDmSent", "ii", playerid, uid);
	return 1;
}

public OnPhoneXDmSent(playerid, uid)
{
	if(cache_affected_rows() <= 0)
	{
		PhoneNotify(playerid, "Ikuti akun ini dulu untuk bisa chat");
		return 1;
	}
	PhoneXNotifyUser(playerid, uid, PX_ACT_DM);
	PhoneXBroadcast();
	return 1;
}


forward OnPhoneXFetchMeta(playerid, mid);
forward PhoneXFetchBatch(playerid, mid, afterIdx);
forward OnPhoneXPartRows(playerid, mid, afterIdx);

forward OnPhoneXUp(playerid, browserid, mid, idx, c0, c1, c2, c3, c4, c5, c6, c7);
public OnPhoneXUp(playerid, browserid, mid, idx, c0, c1, c2, c3, c4, c5, c6, c7)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || idx < 0 || idx >= WA_MAX_PARTS) return 1;

	new part[PHONE_TEXT_MAX], query[256];
	PhoneTextFromCells(part, sizeof(part), c0, c1, c2, c3, c4, c5, c6, c7);
	if(!strlen(part)) return 1;

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `x_media_part` (`mid`, `idx`, `part`) VALUES (%d, %d, '%e')", mid, idx, part);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

forward OnPhoneXUpDone(playerid, browserid, mid, parts);
public OnPhoneXUpDone(playerid, browserid, mid, parts)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0 || parts <= 0 || parts > WA_MAX_PARTS) return 1;

	new me[32], query[320];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `x_media` (`id`, `sender`, `kind`, `parts`, `created`) VALUES (%d, '%e', %d, %d, %d)",
		mid, me, PX_MEDIA_KIND, parts, gettime());
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

forward OnPhoneXFetch(playerid, browserid, mid);
public OnPhoneXFetch(playerid, browserid, mid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(mid <= 0) return 1;

	new query[160];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `parts` FROM `x_media` WHERE `id` = %d LIMIT 1", mid);
	mysql_tquery(g_SQL, query, "OnPhoneXFetchMeta", "ii", playerid, mid);
	return 1;
}

public OnPhoneXFetchMeta(playerid, mid)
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

	PhoneXFetchBatch(playerid, mid, -1);
	return 1;
}

stock PhoneXFetchBatch(playerid, mid, afterIdx)
{
	new query[200];
	mysql_format(g_SQL, query, sizeof(query),
		"SELECT `idx`, `part` FROM `x_media_part` WHERE `mid` = %d AND `idx` > %d ORDER BY `idx` ASC LIMIT %d",
		mid, afterIdx, WA_FETCH_BATCH);
	mysql_tquery(g_SQL, query, "OnPhoneXPartRows", "iii", playerid, mid, afterIdx);
	return 1;
}

public OnPhoneXPartRows(playerid, mid, afterIdx)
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

	if(rows >= WA_FETCH_BATCH) PhoneXFetchBatch(playerid, mid, last);
	return 1;
}

forward OnPhoneXView(playerid, browserid, pid);
public OnPhoneXView(playerid, browserid, pid)
{
	if(!PhoneWaAllowed(playerid, browserid)) return 1;
	if(pid <= 0) return 1;

	new me[32], query[320];
	PhoneWaMyNumber(playerid, me, sizeof(me));

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT IGNORE INTO `x_views` (`pid`, `uid`) SELECT p.id, u.uid FROM `x_posts` p, `x_users` u WHERE p.id = %d AND u.num = '%e' AND p.uid <> u.uid",
		pid, me);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneXNotifyTarget(playerid, kind)
{
	if(cache_num_rows() <= 0) return 1;
	if(!IsPlayerConnected(playerid)) return 1;

	new target[32], me[32], actor[PX_NAME_MAX], body[PX_NAME_MAX];

	cache_get_value_name(0, "num", target);
	PhoneWaMyNumber(playerid, me, sizeof(me));
	if(!strcmp(target, me)) return 1;

	new who = GetNumberOwner(target);
	if(who == INVALID_PLAYER_ID || !IsPlayerConnected(who) || !PhoneCefReady[who]) return 1;

	format(actor, sizeof(actor), "%s", AccountData[playerid][pName]);

	switch(kind)
	{
		case PX_ACT_LIKE: format(body, sizeof(body), "menyukai postingan Anda");
		case PX_ACT_COMMENT: format(body, sizeof(body), "mengomentari postingan Anda");
		case PX_ACT_DM: format(body, sizeof(body), "mengirim pesan kepada Anda");
		default: format(body, sizeof(body), "mulai mengikuti Anda");
	}

	PhoneXEmitNotifyApp(who, actor, body);
	return 1;
}


public PhoneXCreateTables()
{
	static bool:created = false;
	if(created) return 1;
	created = true;

	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_users` (`uid` INT NOT NULL AUTO_INCREMENT, `num` VARCHAR(32) NOT NULL, `uname` VARCHAR(32) NOT NULL DEFAULT '', PRIMARY KEY (`uid`), UNIQUE KEY `uq_num` (`num`), KEY `idx_uname` (`uname`))");
	mysql_pquery(g_SQL, "ALTER TABLE `x_users` ADD COLUMN `avatar_mid` INT NOT NULL DEFAULT 0");
	mysql_pquery(g_SQL, "ALTER TABLE `x_posts` ADD COLUMN `bg` TINYINT NOT NULL DEFAULT 0");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_views` (`pid` INT NOT NULL, `uid` INT NOT NULL, PRIMARY KEY (`pid`, `uid`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_posts` (`id` INT NOT NULL AUTO_INCREMENT, `uid` INT NOT NULL, `text_mid` INT NOT NULL DEFAULT 0, `img_mid` INT NOT NULL DEFAULT 0, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_posted` (`posted`), KEY `idx_uid` (`uid`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_likes` (`pid` INT NOT NULL, `uid` INT NOT NULL, PRIMARY KEY (`pid`, `uid`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_comments` (`id` INT NOT NULL AUTO_INCREMENT, `pid` INT NOT NULL, `uid` INT NOT NULL, `text_mid` INT NOT NULL DEFAULT 0, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_pid` (`pid`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_follows` (`follower` INT NOT NULL, `followee` INT NOT NULL, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`follower`, `followee`), KEY `idx_followee` (`followee`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_activity` (`id` INT NOT NULL AUTO_INCREMENT, `target` INT NOT NULL, `actor` INT NOT NULL, `kind` TINYINT NOT NULL DEFAULT 0, `pid` INT NOT NULL DEFAULT 0, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_target` (`target`, `posted`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_msgs` (`id` INT NOT NULL AUTO_INCREMENT, `from_uid` INT NOT NULL, `to_uid` INT NOT NULL, `text_mid` INT NOT NULL DEFAULT 0, `img_mid` INT NOT NULL DEFAULT 0, `posted` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_from` (`from_uid`, `to_uid`), KEY `idx_to` (`to_uid`, `from_uid`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_media` (`id` INT NOT NULL, `sender` VARCHAR(32) NOT NULL DEFAULT '', `kind` TINYINT NOT NULL DEFAULT 2, `parts` INT NOT NULL DEFAULT 0, `created` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`))");
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `x_media_part` (`mid` INT NOT NULL, `idx` INT NOT NULL, `part` VARCHAR(40) NOT NULL DEFAULT '', PRIMARY KEY (`mid`, `idx`))");
	mysql_pquery(g_SQL, "INSERT IGNORE INTO `x_media` (`id`, `sender`, `kind`, `parts`, `created`) SELECT `id`, `sender`, `kind`, `parts`, `created` FROM `wa_media` WHERE `kind` = 2");
	mysql_pquery(g_SQL, "INSERT IGNORE INTO `x_media_part` (`mid`, `idx`, `part`) SELECT p.`mid`, p.`idx`, p.`part` FROM `wa_media_part` p JOIN `wa_media` m ON m.id = p.mid WHERE m.kind = 2");
	return 1;
}
