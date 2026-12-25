
#include "core/cef/cef_api"

#define CEF_RESOURCE_KNOCK		"ui_knockdown"
#define CEF_URL_KNOCK			"http://cef/ui_knockdown/index.html"
#define KNOCK_CEF_BROWSER		199

new bool:KnockUIReady[MAX_PLAYERS],
bool:KnockUIActive[MAX_PLAYERS],
KnockUILeft[MAX_PLAYERS],
KnockUITotal[MAX_PLAYERS];

forward OnKnockUIReady(playerid, browserid);


stock KnockUISendState(playerid)
{
  if(!IsPlayerConnected(playerid) || !KnockUIReady[playerid]) return 0;

  CEF_EmitEvent(playerid, KNOCK_CEF_BROWSER, "knock:state", 1, KnockUILeft[playerid], 1, KnockUITotal[playerid]);
  return 1;
}


KnockUIShow(playerid, left)
{
  if(!IsPlayerConnected(playerid)) return 0;

  KnockUIActive[playerid] = true;
  if(left > KnockUITotal[playerid]) KnockUITotal[playerid] = left;
  KnockUILeft[playerid] = left;

  if(!KnockUIReady[playerid]) return 1;

  CEF_SetBrowserVisible(playerid, KNOCK_CEF_BROWSER, true);
  CEF_EmitEvent(playerid, KNOCK_CEF_BROWSER, "knock:show");
  KnockUISendState(playerid);
  return 1;
}

KnockUISetTime(playerid, left)
{
  if(!IsPlayerConnected(playerid)) return 0;

  KnockUILeft[playerid] = left;
  return KnockUISendState(playerid);
}

KnockUIHide(playerid)
{
  KnockUIActive[playerid] = false;
  KnockUILeft[playerid] = 0;
  KnockUITotal[playerid] = 0;

  if(!KnockUIReady[playerid]) return 1;

  CEF_EmitEvent(playerid, KNOCK_CEF_BROWSER, "knock:hide");
  CEF_SetBrowserVisible(playerid, KNOCK_CEF_BROWSER, false);
  return 1;
}


CreateKnockUI()
{
  CEF_AddResource(CEF_RESOURCE_KNOCK);
  CEF_RegisterEvent("knock:ready", "OnKnockUIReady");
  return 1;
}

KnockUIOnCefInitialize(playerid, success)
{
  KnockUIReady[playerid] = false;

  if(!success) return 1;

  CEF_CreateBrowser(playerid, KNOCK_CEF_BROWSER, CEF_URL_KNOCK, false, true);
  CEF_SetBrowserVisible(playerid, KNOCK_CEF_BROWSER, false);
  return 1;
}

KnockUIOnBrowserCreated(playerid)
{
  CEF_FocusBrowser(playerid, KNOCK_CEF_BROWSER, false);
  CEF_SetBrowserVisible(playerid, KNOCK_CEF_BROWSER, false);
  return 1;
}

public OnKnockUIReady(playerid, browserid)
{
  if(!IsPlayerConnected(playerid) || browserid != KNOCK_CEF_BROWSER) return 0;

  KnockUIReady[playerid] = true;

  if(KnockUIActive[playerid])
  {
  CEF_SetBrowserVisible(playerid, KNOCK_CEF_BROWSER, true);
  CEF_EmitEvent(playerid, KNOCK_CEF_BROWSER, "knock:show");
  KnockUISendState(playerid);
  }
  return 1;
}
