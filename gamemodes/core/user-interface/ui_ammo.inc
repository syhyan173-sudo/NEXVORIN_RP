
CreateAmmoTD(playerid)
{
	#pragma unused playerid
	return 1;
}

ShowAmmoTD(playerid)
{
	return FxFlush(playerid, FX_AMMO);
}

SetAmmoHud(playerid, ammo)
{
	return FxSet(playerid, FX_AMMO, ammo);
}
