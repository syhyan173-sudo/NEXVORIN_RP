
#include "core/cef/cef_api"

#define CEF_RESOURCE_HUD		"ui_hud"
#define CEF_URL_HUD				"http://cef/ui_hud/index.html"

#define HUD_PACK_CELLS			8
#define HUD_OFFSET_LIMIT		600

#define HUD_TEXT_NAME			0
#define HUD_TEXT_JOB			1
#define HUD_TEXT_FACTION		2

#define HUD_ARG_INT(%0)			1, %0
#define HUD_ARG_PACK(%0)		1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]

new Text:StressTD;

new HudOnlineCount, HudOnlineTick;

new Float:HudManageValue[MAX_PLAYERS];

#define HUD_MODE_DEFAULT	1
#define HUD_MODE_MAX		6

new HudMode[MAX_PLAYERS], HudModeLast[MAX_PLAYERS];
new HudStatsMode[MAX_PLAYERS];

#define HUD_MAPMODE_DEFAULT	1
#define HUD_MAPMODE_MAX		3
new HudMapMode[MAX_PLAYERS], HudMapModeLast[MAX_PLAYERS];

new HudEnvLast[MAX_PLAYERS][6];
new HudWindDeg = 0, HudWindKmh = 0;
new bool:HudReady[MAX_PLAYERS],
	bool:HudWantHBE[MAX_PLAYERS],
	bool:HudWantStats[MAX_PLAYERS],
	HudOffX[MAX_PLAYERS],
	HudOffY[MAX_PLAYERS],
	HudVisLast[MAX_PLAYERS][2],
	HudVitalsLast[MAX_PLAYERS][6],
	HudMoneyLast[MAX_PLAYERS][2],
	HudIdLast[MAX_PLAYERS],
	HudPlayersLast[MAX_PLAYERS],
	HudPingLast[MAX_PLAYERS],
	HudTextLast[MAX_PLAYERS][3][HUD_PACK_CELLS];

forward OnHudReady(playerid, browserid);
forward FxResetPlayer(playerid);
forward FxResend(playerid);
forward FooterResend(playerid);
forward FooterResetPlayer(playerid);


stock HudResetCache(playerid)
{
	HudVisLast[playerid][0] = -1;
	HudVisLast[playerid][1] = -1;

	for(new i = 0; i < 6; i++)
	{
		HudVitalsLast[playerid][i] = -1;
	}

	HudMoneyLast[playerid][0] = cellmin;
	HudMoneyLast[playerid][1] = cellmin;

	HudIdLast[playerid] = -1;
	HudPlayersLast[playerid] = -1;
	HudPingLast[playerid] = -1;
	HudModeLast[playerid] = -1;
	HudMapModeLast[playerid] = -1;

	for(new i = 0; i < 6; i++) HudEnvLast[playerid][i] = -999;

	for(new k = 0; k < 3; k++)
	{
		for(new i = 0; i < HUD_PACK_CELLS; i++)
		{
			HudTextLast[playerid][k][i] = -1;
		}
	}
	return 1;
}

stock HudResetPlayer(playerid)
{
	FxResetPlayer(playerid);
	FooterResetPlayer(playerid);
	HudReady[playerid] = false;
	HudWantHBE[playerid] = false;
	HudWantStats[playerid] = false;
	HudMode[playerid] = HUD_MODE_DEFAULT;
	HudStatsMode[playerid] = 1;
	HudMapMode[playerid] = HUD_MAPMODE_DEFAULT;
	for(new i = 0; i < 6; i++) HudEnvLast[playerid][i] = -999;
	HudOffX[playerid] = 0;
	HudOffY[playerid] = 0;
	HudResetCache(playerid);
	return 1;
}


stock HudPack(const text[], out[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < HUD_PACK_CELLS; i++)
	{
		v = 0;

		for(new j = 0; j < 4; j++)
		{
			idx = (i * 4) + j;
			c = 0;

			if(idx < len)
			{
				c = text[idx];

				if(c < 32 || c > 126)
				{
					c = '?';
				}
			}

			v |= (c << (j * 8));
		}

		out[i] = v;
	}
	return 1;
}


stock HudEmitVis(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new hbe = 0, stats = 0;

	if(HudWantHBE[playerid]) hbe = 1;
	if(HudWantStats[playerid]) stats = 1;

	if(HudVisLast[playerid][0] == hbe && HudVisLast[playerid][1] == stats) return 1;

	HudVisLast[playerid][0] = hbe;
	HudVisLast[playerid][1] = stats;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:vis",
		HUD_ARG_INT(hbe),
		HUD_ARG_INT(stats));
	return 1;
}

stock HudMicLevel(playerid)
{
	if(pVoiceDistanceStatus[playerid] == 0) return 100;
	if(pVoiceDistanceStatus[playerid] == 2) return 0;
	return 50;
}

stock HudWeatherName(id, name[], size)
{
	switch(id)
	{
		case 0, 6, 11, 13, 17: format(name, size, "Extra Sunny");
		case 1, 5, 10, 14, 18: format(name, size, "Sunny");
		case 2, 3: format(name, size, "Smog");
		case 4, 7, 12, 15: format(name, size, "Cloudy");
		case 8, 16: format(name, size, "Rainy");
		case 9: format(name, size, "Foggy");
		case 19: format(name, size, "Sandstorm");
		default: format(name, size, "Clear");
	}
	return 1;
}

stock HudPackText(pk[8], const text[])
{
	for(new i = 0; i < 8; i++) pk[i] = 0;

	new len = strlen(text);
	if(len > 32) len = 32;

	for(new i = 0; i < len; i++)
	{
		pk[i / 4] |= (text[i] & 0xFF) << ((i % 4) * 8);
	}
	return 1;
}

stock HudEmitStatsMode(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:statsmode", HUD_ARG_INT(HudStatsMode[playerid]));
	return 1;
}

stock HudSetStatsMode(playerid, mode)
{
	if(mode < 1 || mode > 2) mode = 1;
	HudStatsMode[playerid] = mode;
	HudEmitStatsMode(playerid);
	return 1;
}

stock HudSetWind(deg, kmh)
{
	HudWindDeg = ((deg % 360) + 360) % 360;
	HudWindKmh = (kmh < 0) ? 0 : kmh;
	return 1;
}

stock HudEmitEnv(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new hour, minute, weather, Float:px, Float:py, Float:pz, alt, wname[32], pk[8];
	new cur[6];

	new secNow;
	gettime(hour, minute, secNow);
	weather = GetPlayerWeather(playerid);
	GetPlayerPos(playerid, px, py, pz);
	alt = floatround(pz);

	cur[0] = hour;
	cur[1] = minute;
	cur[2] = weather;
	cur[3] = HudWindDeg;
	cur[4] = HudWindKmh;
	cur[5] = alt;


	HudWeatherName(weather, wname, sizeof wname);
	HudPackText(pk, wname);

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:clock",
		HUD_ARG_INT(hour), HUD_ARG_INT(minute));

	new yy, mm, dd;
	getdate(yy, mm, dd);
	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:date",
		HUD_ARG_INT(yy), HUD_ARG_INT(mm), HUD_ARG_INT(dd));

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:wind",
		HUD_ARG_INT(HudWindDeg), HUD_ARG_INT(HudWindKmh), HUD_ARG_INT(alt));

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:weather",
		HUD_ARG_PACK(pk));
	return 1;
}

stock HudPushVitals(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;


	new Float:hp, Float:ar, vit[6], bool:same = true;

	GetPlayerHealth(playerid, hp);
	GetPlayerArmour(playerid, ar);

	vit[0] = floatround(hp, floatround_ceil);
	vit[1] = floatround(ar, floatround_ceil);
	vit[2] = AccountData[playerid][pHunger];
	vit[3] = AccountData[playerid][pThirst];
	vit[4] = AccountData[playerid][pStress];
	vit[5] = HudMicLevel(playerid);

	for(new i = 0; i < 6; i++)
	{
		if(vit[i] < 0) vit[i] = 0;
		if(vit[i] > 100) vit[i] = 100;

		if(HudVitalsLast[playerid][i] != vit[i]) same = false;
	}

	if(same) return 1;

	for(new i = 0; i < 6; i++)
	{
		HudVitalsLast[playerid][i] = vit[i];
	}

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:vitals",
		HUD_ARG_INT(vit[0]),
		HUD_ARG_INT(vit[1]),
		HUD_ARG_INT(vit[2]),
		HUD_ARG_INT(vit[3]),
		HUD_ARG_INT(vit[4]),
		HUD_ARG_INT(vit[5]));
	return 1;
}

stock HudPushMoney(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new cash = AccountData[playerid][pMoney],
		bank = AccountData[playerid][pBankMoney];

	if(HudMoneyLast[playerid][0] == cash && HudMoneyLast[playerid][1] == bank) return 1;

	HudMoneyLast[playerid][0] = cash;
	HudMoneyLast[playerid][1] = bank;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:money",
		HUD_ARG_INT(cash),
		HUD_ARG_INT(bank));
	return 1;
}

stock HudPushText(playerid, kind, const text[])
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;
	if(kind < 0 || kind > 2) return 0;

	new pk[HUD_PACK_CELLS], bool:same = true;

	HudPack(text, pk);

	for(new i = 0; i < HUD_PACK_CELLS; i++)
	{
		if(HudTextLast[playerid][kind][i] != pk[i]) same = false;
	}

	if(same) return 1;

	for(new i = 0; i < HUD_PACK_CELLS; i++)
	{
		HudTextLast[playerid][kind][i] = pk[i];
	}

	switch(kind)
	{
		case HUD_TEXT_NAME:
		{
			CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:name", HUD_ARG_PACK(pk));
		}
		case HUD_TEXT_JOB:
		{
			CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:job", HUD_ARG_PACK(pk));
		}
		default:
		{
			CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:faction", HUD_ARG_PACK(pk));
		}
	}
	return 1;
}

stock HudPushOffset(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new ox = HudOffX[playerid], oy = HudOffY[playerid];

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:offset",
		HUD_ARG_INT(ox),
		HUD_ARG_INT(oy));
	return 1;
}

stock HudCountOnline()
{
	new now = GetTickCount();

	if(now - HudOnlineTick < 1000) return HudOnlineCount;

	HudOnlineTick = now;
	HudOnlineCount = 0;

	for(new i = 0; i < MAX_PLAYERS; i++)
	{
		if(IsPlayerConnected(i)) HudOnlineCount++;
	}
	return HudOnlineCount;
}

stock HudPushPlayers(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new onlineCount = HudCountOnline();

	if(HudPlayersLast[playerid] == onlineCount) return 1;
	HudPlayersLast[playerid] = onlineCount;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:players",
		HUD_ARG_INT(onlineCount));
	return 1;
}

stock HudEmitMode(playerid)
{
    if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

    if(HudModeLast[playerid] == HudMode[playerid]) return 1;
    HudModeLast[playerid] = HudMode[playerid];

    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:mode",
        HUD_ARG_INT(HudMode[playerid]));
    return 1;
}

stock HudSetMode(playerid, mode)
{
    if(mode < 1 || mode > HUD_MODE_MAX) mode = HUD_MODE_DEFAULT;
    HudMode[playerid] = mode;
    return HudEmitMode(playerid);
}

stock HudEmitMapMode(playerid)
{
    if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

    if(HudMapModeLast[playerid] == HudMapMode[playerid]) return 1;
    HudMapModeLast[playerid] = HudMapMode[playerid];

    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:mapmode",
        HUD_ARG_INT(HudMapMode[playerid]));
    return 1;
}

stock HudSetMapMode(playerid, mode)
{
    if(mode < 1 || mode > HUD_MAPMODE_MAX) mode = HUD_MAPMODE_DEFAULT;
    HudMapMode[playerid] = mode;
    return HudEmitMapMode(playerid);
}

stock HudPushId(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	if(HudIdLast[playerid] == playerid) return 1;
	HudIdLast[playerid] = playerid;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:id",
		HUD_ARG_INT(playerid));
	return 1;
}

stock HudPushPing(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	new ping = GetPlayerPing(playerid);
	if(HudPingLast[playerid] == ping) return 1;
	HudPingLast[playerid] = ping;

	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:ping", HUD_ARG_INT(ping));
	return 1;
}

stock HudUpdate(playerid)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	HudPushVitals(playerid);
	HudPushMoney(playerid);
	HudPushId(playerid);
	HudPushPlayers(playerid);
	HudPushPing(playerid);
	HudEmitEnv(playerid);
	return 1;
}

stock HudSync(playerid)
{
	HudResetCache(playerid);

	HudEmitVis(playerid);
	HudPushOffset(playerid);
	HudUpdate(playerid);
	HudEmitMode(playerid);
	HudEmitStatsMode(playerid);
	HudEmitMapMode(playerid);
	HudPushText(playerid, HUD_TEXT_NAME, AccountData[playerid][pName]);
	return 1;
}

stock HudMove(playerid, dx, dy)
{
	HudOffX[playerid] += dx;
	HudOffY[playerid] += dy;

	if(HudOffX[playerid] > HUD_OFFSET_LIMIT) HudOffX[playerid] = HUD_OFFSET_LIMIT;
	if(HudOffX[playerid] < -HUD_OFFSET_LIMIT) HudOffX[playerid] = -HUD_OFFSET_LIMIT;
	if(HudOffY[playerid] > HUD_OFFSET_LIMIT) HudOffY[playerid] = HUD_OFFSET_LIMIT;
	if(HudOffY[playerid] < -HUD_OFFSET_LIMIT) HudOffY[playerid] = -HUD_OFFSET_LIMIT;

	HudPushOffset(playerid);
	return 1;
}

stock HudStep(playerid)
{
	new step = floatround(HudManageValue[playerid], floatround_round);

	if(step < 1) step = 1;
	return step;
}


CreateHudUI()
{
	CEF_AddResource(CEF_RESOURCE_HUD);

	CEF_RegisterEvent(
		"hud:ready",
		"OnHudReady"
	);
	return 1;
}

HudOnCefInitialize(playerid, success)
{
	HudReady[playerid] = false;
	HudResetCache(playerid);

	if(!success) return 1;

	CEF_CreateBrowser(playerid, HUD_CEF_BROWSER, CEF_URL_HUD, false, true);
	return 1;
}

HudOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(
		playerid,
		HUD_CEF_BROWSER,
		false
	);
	return 1;
}

public OnHudReady(playerid, browserid)
{
	#pragma unused browserid

	if(!IsPlayerConnected(playerid)) return 0;

	HudReady[playerid] = true;
	HudSync(playerid);
	FxResend(playerid);
	FooterResend(playerid);
	HudMapSync(playerid);
	SettingHudApplyOne(playerid, 0);
	SettingHudApplyOne(playerid, 1);
	SettingHudApplyOne(playerid, 2);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	HudResetPlayer(playerid);
	return 1;
}


CreateHBEProgressBarTD(playerid)
{
	HudUpdate(playerid);
	return 1;
}

ShowHBETD(playerid)
{
	HudWantHBE[playerid] = true;
	TDHidden[playerid] = false;
	HudEmitVis(playerid);
	return 1;
}

HideHBETD(playerid)
{
	HudWantHBE[playerid] = false;
	TDHidden[playerid] = true;
	HudEmitVis(playerid);
	return 1;
}


CreateStressTD()
{
    StressTD = TextDrawCreate(322.000000, -1.000000, "_");
    TextDrawFont(StressTD, TEXT_DRAW_FONT:true);
    TextDrawLetterSize(StressTD, 0.600000, 56.800003);
    TextDrawTextSize(StressTD, 298.500000, 675.000000);
    TextDrawSetOutline(StressTD, 1);
    TextDrawSetShadow(StressTD, 0);
    TextDrawAlignment(StressTD, TEXT_DRAW_ALIGN:2);
    TextDrawColour(StressTD, -1);
    TextDrawBackgroundColour(StressTD,  155);
    TextDrawBoxColour(StressTD, 35634);
    TextDrawUseBox(StressTD, true);
    TextDrawSetProportional(StressTD, true);
    TextDrawSetSelectable(StressTD, false);
}

ShowStressEffectTD(playerid)
{
    TextDrawShowForPlayer(playerid, StressTD);
}

HideStressEffectTD(playerid)
{
    TextDrawHideForPlayer(playerid, StressTD);
}
