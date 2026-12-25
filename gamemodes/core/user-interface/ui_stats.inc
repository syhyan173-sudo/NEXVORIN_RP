
ShowStatsTD(playerid)
{
	HudWantStats[playerid] = true;
	TDHidden[playerid] = false;
	HudEmitVis(playerid);
	return 1;
}

HideStatsTD(playerid)
{
	HudWantStats[playerid] = false;
	TDHidden[playerid] = true;
	HudEmitVis(playerid);
	return 1;
}
