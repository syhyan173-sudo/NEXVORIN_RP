#define MAX_WORKSHOP			100
#define MAX_WORKSHOP_EMPLOYE	5
#define MAX_WORKSHOP_ITEMS 500

#include <YSI_Coding/y_hooks>

enum e_workshop
{
	wsID,
	wsName[32],
	wsOwner[MAX_PLAYER_NAME + 1],
	wsOwnerID,
	wsMoney,
	STREAMER_TAG_3D_TEXT_LABEL: wsLabel,
	STREAMER_TAG_PICKUP: wsPickup,
    STREAMER_TAG_3D_TEXT_LABEL: wsVaultLabel,
	STREAMER_TAG_PICKUP: wsVaultPickup,
	Float:wsPos[3],
    Float:wsVaultPos[3],
	wsStatus
};
new WorkshopData[MAX_WORKSHOP][e_workshop],
	wsEmploy[MAX_WORKSHOP][5][MAX_PLAYER_NAME + 1],
	Iterator:Workshop<MAX_WORKSHOP>;

enum e_workshopbrankas
{
    workshopBrankasID,
    workshopBrankasWID,
    workshopBrankasTemp[32],
    workshopBrankasModel,
    workshopBrankasQuant,

    //not saved
    bool:workshopBrankasExists
};
new WorkshopBrankas[MAX_WORKSHOP_ITEMS][e_workshopbrankas];

forward Workshop_Load();
public Workshop_Load()
{
	new id, rowcount = cache_num_rows();
	if(rowcount)
	{
		for(new x; x < rowcount; x ++)
		{
			cache_get_value_name_int(x, "ID", id);
			
			cache_get_value_name(x, "Owner", WorkshopData[id][wsOwner]);
			cache_get_value_name(x, "Name", WorkshopData[id][wsName]);
			
			cache_get_value_name_int(x, "OwnerID", WorkshopData[id][wsOwnerID]);
			cache_get_value_name_int(x, "Status", WorkshopData[id][wsStatus]);
			cache_get_value_name_int(x, "Money", WorkshopData[id][wsMoney]);

			cache_get_value_name_float(x, "posX", WorkshopData[id][wsPos][0]);
			cache_get_value_name_float(x, "posY", WorkshopData[id][wsPos][1]);
			cache_get_value_name_float(x, "posZ", WorkshopData[id][wsPos][2]);

            cache_get_value_name_float(x, "vPosX", WorkshopData[id][wsVaultPos][0]);
			cache_get_value_name_float(x, "vPosY", WorkshopData[id][wsVaultPos][1]);
			cache_get_value_name_float(x, "vPosZ", WorkshopData[id][wsVaultPos][2]);

			for(new z = 0; z < MAX_WORKSHOP_EMPLOYE; z ++)
			{
				new string[64];
				format(string, sizeof(string), "employe%d", z);
				cache_get_value_name(x, string, wsEmploy[id][z]);
			}
            if(WorkshopData[id][wsStatus]) {
                WorkshopData[id][wsStatus] = false;
            }

			Workshop_Refresh(id);
			Iter_Add(Workshop, id);
		}
		printf("[Dynamic Workshop] Jumlah dynamic workshop yang dimuat %d", rowcount);
	}
	return 1;
}

static bool:IsWorkshopItemValid(slot)
{
    new bool:itemExists = false;
    for(new i = 0; i < sizeof(g_aInventoryItems); i++) 
    {
        if(!strcmp(WorkshopBrankas[slot][workshopBrankasTemp], g_aInventoryItems[i][e_InventoryItem], true)) {
            itemExists = true;
            break;
        }
 
    }
 
    if(!itemExists) 
    {
        WorkshopBrankas[slot][workshopBrankasExists] = false;
        WorkshopBrankas[slot][workshopBrankasModel] = 0;
        WorkshopBrankas[slot][workshopBrankasQuant] = 0;
        WorkshopBrankas[slot][workshopBrankasWID] = -1;
 
        WorkshopBrankas[slot][workshopBrankasTemp][0] = EOS;
 
        static invstr[555];
        mysql_format(g_SQL, invstr, sizeof(invstr), "DELETE FROM `workshop_brankas` WHERE `ID`=%d", WorkshopBrankas[slot][workshopBrankasID]);
        mysql_pquery(g_SQL, invstr);
    }
 
    return itemExists;
}

forward LoadWorkshopBrankas();
public LoadWorkshopBrankas()
{
    if(cache_num_rows() > 0)
    {
        new totalInvalidItems = 0;
        for(new x; x < cache_num_rows(); x++)
        {
            if(!WorkshopBrankas[x][workshopBrankasExists])
            {
                WorkshopBrankas[x][workshopBrankasExists] = true;
                cache_get_value_name_int(x, "ID", WorkshopBrankas[x][workshopBrankasID]);
                cache_get_value_name_int(x, "WID", WorkshopBrankas[x][workshopBrankasWID]);
                cache_get_value_name(x, "Item", WorkshopBrankas[x][workshopBrankasTemp]);
                cache_get_value_name_int(x, "Model", WorkshopBrankas[x][workshopBrankasModel]);
                cache_get_value_name_int(x, "Quantity", WorkshopBrankas[x][workshopBrankasQuant]);

                if(!IsWorkshopItemValid(x)) 
                {
                    totalInvalidItems++;
                }
            }
        }
    }
    return 1;
}

stock InsertWorkshopLogs(playerid, const activity[], workshopid_unused)
{
    #pragma unused workshopid_unused
    new workshopid = IsPlayerInRangeAreaWorkshop(playerid, 10.0);
    if(workshopid > -1)
    {
        if(IsWorkshopOwner(playerid, workshopid) || IsWorkshopEmploye(playerid, workshopid))
        {
            new query[1024];
            mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `workshoplogs` SET `WorkshopID`=%d, `Name`='%e', `Activity`='%e', `Date`=%d", workshopid, AccountData[playerid][pName], activity, gettime());
            mysql_tquery(g_SQL, query);
        }
    }
    return 1;
}


stock ShowWorkshopLogs(playerid, id)
{
    if (id > -1)
    {
        if (IsWorkshopOwner(playerid, id))
        {
            new page = WorkshopLogPage[playerid];
            new query[128], rowcount, Cache:execute;
            mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `workshoplogs` WHERE `WorkshopID`=%d ORDER BY `Date` ASC", id);
            execute = mysql_query(g_SQL, query, true);

            rowcount = cache_num_rows();
            if (rowcount)
            {
                new sha[2046], string[255], name[MAX_PLAYER_NAME], reason[128];
                new startIndex = page * 15, endIndex = startIndex + 15, count = 0;

                strcat(sha, "No\tName\tActivity\n");
                for (new i = startIndex; i < endIndex && i < rowcount; i++)
                {
                    cache_get_value_name(i, "Name", name);
                    cache_get_value_name(i, "Activity", reason);

                    format(string, sizeof(string), "%d\t%s\t%s\n", i + 1, name, reason);
                    strcat(sha, string);

                    if(count < (20)) WorkshopLogList[playerid][count++] = i;
                }

                if (count)
                {
                    format(string, sizeof(string), ""YELLOW">> Hapus Semua Logs\n");
                    strcat(sha, string);
                    
                    if (count == 15) strcat(sha, ""LIGHTGREEN">> Next Page\t\n");
                    if (page > 0) strcat(sha, ""LIGHTGOLDENROD"<< Previous Page\t\n");

                    Dialog_Show(playerid, "WorkshopLogs", DIALOG_STYLE_TABLIST_HEADERS, "Workshop Logs", sha, "Select", "Cancel");
                }
                else
                {
                    Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_MSGBOX, "Workshop Logs", "Tidak ada log ditemukan.", "Close", "");
                }
            }
            else
            {
                Dialog_Show(playerid, ShowOnly, DIALOG_STYLE_MSGBOX, "Workshop Logs", "Tidak ada log ditemukan.", "Close", "");
            }

            cache_delete(execute);
        }
        else
        {
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pekerja atau pemilik Workshop ini!");
        }
    }
    return 1;
}

stock ShowWorkshopLocation(playerid)
{
    new page = WorkshopPage[playerid],
        sha[1046],
        string[525],
        count = 0,
        startIndex = page * 15,
        endIndex = startIndex + 15
    ;

    strcat(sha, "No\tWorkshop Name(Status)\tJarak\n");
    for(new i = startIndex; i < endIndex && i < MAX_WORKSHOP; i ++) if(WorkshopData[i][wsPos][0] != 0.0)
    {
        format(string, sizeof(string), "%d\t%s (%s)\t"YELLOW"%.0f m\n", i, WorkshopData[i][wsName], (WorkshopData[i][wsStatus] == 1 ? ""GREEN"Open"WHITE"" : ""RED"Closed"WHITE""), GetPlayerDistanceFromPoint(playerid, WorkshopData[i][wsPos][0], WorkshopData[i][wsPos][1], WorkshopData[i][wsPos][2]));
        strcat(sha, string);
        if(count < (100)) WorkshopListPage[playerid][count ++] = i;
    }

    if(count)
    {
        if(count == 15) strcat(sha, ""LIGHTGREEN">> Next Page\t\n");
        if(page != 0) strcat(sha, ""LIGHTGOLDENROD"<< Previous Page\t\n");
        Dialog_Show(playerid, "WorkshopGps", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay"WHITE"- Workshop Location", sha, "Select", "Cancel");
        return 1;
    }
    else Dialog_Show(playerid, "ShowOnly", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay"WHITE"- Workshop Location", "Tidak ada data Workshop yang ditemukan...", "Close", "");
    return 1;
}

Dialog:WorkshopGps(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}
	new index = WorkshopListPage[playerid][listitem];
	if(strfind(inputtext, "<< Previous page") != -1)
	{
		WorkshopPage[playerid] --;
		ShowWorkshopLocation(playerid);
		return 1;
	}
	else if(strfind(inputtext, ">> Next page") != -1)
	{
		new nextPage = WorkshopPage[playerid] + 1;
		new startIndex = nextPage * 15;
		if(WorkshopData[startIndex][wsPos][0] != 0.0)
		{
			WorkshopPage[playerid] ++;
			ShowWorkshopLocation(playerid);
		}
		else
		{
			WorkshopPage[playerid] = WorkshopPage[playerid];
			ShowWorkshopLocation(playerid);
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada halaman lagi di berikutnya!");
		}
	}
	else
	{
		new Float: x = WorkshopData[index][wsPos][0],
			Float: y = WorkshopData[index][wsPos][1],
			Float: z = WorkshopData[index][wsPos][2];

        if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
		    AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;
		
        AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, x, y, z, x, y, z, 3.5, 0, 0, playerid, 10000.00, -1, 0);
		SEM(playerid, "Silahkan ikuti tanda blip yang sudah ditandai pada map anda");

		for(new i = 0; i < MAX_WORKSHOP; i ++) {
			WorkshopListPage[playerid][i] = -1;
			WorkshopPage[playerid] = 0;
		}
	}
	return 1;
}

Dialog:WorkshopLogs(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;
    if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda belum memilih listitem!");
    new id = AccountData[playerid][pInWs];
    if(id == -1) return 0;

    if(strfind(inputtext, "<< Previous Page") != -1)
    {
        WorkshopLogPage[playerid] --;
        ShowWorkshopLogs(playerid, id);
        return 1;
    }
    
    if(strfind(inputtext, ">> Next Page") != -1)
    {
        new nextPage = WorkshopLogPage[playerid] + 1;
        new startIndex = nextPage * 15;

        new query[128];
        mysql_format(g_SQL, query, sizeof(query), "SELECT 1 FROM `workshoplogs` WHERE `WorkshopID`=%d ORDER BY `Date` ASC LIMIT %d, 1", id, startIndex);
        new Cache:checkResult = mysql_query(g_SQL, query, true);

        if (cache_num_rows() > 0)
        {
            WorkshopLogPage[playerid]++;
            ShowWorkshopLogs(playerid, id);
        }
        else
        {
            ShowWorkshopLogs(playerid, id);
            ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada halaman berikutnya!");
        }
        
        cache_delete(checkResult);
        return 1;
    }

    if(strfind(inputtext, ">> Hapus Semua Logs") != -1)
    {
        SetPVarInt(playerid, "wsLogsID", id);
        Dialog_Show(playerid, WORKSHOP_DELETELOGS, DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Hapus All Logs",
        "Apakah anda yakin ingin menghapus semua logs workshop %s?", "Delete", "Cancel", WorkshopData[id][wsName]);
        return 1;
    }

    if (listitem == -1) 
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda belum memilih listitem!");

    new selectedIndex = WorkshopLogList[playerid][listitem];
    new query[100];
    mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `workshoplogs` WHERE `WorkshopID`=%d ORDER BY `Date` ASC", id);
    new Cache: result = mysql_query(g_SQL, query, true);

    if (cache_num_rows() > 0)
    {
        if (selectedIndex >= 0 && selectedIndex < cache_num_rows())
        {
            cache_get_value_name_int(selectedIndex, "ID", WorkshopLogs[playerid][workshoptempID]);
            cache_get_value_name_int(selectedIndex, "Date", WorkshopLogs[playerid][workshoptempDate]);
            cache_get_value_name(selectedIndex, "Name", WorkshopLogs[playerid][workshoptempName]);
            cache_get_value_name(selectedIndex, "Activity", WorkshopLogs[playerid][workshoptempReason]);

            new shstr[525];
            format(shstr, sizeof(shstr), ""WHITE"Workshop %s Logs:\
            \n"WHITE"Name Member Activity:"GRAY" %s\
            \n"WHITE"Activity: "GRAY"%s"WHITE" | Date: "GRAY"%s\
            \n\n"WHITE"Apakah anda yakin ingin menghapus logs tersebut?", WorkshopData[id][wsName], WorkshopLogs[playerid][workshoptempName], WorkshopLogs[playerid][workshoptempReason], ReturnDate(WorkshopLogs[playerid][workshoptempDate]));

            Dialog_Show(playerid, "WorkshopLogsDelete", DIALOG_STYLE_MSGBOX, "Workshop > Logs Info", shstr, "Delete", "Cancel");
        }
    }

    cache_delete(result);
    return 1;
}

Dialog:WORKSHOP_DELETELOGS(playerid, response, listitem, inputtext[])
{
    if(!response)
    {
        return 1;
    }

    new id = GetPVarInt(playerid, "wsLogsID");
    if(id == -1) return 0;

    mysql_tquery(g_SQL, sprintf("DELETE FROM `workshoplogs` WHERE `WorkshopID`=%d", id));
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Berhasil menghapus semua logs workshop!");
    DeletePVar(playerid, "wsLogsID");
    return 1;
}

Dialog:WorkshopLogsDelete(playerid, response, listitem, inputtext[])
{
    new id = AccountData[playerid][pInWs];
    if(id == -1) return 0;

    if(!response)
    {
        ShowWorkshopLogs(playerid, id);

        WorkshopLogs[playerid][workshoptempID] = 0;
        WorkshopLogs[playerid][workshoptempDate] = 0;
        WorkshopLogs[playerid][workshoptempName] = EOS;
        WorkshopLogs[playerid][workshoptempReason] = EOS;
        return 1;
    }

    new query[100];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `workshoplogs` WHERE `ID`=%d AND `WorkshopID`=%d", WorkshopLogs[playerid][workshoptempID], id);
    mysql_tquery(g_SQL, query, "OnWorkshopLogsDelete", "d", playerid);
    return 1;
}

forward OnWorkshopLogsDelete(playerid);
public OnWorkshopLogsDelete(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
    new msg[128];
    format(msg, sizeof(msg), "Anda berhasil menghapus logs id %d", WorkshopLogs[playerid][workshoptempID]);
    SendClientMessageEx(playerid, X11_GREY, "(Workshop) "WHITE"%s", msg);

    WorkshopLogs[playerid][workshoptempID] = 0;
    WorkshopLogs[playerid][workshoptempDate] = 0;
    WorkshopLogs[playerid][workshoptempName] = EOS;
    WorkshopLogs[playerid][workshoptempReason] = EOS;

    ShowWorkshopLogs(playerid, AccountData[playerid][pInWs]);
    return 1;
}

Workshop_Refresh(id)
{
	if(id != -1)
	{
		if(DestroyDynamic3DTextLabel(WorkshopData[id][wsLabel]))
			WorkshopData[id][wsLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

		if(DestroyDynamicPickup(WorkshopData[id][wsPickup]))
			WorkshopData[id][wsPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;

        if(DestroyDynamic3DTextLabel(WorkshopData[id][wsVaultLabel]))
			WorkshopData[id][wsVaultLabel] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

		if(DestroyDynamicPickup(WorkshopData[id][wsVaultPickup]))
			WorkshopData[id][wsVaultPickup] = STREAMER_TAG_PICKUP: INVALID_STREAMER_ID;

		if(WorkshopData[id][wsPos][0] != 0.0)
		{
            new string[500];
            format(string, sizeof(string), ""LIGHTGREY"[Workshop %d]\n"LIGHTGREEN"Workshop Name:"WHITE" %s\n"LIGHTGREEN"Workshop Owner:"WHITE" %s\n"GREEN"'/wsmenu' "WHITE"Untuk Membuka Menu WS\n"WHITE"Status: %s", id, WorkshopData[id][wsName], WorkshopData[id][wsOwner], WorkshopData[id][wsStatus] == 1 ? ""GREEN"Open" : ""RED"Closed");
			WorkshopData[id][wsLabel] = CreateDynamic3DTextLabel(string, Y_CYAN, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2] + 0.4, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1);
			WorkshopData[id][wsPickup] = CreateDynamicPickup(1239, 23, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2], 0, 0, -1, 15.0);
		}

        if(WorkshopData[id][wsVaultPos][0] != 0.0)
		{
            new str[500];
            format(str, sizeof(str), ""LIGHTGREY"[Workshop Vault %d]\n"GREEN"%s\n"WHITE"Gunakan "YELLOW"'/vault' "WHITE"untuk akses menu ini", id, WorkshopData[id][wsName]);
            WorkshopData[id][wsVaultLabel] = CreateDynamic3DTextLabel(str, 0x0096FFFF, WorkshopData[id][wsVaultPos][0], WorkshopData[id][wsVaultPos][1], WorkshopData[id][wsVaultPos][2]+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
            WorkshopData[id][wsVaultPickup] = CreateDynamicPickup(1210, 23, WorkshopData[id][wsVaultPos][0], WorkshopData[id][wsVaultPos][1], WorkshopData[id][wsVaultPos][2], 0, 0, -1, 30.0, -1, 0);

		}
	}
	return 1;
}

Workshop_Save(id)
{
	new query[2046];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `workshop` SET `Owner`='%e', `OwnerID`=%d, `Name`='%e', `Money`=%d, `Status`=%d, `posX`='%f', `posY`='%f', `posZ`='%f', `vPosX`='%f', `vPosY`='%f', `vPosZ`='%f'",
	WorkshopData[id][wsOwner],
	WorkshopData[id][wsOwnerID],
	WorkshopData[id][wsName],
	WorkshopData[id][wsMoney],
	WorkshopData[id][wsStatus],
	WorkshopData[id][wsPos][0],
	WorkshopData[id][wsPos][1],
	WorkshopData[id][wsPos][2],

    WorkshopData[id][wsVaultPos][0],
	WorkshopData[id][wsVaultPos][1],
	WorkshopData[id][wsVaultPos][2]
	);
	for(new index = 0; index < MAX_WORKSHOP_EMPLOYE; index ++)
	{
		format(query, sizeof(query), "%s, employe%d='%s'", query, index, wsEmploy[id][index]);
	}
	format(query, sizeof(query), "%s WHERE `ID`=%d", query, id);
	return mysql_tquery(g_SQL, query);
}

Workshop_Reset(id)
{
	format(WorkshopData[id][wsOwner], MAX_PLAYER_NAME, "-");
	format(wsEmploy[id][0], MAX_PLAYER_NAME, "-");
	format(wsEmploy[id][1], MAX_PLAYER_NAME, "-");
	format(wsEmploy[id][2], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][3], MAX_PLAYER_NAME, "-");
    format(wsEmploy[id][4], MAX_PLAYER_NAME, "-");
	WorkshopData[id][wsOwnerID] = 0;
	WorkshopData[id][wsMoney] = 0;
	Workshop_Refresh(id);
	return 1;
}


IsWorkshopEmploye(playerid, id)
{
	if(!strcmp(wsEmploy[id][0], AccountData[playerid][pName], true)) return 1;
	if(!strcmp(wsEmploy[id][1], AccountData[playerid][pName], true)) return 1;
	if(!strcmp(wsEmploy[id][2], AccountData[playerid][pName], true)) return 1;
	if(!strcmp(wsEmploy[id][3], AccountData[playerid][pName], true)) return 1;
	if(!strcmp(wsEmploy[id][4], AccountData[playerid][pName], true)) return 1;
	return 0;
}

IsWorkshopEmployeE(playerid)
{
    for(new i; i < MAX_WORKSHOP; i++)
    {
        if(!strcmp(wsEmploy[i][0], AccountData[playerid][pName], true)) return 1;
        if(!strcmp(wsEmploy[i][1], AccountData[playerid][pName], true)) return 1;
        if(!strcmp(wsEmploy[i][2], AccountData[playerid][pName], true)) return 1;
        if(!strcmp(wsEmploy[i][3], AccountData[playerid][pName], true)) return 1;
        if(!strcmp(wsEmploy[i][4], AccountData[playerid][pName], true)) return 1;
        if(WorkshopData[i][wsOwnerID] == AccountData[playerid][pID]) return 1;
    }
    return 0;
}

GetEmployeWorkshopID(playerid)
{
    for(new i; i < MAX_WORKSHOP; i++)
    {
        if(!strcmp(wsEmploy[i][0], AccountData[playerid][pName], true)) return i;
        if(!strcmp(wsEmploy[i][1], AccountData[playerid][pName], true)) return i;
        if(!strcmp(wsEmploy[i][2], AccountData[playerid][pName], true)) return i;
        if(!strcmp(wsEmploy[i][3], AccountData[playerid][pName], true)) return i;
        if(!strcmp(wsEmploy[i][4], AccountData[playerid][pName], true)) return i;
        if(WorkshopData[i][wsOwnerID] == AccountData[playerid][pID]) return i;
    }
    return -1;
}

IsWorkshopOwner(playerid, id)
{
	return (WorkshopData[id][wsOwnerID] == AccountData[playerid][pID] || (!strcmp(WorkshopData[id][wsOwner], AccountData[playerid][pName], true)));
}


IsPlayerNearWorkshop(playerid)
{
	foreach(new id : Workshop) 
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]))
		{
			return id;
		}
	}
	return -1;
}

IsPlayerInRangeAreaWorkshop(playerid, Float:range)
{
	foreach(new id : Workshop)
	{
		if(IsPlayerInRangeOfPoint(playerid, range, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]))
		{
			return id;
		}
	}
	return -1;
}

ShowWorkshopMenu(playerid, id)
{
	AccountData[playerid][pMenuType] = 0;
	AccountData[playerid][pInWs] = id;

    Dialog_Show(playerid, "WorkshopMenu", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Workshop Menu",
    "Action\tValue\
    \nAdjust Workshop Name\t"GRAY"%s\
    \nWorkshop Status\t"GRAY"%s\
    \nEmploye Menu\t"GRAY"(Manage your employees)\
    \nWorkshop Logs\t"GRAY"(See workshop logs)\
    \nMoney\t"LIMEGREEN"%s", "Select", "Cancel", WorkshopData[id][wsName], WorkshopData[id][wsStatus] == 1 ? "Open" : "Closed", FormatMoney(WorkshopData[id][wsMoney]));
	return 1;
}

Workshop_ShowBrankas(playerid, wsid)
{
    new 
        curr_page = index_pagination[playerid],
        count = 0,
        string[1012],
        real_i = 0,
        wbrankas_exists[MAX_PAGINATION_PAGES],
        wbrankas_temp[MAX_PAGINATION_PAGES][32],
        wbrankas_model[MAX_PAGINATION_PAGES],
        wbrankas_quant[MAX_PAGINATION_PAGES],
        wbrankas_id[MAX_PAGINATION_PAGES],
        wbrankas_wid[MAX_PAGINATION_PAGES],
        curr_idx;

    curr_idx = MAX_PAGINATION_PAGES * curr_page;

    for(new i = 0; i < MAX_PAGINATION_PAGES; i++) 
    {
        wbrankas_exists[i] = false;
    }

    strcat(string, "Nama Item\tJumlah\n");
    for(new i = 0; i < MAX_WORKSHOP_ITEMS; i++) 
    {
        if (WorkshopBrankas[i][workshopBrankasExists] && WorkshopBrankas[i][workshopBrankasWID] == wsid)
        {
            if (real_i >= curr_idx && real_i < curr_idx + MAX_PAGINATION_PAGES)
            {
                wbrankas_exists[real_i - curr_idx] = true;
                wbrankas_id[real_i - curr_idx] = i;
                wbrankas_wid[real_i - curr_idx] = WorkshopBrankas[i][workshopBrankasWID];
                wbrankas_model[real_i - curr_idx] = WorkshopBrankas[i][workshopBrankasModel];
                strcopy(wbrankas_temp[real_i - curr_idx], WorkshopBrankas[i][workshopBrankasTemp], 32);
                wbrankas_quant[real_i - curr_idx] = WorkshopBrankas[i][workshopBrankasQuant];
            }
            real_i++;
        }
    }

    for(new i = 0; i < MAX_PAGINATION_PAGES; i++) 
    {
        if(wbrankas_exists[i]) 
        {
            if (i % 2 == 0)
            {
                strcat(string, sprintf(""WHITE"%s\t"WHITE"%d\n", wbrankas_temp[i], wbrankas_quant[i]));
            }
            else
            {
                strcat(string, sprintf(""GRAY"%s\t"GRAY"%d\n", wbrankas_temp[i], wbrankas_quant[i]));
            }
            if(count < (200)) PlayerListitem[playerid][count++] = wbrankas_id[i];
        }
    }

    if(count == 0) 
	{
        Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, "Lemari Workshop", "Lemari penyimpanan ini kosong!", "Tutup", "");
    } 
	else 
	{
        new max_pages = (real_i + MAX_PAGINATION_PAGES - 1) / MAX_PAGINATION_PAGES;

        if (curr_page > 0) {
            strcat(string, ""RED"<< Sebelumnya\n");
        }
        if (curr_page < max_pages - 1) {
            strcat(string, ""GREEN">> Selanjutnya\n");
        }

        Dialog_Show(playerid, "WorkshopVaultWithdraw", DIALOG_STYLE_TABLIST_HEADERS, sprintf("Lemari Workshop: Page %d of %d", curr_page + 1, max_pages),
        string, "Pilih", "Batal");
    }
    return 1;
}

// dialogs
Dialog:WorkshopMenu(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs];
    switch(listitem)
    {
        case 0: //set nama
        {   
            if(!IsWorkshopOwner(playerid, id))
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik Workshop!");

            Dialog_Show(playerid, "WorkshopSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Set Name Workshop",
            ""WHITE"Current workshop name: %s\n\n"WHITE"Silahkan masukkan Nama Baru untuk Workshop:", "Set", "Cancel", WorkshopData[id][wsName]);
        }
        case 1: // Buka/Kunci
        {
            if(IsPlayerInRangeOfPoint(playerid, 3.0, WorkshopData[id][wsPos][0], WorkshopData[id][wsPos][1], WorkshopData[id][wsPos][2]))
            {
                if(!IsWorkshopOwner(playerid, id) && !IsWorkshopEmploye(playerid, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik atau pekerja Workshop ini!");
                
                new bool:workshopStatus = !WorkshopData[id][wsStatus];
                WorkshopData[id][wsStatus] = workshopStatus;

                Workshop_Refresh(id);
                Streamer_Update(playerid);
            }
        }
        case 2: // Pekerja
        {
            new string[522];
            format(string, sizeof(string), "Name\tRank\n");
            format(string, sizeof(string), "%s(%s)\t"GRAY"Owner\n", string, WorkshopData[id][wsOwner]);
            for(new z = 0; z < MAX_WORKSHOP_EMPLOYE; z ++)
            {
                format(string, sizeof(string), "%s(%s)\t"GRAY"Employe\n", string, wsEmploy[id][z]);
            }
            Dialog_Show(playerid, "WorkshopSetEmploye", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Employees",
            string, "Change", "Cancel");
        }
        case 3:
        {
            WorkshopLogPage[playerid] = 0;
            ShowWorkshopLogs(playerid, id);
        }
        case 4: 
        {
            Dialog_Show(playerid, "WorkshopMoney", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Money Vault",
            "Withdraw\nDeposit", "Select", "Cancel");
        }
    }
    return 1;
}

Dialog:WorkshopSetName(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs];
    
    if(!IsWorkshopOwner(playerid, id)) 
    {
        return Dialog_Show(playerid, "WorkshopSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Set Name Workshop",
        ""WHITE"Error: Anda bukan pemilik Workshop!\nCurrent workshop name: %s\n\n"WHITE"Silahkan masukkan Nama Baru untuk Workshop:", "Set", "Cancel", WorkshopData[id][wsName]);
    }


    if(strlen(inputtext) > 128)
    {
        return Dialog_Show(playerid, "WorkshopSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Set Name Workshop",
        ""WHITE"Error: Maksimal 128 characters!\nCurrent workshop name: %s\n\n"WHITE"Silahkan masukkan Nama Baru untuk Workshop:", "Set", "Cancel", WorkshopData[id][wsName]);
    }

    if(strfind(inputtext, "'", true) != -1)
    {
        return Dialog_Show(playerid, "WorkshopSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Set Name Workshop",
        ""WHITE"Error: Anda tidak dapat input tanda ' pada nama Workshop!\nCurrent workshop name: %s\n\n"WHITE"Silahkan masukkan Nama Baru untuk Workshop:", "Set", "Cancel", WorkshopData[id][wsName]);
    }

    SendClientMessageEx(playerid, -1, ""LIGHTGOLDENROD"[WORKSHOP]"WHITE" Anda berhasil mengubah nama Workshop anda menjadi "LIGHTGOLDENROD"%s.", inputtext);
    format(WorkshopData[id][wsName], 128, inputtext);
    Workshop_Save(id);
    Workshop_Refresh(id);
    Streamer_Update(playerid);
    return 1;
}

Dialog:WorkshopSetEmploye(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs], string[128];
    if(!IsWorkshopOwner(playerid, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik Workshop!");
    switch(listitem)
    {
        case 0: 
        {
            format(string, sizeof(string), ""WHITE"Current Owner: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pemilik Workshop:", WorkshopData[id][wsOwner]);
        }
        case 1:
        {
            format(string, sizeof(string), ""WHITE"Current Employe: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pekerja:", wsEmploy[id][0]);
        }
        case 2:
        {
            format(string, sizeof(string), ""WHITE"Current Employe: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pekerja:", wsEmploy[id][1]);
        }
        case 3:
        {
            format(string, sizeof(string), ""WHITE"Current Employe: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pekerja:", wsEmploy[id][2]);
        }
        case 4:
        {
            format(string, sizeof(string), ""WHITE"Current Employe: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pekerja:", wsEmploy[id][3]);
        }
        case 5:
        {
            format(string, sizeof(string), ""WHITE"Current Employe: %s\n\n"WHITE"Mohon masukkan Nama/Player ID untuk Mengubah Pekerja:", wsEmploy[id][4]);
        }
    }
    AccountData[playerid][pMenuType] = listitem;
    Dialog_Show(playerid, "WorkshopSetEmployeE", DIALOG_STYLE_INPUT, sprintf("(%s) Employe Menu", WorkshopData[id][wsName]), string, "Change", "Cancel");
    return 1;
}

Dialog:WorkshopSetEmployeE(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new otherid, id = AccountData[playerid][pInWs], type = AccountData[playerid][pMenuType];
    if(!strcmp(inputtext, "-", true))
    {
        SendClientMessageEx(playerid, -1, ""LIGHTGOLDENROD"[WORKSHOP]"WHITE" Anda berhasil mengeluarkan "LIGHTGOLDENROD"%s"WHITE" dari Workshop.", wsEmploy[id][(type -  1)]);
        InsertWorkshopLogs(playerid, sprintf("%s has kicked %s from the %s", AccountData[playerid][pName], wsEmploy[id][(type -  1)], WorkshopData[id][wsName]), id);
        format(wsEmploy[id][(type - 1)], MAX_PLAYER_NAME, "-");
        Workshop_Save(id);
        return 1;
    }

    if(sscanf(inputtext, "u", otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus memasukan Nama / Player ID!");
    if(!IsWorkshopOwner(playerid, id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik Workshop!");
    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    if(otherid == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda adalah Owner dari Workshop!");
    if(!type)
    {
        SetPVarInt(playerid, "TransferWorkshop", otherid);
        Dialog_Show(playerid, "WsSetOwnerConfirm", DIALOG_STYLE_MSGBOX, sprintf("(%s) Transfer Ownership", WorkshopData[id][wsName]), 
        "Apakah anda yakin ingin transfer Ownership kepada %s?", "Iya", "Tidak", AccountData[otherid][pName]);
    }
    else if(type >= 1 && type < 6)
    {
        format(wsEmploy[id][(type - 1)], MAX_PLAYER_NAME, AccountData[otherid][pName]);
        SendClientMessageEx(playerid, -1, ""LIGHTGOLDENROD"[WORKSHOP]"WHITE" Anda berhasil menambahkan "LIGHTGOLDENROD"%s"WHITE" sebagai pekerja Workshop.", AccountData[otherid][pName]);
        SendClientMessageEx(otherid, -1, ""LIGHTGOLDENROD"[WORKSHOP] "LIGHTGOLDENROD"%s"WHITE" menambahkan anda"WHITE" sebagai pekerja di Workshopnya.", AccountData[playerid][pName]);
        InsertWorkshopLogs(playerid, sprintf("%s has invite %s in the %s", AccountData[playerid][pName], wsEmploy[id][(type -  1)], WorkshopData[id][wsName]), id);
        Workshop_Save(id); 
    }
    Workshop_Refresh(id);
    Streamer_Update(playerid);
    return 1;
}

Dialog:WsSetOwnerConfirm(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        DeletePVar(playerid, "TransferWorkshop");
        return 1;
    }

    new otherid = GetPVarInt(playerid, "TransferWorkshop"), id = AccountData[playerid][pInWs];
    if(!IsPlayerConnected(otherid))
    {
        DeletePVar(playerid, "TransferWorkshop");
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    }

    if(!IsPlayerNearPlayer(playerid, otherid, 5.0))
    {
        DeletePVar(playerid, "TransferWorkshop");
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak di dekat anda!");
    }

    SendClientMessageEx(playerid, -1, ""LIGHTGOLDENROD"[WORKSHOP]"WHITE" Anda berhasil mentransfer owner Workshop kepada "LIGHTGOLDENROD"%s", AccountData[otherid][pName]);
    SendClientMessageEx(otherid, -1, ""LIGHTGOLDENROD"[WORKSHOP] "LIGHTGOLDENROD"%s"WHITE" telah mentransfer workshopnya, kini menjadi milik anda.", AccountData[playerid][pName]);
    format(WorkshopData[id][wsOwner], MAX_PLAYER_NAME, AccountData[otherid][pName]);
    Workshop_Save(id);
    Workshop_Refresh(id);
    InsertWorkshopLogs(playerid, sprintf("%s has transfered %s workshop to %s", AccountData[playerid][pName], WorkshopData[id][wsName], AccountData[otherid][pName]), id);

    DeletePVar(playerid, "TransferWorkshop");
    return 1;
}

Dialog:WorkshopMoney(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs];
    switch(listitem)
    {
        case 0: 
        {
            if(!IsWorkshopOwner(playerid, id))
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan pemilik Workshop!");
            
            Dialog_Show(playerid, "WorkshopWdMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Withdraw Money", WorkshopData[id][wsName]), ""WHITE"Current Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda ambil:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));
        }
        case 1:
        {
            Dialog_Show(playerid, "WorkshopDpMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Deposit Money", WorkshopData[id][wsName]), ""WHITE"Current Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda masukkan:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));
        }
    }
    return 1;
}

Dialog:WorkshopWdMoney(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs], ammount = strval(inputtext);
    if(ammount < 1) return Dialog_Show(playerid, "WorkshopWdMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Withdraw Money", WorkshopData[id][wsName]), 
    ""WHITE"Error: Tidak bisa memasukkan angka kurang dari 1!\nCurrent Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda ambil:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));

    if(WorkshopData[id][wsMoney] < ammount) return Dialog_Show(playerid, "WorkshopWdMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Withdraw Money", WorkshopData[id][wsName]), 
    ""WHITE"Error: Uang Workshop tidak sebanyak itu!\nCurrent Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda ambil:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));

    WorkshopData[id][wsMoney] -= ammount;
    GivePlayerMoneyEx(playerid, ammount);
    ShowItemBox(playerid, "Uang", sprintf("Received %sx", FormatMoney(ammount)), 1212, 5);
    Workshop_Save(id);

    InsertWorkshopLogs(playerid, sprintf("Taking %s from the Workshop %s", FormatMoney(ammount), WorkshopData[id][wsName]), id);
    return 1;
}

Dialog:WorkshopDpMoney(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new id = AccountData[playerid][pInWs], ammount = strval(inputtext);
    if(ammount < 1) return Dialog_Show(playerid, "WorkshopDpMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Deposit Money", WorkshopData[id][wsName]), 
    ""WHITE"Error: Tidak bisa memasukkan angka kurang dari 1!\nCurrent Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda masukkan:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));

    if(AccountData[playerid][pMoney] < ammount) return Dialog_Show(playerid, "WorkshopDpMoney", DIALOG_STYLE_INPUT, sprintf("(%s) Deposit Money", WorkshopData[id][wsName]), 
    ""WHITE"Error: Uang anda tidak sebanyak itu!\nCurrent Money:"GREEN" %s\n\n"WHITE"Mohon masukkan jumlah uang yang ingin anda masukkan:", "Submit", "Cancel", FormatMoney(WorkshopData[id][wsMoney]));

    WorkshopData[id][wsMoney] += ammount;
    TakePlayerMoneyEx(playerid, ammount);
    ShowItemBox(playerid, "Uang", sprintf("Removed %sx", FormatMoney(ammount)), 1212, 5);
    Workshop_Save(id);

    InsertWorkshopLogs(playerid, sprintf("Stored %s into the Workshop %s", FormatMoney(ammount), WorkshopData[id][wsName]), id);
    return 1;
}


/* workshop brankas */

Dialog:WorkshopVault(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
        return 1;
    }

    switch(listitem)
    {
        case 0: //deposit
        {
            new str[1218], count;
            format(str, sizeof(str), "Nama Item\tJumlah\n");
            for(new index; index < MAX_INVENTORY; index++)
            {
                if(InventoryData[playerid][index][invExists])
                {
                    for(new i; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], InventoryData[playerid][index][invItem], true))
                    {
                        format(str, sizeof(str), "%s%s\t%d\n", str, InventoryData[playerid][index][invItem], InventoryData[playerid][index][invQuantity]);
                        if(count < (200)) PlayerListitem[playerid][count++] = index;
                    }
                }
            }

            if(count == 0)
            {
                Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
                "Anda tidak memiliki barang yang dapat disimpan!", "Tutup", "");
            }
            else
            {
                Dialog_Show(playerid, "WorkshopVaultDeposit", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", str, "Pilih", "Batal");
            }
        }
        case 1: //withdraw
        {
            index_pagination[playerid] = 0;
            Workshop_ShowBrankas(playerid, AccountData[playerid][pInWs]);
        }
    }
    return 1;
}

Dialog:WorkshopVaultDeposit(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
        return 1;
    }
    if(listitem == -1) 
    {
        AccountData[playerid][pMenuShowed] = false;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
    }

    AccountData[playerid][pTempValue] = listitem;

    if(!strcmp(InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], "Changename Card")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat menyimpan Changename Card ke penyimpanan manapun!");
	if(!strcmp(InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], "Hunt Ammo"))
	{
		if(IsPlayerHunting[playerid])
		{
			ResetWeapon(playerid, 34);
			if(PlayerHasItem(playerid, "Hunt Ammo"))
			{
				GivePlayerWeaponEx(playerid, 34, Inventory_Count(playerid, "Hunt Ammo"), WEAPON_TYPE_PLAYER);
			}
		}
	}
    
    new shstr[528];
    format(shstr, sizeof(shstr), ""WHITE"Anda akan menyimpan item:\nNama: "CYAN"%s\n"WHITE"Jumlah di tas: "YELLOW"%d\n"WHITE"Mohon masukkan jumlah yang ingin disimpan:", InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], InventoryData[playerid][PlayerListitem[playerid][listitem]][invQuantity]);
    Dialog_Show(playerid, "WorkshopVaultIn", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
    shstr, "Input", "Batal");
    return 1;
}
Dialog:WorkshopVaultIn(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
        return 1;
    }

    if(AccountData[playerid][pTempValue] == -1)
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
        return 1;
    }

    new shstr[512], id = AccountData[playerid][pTempValue];
    if(isnull(inputtext)) 
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), "Anda akan menyimpan item:\nNama: %s\nJumlah di tas: %d\nTidak dapat dikosongkan!\nMohon masukkan berapa jumlah yang ingin disimpan:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
        Dialog_Show(playerid, "WorkshopVaultIn", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    if(!IsNumericEx(inputtext))
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), "Anda akan menyimpan item:\nNama: %s\nJumlah di tas: %d\nMohon diisi hanya angka!\nMohon masukkan berapa jumlah yang ingin disimpan:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
        Dialog_Show(playerid, "WorkshopVaultIn", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    if(strval(inputtext) < 1 || strval(inputtext) > InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity])
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), "Anda akan menyimpan item:\nNama: %s\nJumlah di tas: %d\nJumlah tidak valid!\nMohon masukkan berapa jumlah yang ingin disimpan:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
        Dialog_Show(playerid, "WorkshopVaultIn", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    new quantity = strval(inputtext);

    new invstr[1028];
    mysql_format(g_SQL, shstr, sizeof(shstr), "SELECT * FROM `workshop_brankas` WHERE `WID` = %d AND `Item` = '%e'", AccountData[playerid][pInWs], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
    mysql_query(g_SQL, shstr);

    new rows = cache_num_rows();
    if(rows > 0)
    {
        mysql_format(g_SQL, invstr, sizeof(invstr), "UPDATE `workshop_brankas` SET `Quantity` = `Quantity` + %d WHERE `WID` = %d AND `Item` = '%e'", quantity, AccountData[playerid][pInWs], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
        mysql_pquery(g_SQL, invstr);

        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menyimpan item tersebut.");

        for(new x; x < MAX_WORKSHOP_ITEMS; ++x)
        {
            if(WorkshopBrankas[x][workshopBrankasExists]  && WorkshopBrankas[x][workshopBrankasWID] == AccountData[playerid][pInWs] && !strcmp(WorkshopBrankas[x][workshopBrankasTemp], InventoryData[playerid][PlayerListitem[playerid][id]][invItem], true))
            {
                WorkshopBrankas[x][workshopBrankasQuant] += quantity;
            }
        }
    }
    else
    {
        for(new x; x < MAX_WORKSHOP_ITEMS; ++x)
        {
            if(!WorkshopBrankas[x][workshopBrankasExists]) 
            {
                WorkshopBrankas[x][workshopBrankasExists] = true;
                WorkshopBrankas[x][workshopBrankasWID] = AccountData[playerid][pInWs];
                strcopy(WorkshopBrankas[x][workshopBrankasTemp], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
                WorkshopBrankas[x][workshopBrankasModel] = InventoryData[playerid][PlayerListitem[playerid][id]][invModel];
                WorkshopBrankas[x][workshopBrankasQuant] = quantity;

                mysql_format(g_SQL, invstr, sizeof(invstr), "INSERT INTO `workshop_brankas` SET `WID` = %d, `Item`='%e', `Model`=%d, `Quantity`=%d", AccountData[playerid][pInWs], InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invModel], quantity);
                mysql_pquery(g_SQL, invstr, "OnWorkshopDeposit", "id", playerid, x);

                break;
            }
        }
    }
    ShowItemBox(playerid, InventoryData[playerid][PlayerListitem[playerid][id]][invItem], sprintf("Removed %dx", quantity), InventoryData[playerid][PlayerListitem[playerid][id]][invModel], 5);
    Inventory_Remove(playerid, InventoryData[playerid][PlayerListitem[playerid][id]][invItem], quantity);
    return 1;
}
Dialog:WorkshopVaultWithdraw(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
        return 1;
    }

    if(listitem == -1) 
    {
        AccountData[playerid][pMenuShowed] = false;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
    }

    if(!strcmp(inputtext, ">> Selanjutnya", true)) 
    {
        index_pagination[playerid]++;

        new
            max_contact_page = MAX_WORKSHOP_ITEMS / MAX_PAGINATION_PAGES;

        if(index_pagination[playerid] >= max_contact_page) 
        {
            index_pagination[playerid] = max_contact_page;
        }
        Workshop_ShowBrankas(playerid, AccountData[playerid][pInWs]);
    }
    else if(!strcmp(inputtext, "<< Sebelumnya", true)) 
    {
        index_pagination[playerid]--;
        if(index_pagination[playerid] <= 0) {
            index_pagination[playerid] = 0;
        }
        Workshop_ShowBrankas(playerid, AccountData[playerid][pInWs]);
    }
    else 
    {

        if(PlayerListitem[playerid][listitem] == -1)
        {
            AccountData[playerid][pMenuShowed] = false;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
        }

        AccountData[playerid][pTempValue] = listitem;
        new shstr[528];
        format(shstr, sizeof(shstr), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Mohon masukkan berapa jumlah yang ingin diambil:", WorkshopBrankas[PlayerListitem[playerid][listitem]][workshopBrankasTemp], WorkshopBrankas[PlayerListitem[playerid][listitem]][workshopBrankasQuant]);
        Dialog_Show(playerid, "WorkshopVaultOut", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
    }
    return 1;
}
Dialog:WorkshopVaultOut(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
        return 1;
    }

    if(AccountData[playerid][pTempValue] == -1)
    {
        AccountData[playerid][pMenuShowed] = false;
        ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
        return 1;
    }

    new shstr[512], id = AccountData[playerid][pTempValue];
    if(isnull(inputtext)) 
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Tidak dapat dikosongkan!\nMohon masukkan berapa jumlah yang ingin diambil:", WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant]);
        Dialog_Show(playerid, "WorkshopVaultOut", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    if(!IsNumericEx(inputtext))
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Mohon diisi hanya angka!\nMohon masukkan berapa jumlah yang ingin diambil:", WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant]);
        Dialog_Show(playerid, "WorkshopVaultOut", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    if(strval(inputtext) < 1 || strval(inputtext) > WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant])
    {
        AccountData[playerid][pMenuShowed] = true;
        format(shstr, sizeof(shstr), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Jumlah tidak valid!\nMohon masukkan berapa jumlah yang ingin diambil:", WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant]);
        Dialog_Show(playerid, "WorkshopVaultOut", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lemari Workshop", 
        shstr, "Input", "Batal");
        return 1;
    }

    new quantity = strval(inputtext), jts[150];
    new Float:countingtotalweight;
    countingtotalweight = GetTotalWeightFloat(playerid) + float(quantity * GetItemWeight(WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp]))/1000;
    if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

    if(!strcmp(WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], "Obeng")) 
    {
        if(PlayerHasItem(playerid, "Obeng"))
        {
            return SEM(playerid, "Anda sudah memiliki Obeng!");
        }
        else
        {
            if(quantity > 1) return SEM(playerid, "Anda tidak dapat membawa lebih dari satu Obeng!"); 
        }
    }
    if(!strcmp(WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], "Cangkul")) 
    {
        if(PlayerHasItem(playerid, "Cangkul"))
        {
            return SEM(playerid, "Anda sudah memiliki Cangkul!");
        }
        else
        {
            if(quantity > 1) return SEM(playerid, "Anda tidak dapat membawa lebih dari satu Cangkul!"); 
        }
    }
    
    if(!strcmp(WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], "Smartphone"))
    {
        mysql_format(g_SQL, jts, sizeof(jts), "SELECT * FROM `player_phones` WHERE `phoneOwner`=%d", AccountData[playerid][pID]);
        mysql_pquery(g_SQL, jts, "OnPlayerBuySmartphone", "i", playerid);
    }
    else
    {
        Inventory_Add(playerid, WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasModel], quantity);
    }

    ShowItemBox(playerid, WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp], sprintf("Received %dx", quantity), WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasModel], 5);

    InsertWorkshopLogs(playerid, sprintf("%s took %d %s", AccountData[playerid][pName], quantity, WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp]), AccountData[playerid][pInWs]);

    WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant] -= quantity;
    
    if(WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant] > 0)
    {
        mysql_format(g_SQL, jts, sizeof(jts), "UPDATE `workshop_brankas` SET `Quantity`=%d WHERE `ID`=%d", WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant], WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasID]);
        mysql_pquery(g_SQL, jts);
    }
    else
    {
        mysql_format(g_SQL, jts, sizeof(jts), "DELETE FROM `workshop_brankas` WHERE `ID`=%d", WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasID]);
        mysql_pquery(g_SQL, jts);

        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasExists] = false;
        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasID] = 0;
        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasWID] = -1;
        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasTemp][0] = EOS;
        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasModel] = 0;
        WorkshopBrankas[PlayerListitem[playerid][id]][workshopBrankasQuant] = 0;
    }
    AccountData[playerid][pMenuShowed] = false;
    return 1;
}


forward OnWorkshopCreated(id);
public OnWorkshopCreated(id)
{
	Workshop_Save(id);
	return 1;
}

forward OnWorkshopDeposit(playerid, id);
public OnWorkshopDeposit(playerid, id)
{
    AccountData[playerid][pMenuShowed] = false;
    WorkshopBrankas[id][workshopBrankasID] = cache_insert_id();
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menyimpan item tersebut.");
    return 1;
}

//callback
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_CTRL_BACK && AccountData[playerid][pFaction] == FACTION_NONE && IsWorkshopEmployeE(playerid) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(AccountData[playerid][pInEvent]) return 1;
        
        new count = 0, frmxt[522];
        foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
		{
			if (i % 2 == 0) {
                format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
            }
            else {
                format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
            }
			if(count < (100)) NearestUser[playerid][count++] = i;
		}

        if(count > 0) 
		{
            Dialog_Show(playerid, "FactionPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Workshop Panel", 
            frmxt, "Pilih", "Batal");
		}
    }
    return 1;
}

Dialog:WorkshopPanel(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

    new targetid = NearestSingle[playerid];
    if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");
    if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda terluka parah saat ini!");
    switch(listitem)
    {
        case 0:
        {
            new xjjs[600], count;
            format(xjjs, sizeof(xjjs), "#\tNama Tagihan\tPemberi\tNominal Tagihan\n");
            for(new id; id < MAX_INVOICES; ++id)
            {
                if(InvoiceData[targetid][id][invoiceExists] && InvoiceData[targetid][id][invoiceOwner] == AccountData[targetid][pID]) 
                {
                    format(xjjs, sizeof(xjjs), "%s"WHITE"%d\t"WHITE"%s\t"YELLOW"%s\t"RED"%s\n", xjjs, id + 1, InvoiceData[targetid][id][invoiceName], InvoiceData[targetid][id][invoiceIssuerName], FormatMoney(InvoiceData[targetid][id][invoiceCost]));
                    count++;
                }
            }

            if(count == 0)
            {
                Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Unpaid Invoice", 
                "This person has no invoices.", "Tutup", "");
            }
            else
            {
                Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Unpaid Invoice", 
                xjjs, "Tutup", "");
            }
            NearestSingle[playerid] = INVALID_PLAYER_ID;
        }
        case 1: //invoice manual
        {
            if(!IsPlayerInAnyVehicle(playerid))
            {
                SetPlayerAttachedObject(playerid, 9, 19786, 5, 0.182999, 0.048999, -0.112999, -66.699935, -23.799949, -116.699996, 0.130999, 0.136000, 0.142000, 0, 0);
    		    ApplyAnimation(playerid, "INT_SHOP","shop_loop", 4.1, true, false, false, true, 0, SYNC_ALL);
            }

            Dialog_Show(playerid, "InvoiceSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
            "Mohon masukkan nama dari invoice ini:", "Input", "Batal");
        }
        case 2: //Seret
        {

            if(AccountData[playerid][DraggingID] != INVALID_PLAYER_ID)
            {
                AccountData[playerid][DraggingID] = INVALID_PLAYER_ID;
                if(IsPlayerConnected(AccountData[playerid][DraggingID]))
                {
                    AccountData[AccountData[playerid][DraggingID]][pGetDraggedBy] = INVALID_PLAYER_ID;
                }
                TogglePlayerControllable(targetid, true);
                ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah berhenti menggendong seseorang.");
                return 1;
            }

            foreach(new i: Player)
            {
                if(AccountData[i][DraggingID] == playerid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat menyeret seseorang yang sedang menyeret orang lain!");
            }

            AccountData[playerid][DraggingID] = targetid;
            AccountData[targetid][pGetDraggedBy] = playerid;
            TogglePlayerControllable(targetid, false);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggendong seseorang.");
            NearestSingle[playerid] = INVALID_PLAYER_ID;
        }
        case 3: //borgol
        {
            AccountData[targetid][pCuffed] = true;
            GameTextForPlayer(targetid, "~r~Terborgol", 3500, 3);
            SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);
            ShowTDN(targetid, NOTIFICATION_INFO, "Anda telah diborgol!");
            NearestSingle[playerid] = INVALID_PLAYER_ID;
        }
        case 4: //buka borgol
        {
            AccountData[targetid][pCuffed] = false;
            GameTextForPlayer(targetid, "~g~Borgol Dilepas", 3500, 3);
            SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
            ShowTDN(targetid, NOTIFICATION_INFO, "Borgol anda telah dilepas!");
            NearestSingle[playerid] = INVALID_PLAYER_ID;
        }
        case 5: //geledah
        {
            ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, false, false, false, false, 0, SYNC_ALL);

            new str[1218], count;
            format(str, sizeof(str), "Nama Item\tJumlah\n");
            for(new index; index < MAX_INVENTORY; index++)
            {
                if(InventoryData[targetid][index][invExists])
                {
                    for(new i; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], InventoryData[targetid][index][invItem], true))
                    {
                        if (i % 2 == 0)
                        {
                            format(str, sizeof(str), "%s"WHITE"%s\t"WHITE"%d\n", str, InventoryData[targetid][index][invItem], InventoryData[targetid][index][invQuantity]);
                        }
                        else {
                            format(str, sizeof(str), "%s"GRAY"%s\t"GRAY"%d\n", str, InventoryData[targetid][index][invItem], InventoryData[targetid][index][invQuantity]);
                        }
                        count++;
                    }
                }
            }

            if(count == 0)
            {
                Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Geledah", 
                "Pemain tersebut tidak memiliki item apapun!", "Tutup", "");
            }
            else
            {
                Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Geledah", str, "Tutup", "");
            }
        }
    }
    return 1;
}