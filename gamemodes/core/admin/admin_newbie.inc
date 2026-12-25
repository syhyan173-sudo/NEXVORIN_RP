
YCMD:addnewbie(playerid, params[], help)
{
	if(AccountData[playerid][pAdmin] < 2) return PermissionError(playerid);

	new targetid;
	if(sscanf(params, "d", targetid)) return SUM(playerid, "/addnewbie [id]");

	if(!IsPlayerConnected(targetid) || !AccountData[targetid][IsLoggedIn])
		return SendClientMessageEx(playerid, Y_SERVER, "(Server) "WHITE"Pemain tidak ditemukan atau belum login.");

	NewbieSetLeft(targetid, NEWBIE_START_SEC);
	if(AccountData[targetid][pSpawned]) ShowNewbieUI(targetid);

	SendClientMessageEx(targetid, Y_SERVER, "(Server) "WHITE"Kamu sekarang warga baru. Timer 24 jam dimulai.");
	SendClientMessageEx(playerid, Y_SERVER, "(Server) "WHITE"Status warga baru ditambahkan untuk "YELLOW"%d", targetid);
	return 1;
}

YCMD:removenewbie(playerid, params[], help)
{
	if(AccountData[playerid][pAdmin] < 2) return PermissionError(playerid);

	new targetid;
	if(sscanf(params, "d", targetid)) return SUM(playerid, "/removenewbie [id]");

	if(!IsPlayerConnected(targetid) || !AccountData[targetid][IsLoggedIn])
		return SendClientMessageEx(playerid, Y_SERVER, "(Server) "WHITE"Pemain tidak ditemukan atau belum login.");

	NewbieSetLeft(targetid, 0);
	HideNewbieUI(targetid);

	SendClientMessageEx(targetid, Y_SERVER, "(Server) "WHITE"Status warga baru kamu dihapus oleh admin.");
	SendClientMessageEx(playerid, Y_SERVER, "(Server) "WHITE"Status warga baru dihapus untuk "YELLOW"%d", targetid);
	return 1;
}
