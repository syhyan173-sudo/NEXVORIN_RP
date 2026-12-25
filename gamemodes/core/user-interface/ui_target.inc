
#include "core/cef/cef_api"

#if defined _UI_TARGET_INC
	#endinput
#endif
#define _UI_TARGET_INC

#define CEF_RESOURCE_TARGET		"ui_target"
#define CEF_URL_TARGET			"http://cef/ui_target/index.html"
#define TARGET_MAX_DISTANCE		4.0

enum
{
	TARGET_NONE,
	TARGET_ATM,
	TARGET_WARUNG,
	TARGET_ELEKTRONIK,
	TARGET_GARASI,
	TARGET_BBM,
	TARGET_JERIGEN,
	TARGET_POMP
};

new bool:TargetReady[MAX_PLAYERS],
	bool:TargetOpen[MAX_PLAYERS],
	TargetType[MAX_PLAYERS],
	TargetParam[MAX_PLAYERS],
	Float:TargetPos[MAX_PLAYERS][3];

forward ShowWarung1UI(playerid);
forward ShowElectronicShopUI(playerid);
forward GarageOpenPickDialog(playerid, gpid);
forward GasPump_DoFill(playerid, gp);
forward GasPump_DoBuyJerigen(playerid);
forward GasPump_DoPomp(playerid, gp);

forward TargetOnCefInitialize(playerid, success);
forward TargetOnBrowserCreated(playerid);
forward OnTargetReady(playerid, browserid);
forward OnTargetPick1(playerid, browserid);
forward OnTargetPick2(playerid, browserid);
forward OnTargetPick3(playerid, browserid);
forward OnTargetClose(playerid, browserid);

TargetRunAction(playerid, type, param)
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(!IsPlayerInRangeOfPoint(playerid, TARGET_MAX_DISTANCE, TargetPos[playerid][0], TargetPos[playerid][1], TargetPos[playerid][2]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu jauh dari target!");

	switch(type)
	{
		case TARGET_ATM:
		{
			ApplyAnimation(playerid, "PED", "ATM", 4.1, true, false, false, false, 0, SYNC_ALL); // ATM
			ShowATMUI(playerid);
		}
		case TARGET_WARUNG:
		{
			ShowWarung1UI(playerid);
		}
		case TARGET_ELEKTRONIK:
		{
			ShowElectronicShopUI(playerid);
		}
		case TARGET_GARASI:
		{
			GarageOpenPickDialog(playerid, param);
		}
		case TARGET_POMP:
		{
			GasPump_DoPomp(playerid, param);
		}
		case TARGET_BBM:
		{
			GasPump_DoFill(playerid, param);
		}
		case TARGET_JERIGEN:
		{
			GasPump_DoBuyJerigen(playerid);
		}
	}
	return 1;
}

ShowTargetUI(playerid, type, param = -1)
{
	if(!IsPlayerConnected(playerid) || type == TARGET_NONE) return 0;
	if(TargetOpen[playerid]) return 1;

	GetPlayerPos(playerid, TargetPos[playerid][0], TargetPos[playerid][1], TargetPos[playerid][2]);
	TargetType[playerid] = type;
	TargetParam[playerid] = param;

	if(!TargetReady[playerid]) return TargetRunAction(playerid, type, param);

	TargetOpen[playerid] = true;
	CEF_SetBrowserVisible(playerid, TARGET_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, TARGET_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, TARGET_CEF_BROWSER, "target:show", 1, type);
	return 1;
}

HideTargetUI(playerid)
{
	if(!TargetOpen[playerid]) return 1;
	TargetOpen[playerid] = false;

	if(IsPlayerConnected(playerid))
	{
		CEF_EmitEvent(playerid, TARGET_CEF_BROWSER, "target:hide");
		CEF_FocusBrowser(playerid, TARGET_CEF_BROWSER, false);
		CEF_SetBrowserVisible(playerid, TARGET_CEF_BROWSER, false);
	}
	return 1;
}

public OnTargetReady(playerid, browserid)
{
	TargetReady[playerid] = true;
	return 1;
}

public OnTargetPick1(playerid, browserid)
{
	if(!TargetOpen[playerid]) return 1;

	new type = TargetType[playerid], param = TargetParam[playerid];
	HideTargetUI(playerid);
	if(type == TARGET_POMP) type = TARGET_BBM;
	return TargetRunAction(playerid, type, param);
}

public OnTargetPick2(playerid, browserid)
{
	if(!TargetOpen[playerid]) return 1;

	new type = TargetType[playerid], param = TargetParam[playerid];
	HideTargetUI(playerid);
	if(type == TARGET_POMP) return TargetRunAction(playerid, TARGET_JERIGEN, param);
	return 1;
}

public OnTargetPick3(playerid, browserid)
{
	HideTargetUI(playerid);
	return 1;
}

public OnTargetClose(playerid, browserid)
{
	HideTargetUI(playerid);
	return 1;
}

TargetOnCefInitialize(playerid, success)
{
	TargetReady[playerid] = false;
	TargetOpen[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, TARGET_CEF_BROWSER, CEF_URL_TARGET, false, true);
	CEF_SetBrowserVisible(playerid, TARGET_CEF_BROWSER, false);
	return 1;
}

TargetOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, TARGET_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, TARGET_CEF_BROWSER, false);
	return 1;
}

CreateTargetUI()
{
	CEF_AddResource(CEF_RESOURCE_TARGET);

	CEF_RegisterEvent("target:ready", "OnTargetReady");
	CEF_RegisterEvent("target:pick1", "OnTargetPick1");
	CEF_RegisterEvent("target:pick2", "OnTargetPick2");
	CEF_RegisterEvent("target:pick3", "OnTargetPick3");
	CEF_RegisterEvent("target:close", "OnTargetClose");
	return 1;
}
