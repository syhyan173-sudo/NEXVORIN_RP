
#include "core/cef/cef_api"

#if defined _GARAGE_CEF_INC
	#endinput
#endif
#define _GARAGE_CEF_INC

#define GARCEF_RESOURCE          "ui_garage"
#define GARCEF_URL               "http://cef/ui_garage/index.html"
#define GARCEF_MAX_ITEMS         32
#define GARCEF_ARGUMENT_INTEGER  1
#define GARCEF_INT(%0)           1, %0

#define GARCEF_NAME_CELLS        4
#define GARCEF_PLATE_CELLS       2
#define GARCEF_TITLE_CELLS       6

#define GARCEF_STATUS_HERE       0
#define GARCEF_STATUS_OUT        1

#define GARCEF_NOTICE_NOT_NEAR   1
#define GARCEF_NOTICE_GONE       2
#define GARCEF_NOTICE_OUT        3

new bool:GarCefReady[MAX_PLAYERS],
    bool:GarCefOpen[MAX_PLAYERS],
    GarCefGarage[MAX_PLAYERS],
    GarCefVeh[MAX_PLAYERS][GARCEF_MAX_ITEMS],
    bool:GarCefFav[MAX_PLAYERS][MAX_PRIVATE_VEHICLE];

forward GarageCefOnCefInitialize(playerid, success);
forward GarageCefBrowserCreated(playerid);
forward CreateGarageCefUI();
forward OnGarageReady(playerid, browserid);
forward OnGarageClose(playerid, browserid);
forward OnGarageTakeOut(playerid, browserid, index);
forward OnGarageFav(playerid, browserid, index, fav);
forward OnGarageFavLoaded(playerid);

GarageCefCreateTable()
{
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `garage_favorites` (`Account_ID` INT NOT NULL, `PVeh_ID` INT NOT NULL, PRIMARY KEY (`Account_ID`, `PVeh_ID`))");
	return 1;
}

GarageCefOnCefInitialize(playerid, success)
{
	GarCefReady[playerid] = false;
	GarCefOpen[playerid] = false;

	if(!success)
		return 1;

	CEF_CreateBrowser(playerid, GARAGE_CEF_BROWSER, GARCEF_URL, false, true);
	CEF_SetBrowserVisible(playerid, GARAGE_CEF_BROWSER, false);
	return 1;
}

GarageCefBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, GARAGE_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, GARAGE_CEF_BROWSER, false);
	return 1;
}

CreateGarageCefUI()
{
	CEF_AddResource(GARCEF_RESOURCE);

	CEF_RegisterEvent("garage:ready", "OnGarageReady");
	CEF_RegisterEvent("garage:close", "OnGarageClose");
	CEF_RegisterEvent("garage:takeout", "OnGarageTakeOut", GARCEF_ARGUMENT_INTEGER);
	CEF_RegisterEvent("garage:fav", "OnGarageFav", GARCEF_ARGUMENT_INTEGER, GARCEF_ARGUMENT_INTEGER);
	return 1;
}

stock GarCefPackText(const source[], packed[], cells)
{
	new len = strlen(source), index, value, character;

	for(new cell = 0; cell < cells; cell++)
	{
		value = 0;
		for(new byte = 0; byte < 4; byte++)
		{
			character = 0;
			if(index < len)
			{
				character = source[index];
				if(character < 32 || character > 126)
					character = '?';
			}
			value |= (character << (byte * 8));
			index++;
		}
		packed[cell] = value;
	}
	return 1;
}

stock GarCefIsBike(modelid)
{
	switch(modelid)
	{
		case 448, 461, 462, 463, 468, 471, 481, 509, 510, 521, 522, 523, 581, 586: return 1;
	}
	return 0;
}

stock GarCefClamp100(value)
{
	if(value < 0) return 0;
	if(value > 100) return 100;
	return value;
}

GarageCefPushState(playerid, gpid)
{
	new
		count,
		packedTitle[GARCEF_TITLE_CELLS],
		model[32],
		plate[32],
		packedName[GARCEF_NAME_CELLS],
		packedPlate[GARCEF_PLATE_CELLS],
		status,
		fuel,
		engine,
		body,
		Float:hp,
		Float:maxhp;

	CEF_EmitEvent(playerid, GARAGE_CEF_BROWSER, "garage:reset");

	foreach(new id : PvtVehicles)
	{
		if(count >= GARCEF_MAX_ITEMS) break;
		if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) continue;

		if(IsValidVehicle(PlayerVehicle[id][pVehPhysic]))
		{
			status = GARCEF_STATUS_OUT;
			Vehicle_GetStatus(id);
		}
		else if(PlayerVehicle[id][pVehParked] == gpid)
		{
			status = GARCEF_STATUS_HERE;
		}
		else continue;

		format(model, sizeof(model), "%s", GetVehicleModelName(PlayerVehicle[id][pVehModelID]));
		format(plate, sizeof(plate), "%s", PlayerVehicle[id][pVehPlate]);
		GarCefPackText(model, packedName, GARCEF_NAME_CELLS);
		GarCefPackText(plate, packedPlate, GARCEF_PLATE_CELLS);

		hp = PlayerVehicle[id][pVehHealth];
		maxhp = PlayerVehicle[id][pVehMaxHealth];

		engine = (maxhp > 0.0) ? floatround(hp / maxhp * 100.0) : 100;
		fuel = floatround(PlayerVehicle[id][pVehFuel]);
		body = PlayerVehicle[id][pVehBodyBroken] ? 60 : 100;

		CEF_EmitEvent(
			playerid,
			GARAGE_CEF_BROWSER,
			"garage:item",
			GARCEF_INT(count),
			GARCEF_INT(status),
			GARCEF_INT(GarCefIsBike(PlayerVehicle[id][pVehModelID])),
			GARCEF_INT(GarCefClamp100(fuel)),
			GARCEF_INT(GarCefClamp100(engine)),
			GARCEF_INT(GarCefClamp100(body)),
			GARCEF_INT(PlayerVehicle[id][pVehBodyBroken] ? 1 : 0),
			GARCEF_INT(GarCefFav[playerid][id] ? 1 : 0),
			GARCEF_INT(packedName[0]), GARCEF_INT(packedName[1]), GARCEF_INT(packedName[2]), GARCEF_INT(packedName[3]),
			GARCEF_INT(packedPlate[0]), GARCEF_INT(packedPlate[1])
		);

		GarCefVeh[playerid][count] = id;
		count++;
	}

	GarCefPackText(PublicGarage[gpid][pgName], packedTitle, GARCEF_TITLE_CELLS);

	CEF_EmitEvent(
		playerid,
		GARAGE_CEF_BROWSER,
		"garage:open",
		GARCEF_INT(1),
		GARCEF_INT(AccountData[playerid][pBankMoney]),
		GARCEF_INT(AccountData[playerid][pMoney]),
		GARCEF_INT(packedTitle[0]), GARCEF_INT(packedTitle[1]), GARCEF_INT(packedTitle[2]),
		GARCEF_INT(packedTitle[3]), GARCEF_INT(packedTitle[4]), GARCEF_INT(packedTitle[5])
	);
	return 1;
}

GarageCefNotice(playerid, code)
{
	CEF_EmitEvent(playerid, GARAGE_CEF_BROWSER, "garage:notice", GARCEF_INT(code));
	return 1;
}

GarageCefReveal(playerid)
{
	CEF_SetBrowserVisible(playerid, GARAGE_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, GARAGE_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, GARAGE_CEF_BROWSER, "garage:show");
	return 1;
}

GarageCefShow(playerid, gpid)
{
	if(!IsPlayerConnected(playerid) || !GarCefReady[playerid])
		return 0;

	if(!Iter_Contains(PGarages, gpid))
		return 0;

	AllGuiHide(playerid);

	GarCefGarage[playerid] = gpid;
	GarCefOpen[playerid] = true;
	AccountData[playerid][pInGarkot] = gpid;

	new query[160];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `PVeh_ID` FROM `garage_favorites` WHERE `Account_ID` = %d", AccountData[playerid][pID]);
	mysql_pquery(g_SQL, query, "OnGarageFavLoaded", "i", playerid);
	return 1;
}

public OnGarageFavLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !GarCefOpen[playerid])
		return 1;

	new rows = cache_num_rows(), pvehid;

	foreach(new id : PvtVehicles)
	{
		if(PlayerVehicle[id][pVehOwnerID] == AccountData[playerid][pID])
			GarCefFav[playerid][id] = false;
	}

	for(new i; i < rows; i++)
	{
		cache_get_value_name_int(i, "PVeh_ID", pvehid);

		foreach(new id : PvtVehicles)
		{
			if(PlayerVehicle[id][pVehOwnerID] == AccountData[playerid][pID] && PlayerVehicle[id][pVehID] == pvehid)
				GarCefFav[playerid][id] = true;
		}
	}

	GarageCefPushState(playerid, GarCefGarage[playerid]);
	GarageCefReveal(playerid);
	return 1;
}

GarageCefHide(playerid)
{
	if(!GarCefOpen[playerid])
		return 1;

	GarCefOpen[playerid] = false;
	AccountData[playerid][pInGarkot] = -1;

	if(IsPlayerConnected(playerid))
	{
		CEF_EmitEvent(playerid, GARAGE_CEF_BROWSER, "garage:hide");
		CEF_FocusBrowser(playerid, GARAGE_CEF_BROWSER, false);
		CEF_SetBrowserVisible(playerid, GARAGE_CEF_BROWSER, false);

		AllGuiShow(playerid);
	}
	return 1;
}

public OnGarageReady(playerid, browserid)
{
	if(browserid != GARAGE_CEF_BROWSER) return 0;

	GarCefReady[playerid] = true;

	if(GarCefOpen[playerid] && GarCefGarage[playerid] != -1)
	{
		GarageCefPushState(playerid, GarCefGarage[playerid]);
		GarageCefReveal(playerid);
	}
	return 1;
}

public OnGarageClose(playerid, browserid)
{
	if(browserid != GARAGE_CEF_BROWSER) return 0;

	GarageCefHide(playerid);
	return 1;
}

public OnGarageFav(playerid, browserid, index, fav)
{
	if(browserid != GARAGE_CEF_BROWSER || !GarCefOpen[playerid]) return 0;
	if(index < 0 || index >= GARCEF_MAX_ITEMS) return 0;

	new id = GarCefVeh[playerid][index];
	if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) return 0;

	new query[160];
	GarCefFav[playerid][id] = (fav != 0);

	if(fav)
	{
		mysql_format(g_SQL, query, sizeof(query), "INSERT IGNORE INTO `garage_favorites` (`Account_ID`, `PVeh_ID`) VALUES (%d, %d)", AccountData[playerid][pID], PlayerVehicle[id][pVehID]);
	}
	else
	{
		mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `garage_favorites` WHERE `Account_ID` = %d AND `PVeh_ID` = %d", AccountData[playerid][pID], PlayerVehicle[id][pVehID]);
	}
	mysql_pquery(g_SQL, query);
	return 1;
}

public OnGarageTakeOut(playerid, browserid, index)
{
	if(browserid != GARAGE_CEF_BROWSER || !GarCefOpen[playerid]) return 0;

	new gpid = GarCefGarage[playerid];

	if(index < 0 || index >= GARCEF_MAX_ITEMS) return 0;
	if(!Iter_Contains(PGarages, gpid)) return 0;

	if(PublicGarage_Nearest(playerid) != gpid)
	{
		GarageCefNotice(playerid, GARCEF_NOTICE_NOT_NEAR);
		return 1;
	}

	new id = GarCefVeh[playerid][index];

	if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID] || PlayerVehicle[id][pVehParked] != gpid)
	{
		GarageCefNotice(playerid, GARCEF_NOTICE_GONE);
		return 1;
	}

	if(IsValidVehicle(PlayerVehicle[id][pVehPhysic]))
	{
		GarageCefNotice(playerid, GARCEF_NOTICE_OUT);
		return 1;
	}

	GarageCefHide(playerid);
	GarageTakeOutVehicle(playerid, id, gpid);
	return 1;
}
