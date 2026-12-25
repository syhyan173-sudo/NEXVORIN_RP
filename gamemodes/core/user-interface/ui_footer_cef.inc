
#define FT_FOOTER		0
#define FT_BOARD		1
#define FT_ZONE			2
#define FT_CHANNELS		3
#define FT_MAX_LEN		212
#define FT_PART_LEN		8

new bool:FtOn[MAX_PLAYERS][FT_CHANNELS];
new FtText[MAX_PLAYERS][FT_CHANNELS][FT_MAX_LEN + 1];
new bool:FtSentKnown[MAX_PLAYERS][FT_CHANNELS];
new bool:FtSentOn[MAX_PLAYERS][FT_CHANNELS];
new FtSentText[MAX_PLAYERS][FT_CHANNELS][FT_MAX_LEN + 1];

new FtBoardText[FT_MAX_LEN + 1];

stock FtSendParts(playerid, channel, const text[])
{
	new len = strlen(text);
	new parts = (len + FT_PART_LEN - 1) / FT_PART_LEN;

	for(new p = 0; p < parts; p++)
	{
		new chunk[FT_PART_LEN];
		for(new c = 0; c < FT_PART_LEN; c++)
		{
			new idx = p * FT_PART_LEN + c;
			chunk[c] = (idx < len) ? text[idx] : 0;
		}
		CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:ft_part",
			HUD_ARG_INT(channel),
			HUD_ARG_INT(p),
			HUD_ARG_PACK(chunk));
	}
	return parts;
}

stock FtFlush(playerid, channel)
{
	if(!IsPlayerConnected(playerid) || !HudReady[playerid]) return 0;

	if(FtSentKnown[playerid][channel] && FtSentOn[playerid][channel] == FtOn[playerid][channel]
		&& !strcmp(FtSentText[playerid][channel], FtText[playerid][channel])) return 0;

	FtSentKnown[playerid][channel] = true;
	FtSentOn[playerid][channel] = FtOn[playerid][channel];
	format(FtSentText[playerid][channel], FT_MAX_LEN + 1, "%s", FtText[playerid][channel]);

	if(!FtOn[playerid][channel])
	{
		CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:ft_show", HUD_ARG_INT(channel), HUD_ARG_INT(0), HUD_ARG_INT(0));
		return 1;
	}
	new parts = FtSendParts(playerid, channel, FtText[playerid][channel]);
	CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:ft_show", HUD_ARG_INT(channel), HUD_ARG_INT(1), HUD_ARG_INT(parts));
	return 1;
}

FtShow(playerid, channel, const text[])
{
	if(!IsPlayerConnected(playerid)) return 0;
	format(FtText[playerid][channel], FT_MAX_LEN + 1, "%s", text);
	FtOn[playerid][channel] = true;
	return FtFlush(playerid, channel);
}

FtHide(playerid, channel)
{
	if(!IsPlayerConnected(playerid)) return 0;
	FtOn[playerid][channel] = false;
	return FtFlush(playerid, channel);
}

FooterShow(playerid, const text[])
{
	return FtShow(playerid, FT_FOOTER, text);
}

FooterHide(playerid)
{
	return FtHide(playerid, FT_FOOTER);
}

EvBoardSet(const text[])
{
	format(FtBoardText, FT_MAX_LEN + 1, "%s", text);
	foreach(new i : Player)
	{
		if(!FtOn[i][FT_BOARD]) continue;
		format(FtText[i][FT_BOARD], FT_MAX_LEN + 1, "%s", FtBoardText);
		FtFlush(i, FT_BOARD);
	}
	return 1;
}

FooterResend(playerid)
{
	for(new ch = 0; ch < FT_CHANNELS; ch++) FtFlush(playerid, ch);
	return 1;
}

FooterResetPlayer(playerid)
{
	for(new ch = 0; ch < FT_CHANNELS; ch++)
	{
		FtOn[playerid][ch] = false;
		FtText[playerid][ch][0] = EOS;
		FtSentKnown[playerid][ch] = false;
	}
	return 1;
}
