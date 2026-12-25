
#include "core/cef/cef_api"

#if defined _UI_MODIF_CEF_INC
    #endinput
#endif
#define _UI_MODIF_CEF_INC

#define MODIF_CEF_URL				"http://cef/ui_modif/index.html"
#define MODIF_CEF_ARGUMENT_INTEGER	1
#define MODIF_ARG_INT(%0)			1, %0
#define MODIF_ARG_PACK(%0)			1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]
#define MODIF_FIELD_PART			8
#define MODIF_FIELD_MAX				48

new bool:ModifCefReady[MAX_PLAYERS],
    bool:ModifCefOpen[MAX_PLAYERS];

forward ModifCefAction(playerid, action);
forward ModifCefOnCefInitialize(playerid, success);
forward ModifCefBrowserCreated(playerid);
forward OnModifReady(playerid, browserid);
forward OnModifCefAction(playerid, browserid, action);

ModifCefOnCefInitialize(playerid, success)
{
    ModifCefReady[playerid] = false;
    ModifCefOpen[playerid] = false;
    if(!success) return 1;
    return 1;
}

ModifCefBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, MODIF_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, MODIF_CEF_BROWSER, false);
    return 1;
}

CreateModifCefUI()
{
    CEF_RegisterEvent("modif:ready", "OnModifReady");
    CEF_RegisterEvent("modif:action", "OnModifCefAction", MODIF_CEF_ARGUMENT_INTEGER);
    return 1;
}

public OnModifReady(playerid, browserid)
{
    if(browserid != MODIF_CEF_BROWSER) return 0;
    ModifCefReady[playerid] = true;
    return 1;
}

public OnModifCefAction(playerid, browserid, action)
{
    if(browserid != MODIF_CEF_BROWSER || !ModifCefOpen[playerid]) return 0;
    return ModifCefAction(playerid, action);
}

ShowModifCef(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;
    if(!ModifCefReady[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Panel bengkel sedang dimuat, coba lagi sebentar.");

    ModifCefOpen[playerid] = true;
    CEF_SetBrowserVisible(playerid, MODIF_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, MODIF_CEF_BROWSER, true);
    CEF_EmitEvent(playerid, MODIF_CEF_BROWSER, "modif:show");
    return 1;
}

HideModifCef(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    ModifCefOpen[playerid] = false;
    if(ModifCefReady[playerid])
    {
        CEF_EmitEvent(playerid, MODIF_CEF_BROWSER, "modif:hide");
        CEF_FocusBrowser(playerid, MODIF_CEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, MODIF_CEF_BROWSER, false);
    }
    return 1;
}

ModifCefPushField(playerid, key, const text[])
{
    if(!IsPlayerConnected(playerid) || !ModifCefReady[playerid]) return 0;

    new len = strlen(text);
    if(len > MODIF_FIELD_MAX) len = MODIF_FIELD_MAX;
    new parts = (len + MODIF_FIELD_PART - 1) / MODIF_FIELD_PART;

    for(new p = 0; p < parts; p++)
    {
        new chunk[MODIF_FIELD_PART];
        for(new c = 0; c < MODIF_FIELD_PART; c++)
        {
            new idx = p * MODIF_FIELD_PART + c;
            chunk[c] = (idx < len) ? text[idx] : 0;
        }
        CEF_EmitEvent(playerid, MODIF_CEF_BROWSER, "modif:part", MODIF_ARG_INT(key), MODIF_ARG_INT(p), MODIF_ARG_PACK(chunk));
    }
    CEF_EmitEvent(playerid, MODIF_CEF_BROWSER, "modif:field", MODIF_ARG_INT(key), MODIF_ARG_INT(parts));
    return 1;
}

ModifCefPushPage(playerid, page, maxpage)
{
    if(!IsPlayerConnected(playerid) || !ModifCefReady[playerid]) return 0;
    CEF_EmitEvent(playerid, MODIF_CEF_BROWSER, "modif:page", MODIF_ARG_INT(page), MODIF_ARG_INT(maxpage));
    return 1;
}
