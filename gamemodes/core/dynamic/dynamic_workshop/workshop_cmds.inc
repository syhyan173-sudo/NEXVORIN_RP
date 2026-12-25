#include <YSI_Coding/y_hooks>

YCMD:wsmenu(playerid, params[], help)
{
	if(!AccountData[playerid][IsLoggedIn]) return 0;
	
	new id = IsPlayerNearWorkshop(playerid);
	if(id > -1)
	{
		if(!IsWorkshopOwner(playerid, id) && !IsWorkshopEmploye(playerid, id))
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik atau pekerja di Workshop ini!");
		
		ShowWorkshopMenu(playerid, id);
	}
	else ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di dekat Workshop manapun!");
	return 1;
}


YCMD:addworkshop(playerid, params[], help)
{
    if(!AccountData[playerid][IsLoggedIn]) return 0;
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);

    new id = Iter_Free(Workshop);
    if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat menambah workshop lagi!");

    GetPlayerPos(playerid, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]);
    format(WorkshopData[id][wsOwner], MAX_PLAYER_NAME, "-");
    format(WorkshopData[id][wsName], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][0], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][1], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][2], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][3], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][4], MAX_PLAYER_NAME, "-");
    WorkshopData[id][wsOwnerID] = 0;
    WorkshopData[id][wsMoney] = 0;
    WorkshopData[id][wsStatus] = 0;

    Workshop_Refresh(id);
    Iter_Add(Workshop, id);
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s telah membuat Workshop ID: [%d]", AccountData[playerid][pAdminname], id);

    new query[525];
    mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `workshop` SET `ID`=%d, `Owner`='%e', `OwnerID`=%d, `Money`=%d, `Status`=%d, `posX`='%f', `posY`='%f', `posZ`='%f'", id, WorkshopData[id][wsOwner], WorkshopData[id][wsOwnerID], WorkshopData[id][wsMoney], WorkshopData[id][wsStatus], WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]);
    mysql_tquery(g_SQL, query, "OnWorkshopCreated", "d", id);
    return 1;
}

YCMD:gotoworkshop(playerid, params[], help)
{
    if(!AccountData[playerid][IsLoggedIn]) return 0;
    if(AccountData[playerid][pAdmin] < 1) return PermissionError(playerid);

    new id;
    if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gotows [id]");
    if(!Iter_Contains(Workshop, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Workshop tidak ada!");
    
    SetPlayerPos(playerid, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]);
    SetPlayerInteriorEx(playerid, 0);
    SetPlayerVirtualWorldEx(playerid, 0);
    AccountData[playerid][pInDoor] = -1;
    AccountData[playerid][pInHouse] = -1;
    AccountData[playerid][pInBiz] = -1;
    AccountData[playerid][pInRusun] = -1;
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s teleportasi ke Workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
	return 1;
}

YCMD:editworkshop(playerid, params[], help)
{
    static id, type[24], string[128];

    if(!AccountData[playerid][IsLoggedIn]) return 0;
    if(AccountData[playerid][pAdmin] < 5) return PermissionError(playerid);
    if(sscanf(params, "ds[24]S()[128]", id, type, string))
    {
        ShowTDN(playerid, NOTIFICATION_SYNTAX, "/editworkshop [id] [entinity] (pos, status, owner, money, vault)");
        return 1;
    }
    if(!Iter_Contains(Workshop, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Workshop tidak ada!");
    if((id < 0 || id > MAX_WORKSHOP)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Workshop tidak ada!");
    if(!strcmp(type, "pos", true))
    {
        GetPlayerPos(playerid, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]);
        Workshop_Refresh(id);
        Streamer_Update(playerid);
        Workshop_Save(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s memindahkan lokasi Workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
    }
    else if(!strcmp(type, "status", true))
    {
        new status;
        if(sscanf(string, "d", status)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/editworkshop [id] [status 0 - 1]");
        if(status < 0 || status > 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Status tidak valid!");

        WorkshopData[id][wsStatus] = status;
        Workshop_Refresh(id);
        Streamer_Update(playerid);
        Workshop_Save(id);
        if(status) SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s telah membuka workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
        else SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s telah mengunci workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
    }
    else if(!strcmp(type, "owner", true))
    {
        new otherid;
        if(sscanf(string, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/editworkshop [id] [name/playerid]");
        if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");

        format(WorkshopData[id][wsOwner], MAX_PLAYER_NAME, AccountData[otherid][pName]);
        WorkshopData[id][wsOwnerID] = AccountData[otherid][pID];

        Workshop_Refresh(id);
        Streamer_Update(playerid);
        Workshop_Save(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menetapkan %s sebagai Owner Workshop ID: [%d]",  AccountData[playerid][pAdminname],  AccountData[otherid][pName], id);
    }
    else if(!strcmp(type, "money", true))
    {
        new ammount;
        if(sscanf(string, "d", ammount)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/editworkshop [id] [ammount]");
        if(ammount < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid ammount");

        WorkshopData[id][wsMoney] = ammount;
        Workshop_Refresh(id);
        Workshop_Save(id);
        Streamer_Update(playerid);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menetapkan uang %s untuk Workshop ID: [%d]",  AccountData[playerid][pAdminname], FormatMoney(ammount), id); 
    }
    else if(!strcmp(type, "vault", true))
    {
        GetPlayerPos(playerid, WorkshopData[id][wsVaultPos][0], WorkshopData[id][wsVaultPos][1], WorkshopData[id][wsVaultPos][2]);
        Workshop_Refresh(id);
        Streamer_Update(playerid);
        Workshop_Save(id);
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s memindahkan lokasi Vault Workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
    }
    else if(!strcmp(type, "reset", true))
    {
        Workshop_Reset(id);
        Workshop_Refresh(id);
        Workshop_Save(id);
        Streamer_Update(playerid);  
        SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s mereset Workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
    }
    return 1;
}

YCMD:removeworkshop(playerid, params[], help)
{
    if(!AccountData[playerid][IsLoggedIn]) return 0;
    if(AccountData[playerid][pAdmin] < 1) return PermissionError(playerid);

    new id;
    if(sscanf(params, "d", id)) return ShowTDN(playerid, NOTIFICATION_SYNTAX, "/gotows [id]");
    if(!Iter_Contains(Workshop, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID Workshop tidak ada!");
    
    Workshop_Reset(id);
    DestroyDynamic3DTextLabel(WorkshopData[id][wsLabel]), WorkshopData[id][wsLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
    DestroyDynamicPickup(WorkshopData[id][wsPickup]), WorkshopData[id][wsPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;

    DestroyDynamic3DTextLabel(WorkshopData[id][wsVaultLabel]), WorkshopData[id][wsVaultLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
    DestroyDynamicPickup(WorkshopData[id][wsVaultPickup]), WorkshopData[id][wsVaultPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;

    WorkshopData[id][wsPos][0] = 0;
    WorkshopData[id][wsPos][1] = 0;
    WorkshopData[id][wsPos][2] = 0;

    // Logs Clear
    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s menghapus Workshop ID: [%d]",  AccountData[playerid][pAdminname], id);
    
    Iter_Remove(Workshop, id);
    mysql_tquery(g_SQL, sprintf("DELETE FROM `workshop` WHERE `ID`=%d", id));
    mysql_tquery(g_SQL, sprintf("DELETE FROM `workshoplogs` WHERE `WorkshopID`=%d", id));

    return 1;
}
