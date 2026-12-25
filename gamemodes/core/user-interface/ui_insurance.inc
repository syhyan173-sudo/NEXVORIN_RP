
#include "core/cef/cef_api"

#define CEF_RESOURCE_INSU	"ui_insurance"
#define CEF_URL_INSU		"http://cef/ui_insurance/index.html"
#define INSU_CEF_BROWSER	198

new bool:InsuReady[MAX_PLAYERS],
	InsuTotalSec,
	InsuLeftSec;

forward OnInsuReady(playerid, browserid);


stock InsuSendState(playerid)
{
	if(!IsPlayerConnected(playerid) || !InsuReady[playerid]) return 0;

	CEF_EmitEvent(playerid, INSU_CEF_BROWSER, "insu:state", 1, InsuLeftSec, 1, InsuTotalSec);
	return 1;
}

stock InsuShowFor(playerid)
{
	if(!IsPlayerConnected(playerid) || !InsuReady[playerid]) return 0;

	CEF_SetBrowserVisible(playerid, INSU_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, INSU_CEF_BROWSER, "insu:show");
	InsuSendState(playerid);
	return 1;
}

stock InsuHideFor(playerid)
{
	if(!IsPlayerConnected(playerid) || !InsuReady[playerid]) return 0;

	CEF_EmitEvent(playerid, INSU_CEF_BROWSER, "insu:hide");
	CEF_SetBrowserVisible(playerid, INSU_CEF_BROWSER, false);
	return 1;
}


ShowAsuransiUI(total, left)
{
	InsuTotalSec = total;
	InsuLeftSec = left;

	for(new i = 0; i < MAX_PLAYERS; i++) InsuShowFor(i);
	return 1;
}

UpdateAsuransiUI(left)
{
	InsuLeftSec = left;

	for(new i = 0; i < MAX_PLAYERS; i++) InsuSendState(i);
	return 1;
}

HideAsuransiUI()
{
	InsuLeftSec = 0;
	InsuTotalSec = 0;

	for(new i = 0; i < MAX_PLAYERS; i++) InsuHideFor(i);
	return 1;
}


CreateInsuranceUI()
{
	CEF_AddResource(CEF_RESOURCE_INSU);
	CEF_RegisterEvent("insu:ready", "OnInsuReady");
	return 1;
}

InsuOnCefInitialize(playerid, success)
{
	InsuReady[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, INSU_CEF_BROWSER, CEF_URL_INSU, false, true);
	CEF_SetBrowserVisible(playerid, INSU_CEF_BROWSER, false);
	return 1;
}

InsuOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, INSU_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, INSU_CEF_BROWSER, false);
	return 1;
}

public OnInsuReady(playerid, browserid)
{
	if(!IsPlayerConnected(playerid) || browserid != INSU_CEF_BROWSER) return 0;

	InsuReady[playerid] = true;

	if(InsuLeftSec > 0) InsuShowFor(playerid);
	return 1;
}
