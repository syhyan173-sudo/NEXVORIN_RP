
#define FX_BLINDFOLD		1
#define FX_KILL				2
#define FX_GARBAGE			3
#define FX_EVENT			4
#define FX_AMMO				5

#define FX_EVENT_HIDE		0
#define FX_EVENT_GREEN		1
#define FX_EVENT_RED		2

#define FX_KIND_MAX			5

#define FX_UNKNOWN			-99

new FxWant[MAX_PLAYERS][FX_KIND_MAX + 1];
new FxSent[MAX_PLAYERS][FX_KIND_MAX + 1];

stock FxFlush(playerid, kind)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;
	if(FxSent[playerid][kind] == FxWant[playerid][kind]) return 0;

	FxSent[playerid][kind] = FxWant[playerid][kind];
	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:fx",
		HUD_ARG_INT(kind),
		HUD_ARG_INT(FxWant[playerid][kind]));
	return 1;
}

FxSet(playerid, kind, value)
{
	if(kind < 1 || kind > FX_KIND_MAX) return 0;
	if(!IsPlayerConnected(playerid)) return 0;

	FxWant[playerid][kind] = value;
	return FxFlush(playerid, kind);
}

FxSetAll(kind, value)
{
	foreach(new i : Player)
	{
		FxSet(i, kind, value);
	}
	return 1;
}

FxResetPlayer(playerid)
{
	for(new k = 1; k <= FX_KIND_MAX; k++)
	{
		FxWant[playerid][k] = (k == FX_AMMO) ? -1 : 0;
		FxSent[playerid][k] = FX_UNKNOWN;
	}
	return 1;
}

FxResend(playerid)
{
	for(new k = 1; k <= FX_KIND_MAX; k++)
	{
		FxSent[playerid][k] = FX_UNKNOWN;
		FxFlush(playerid, k);
	}
	return 1;
}
