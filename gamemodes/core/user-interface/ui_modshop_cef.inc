
#include "core/cef/cef_api"

#if defined _UI_MODSHOP_CEF_INC
    #endinput
#endif
#define _UI_MODSHOP_CEF_INC

#define MODSHOP_CEF_URL				"http://cef/ui_modshop/index.html"
#define MODSHOP_CEF_ARGUMENT_INTEGER	1
#define MODSHOP_ARG_INT(%0)			1, %0
#define MODSHOP_ARG_PACK(%0)		1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]
#define MODSHOP_VALUE_PART			8
#define MODSHOP_VALUE_MAX			48

new bool:ModshopCefReady[MAX_PLAYERS],
    bool:ModshopCefOpen[MAX_PLAYERS];

forward ModshopAction(playerid, action);
forward ModshopCefOnCefInitialize(playerid, success);
forward ModshopCefBrowserCreated(playerid);
forward OnModshopReady(playerid, browserid);
forward OnModshopCefAction(playerid, browserid, action);

ModshopCefOnCefInitialize(playerid, success)
{
    ModshopCefReady[playerid] = false;
    ModshopCefOpen[playerid] = false;
    if(!success) return 1;
    return 1;
}

ModshopCefBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, MODSHOP_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, MODSHOP_CEF_BROWSER, false);
    return 1;
}

CreateModshopCefUI()
{
    CEF_RegisterEvent("modshop:ready", "OnModshopReady");
    CEF_RegisterEvent("modshop:action", "OnModshopCefAction", MODSHOP_CEF_ARGUMENT_INTEGER);
    return 1;
}

public OnModshopReady(playerid, browserid)
{
    if(browserid != MODSHOP_CEF_BROWSER) return 0;
    ModshopCefReady[playerid] = true;
    return 1;
}

public OnModshopCefAction(playerid, browserid, action)
{
    if(browserid != MODSHOP_CEF_BROWSER || !ModshopCefOpen[playerid]) return 0;
    return ModshopAction(playerid, action);
}

ModshopCefShow(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;
    if(!ModshopCefReady[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Panel modshop sedang dimuat, coba lagi sebentar.");

    ModshopCefOpen[playerid] = true;
    CEF_SetBrowserVisible(playerid, MODSHOP_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, MODSHOP_CEF_BROWSER, true);
    CEF_EmitEvent(playerid, MODSHOP_CEF_BROWSER, "modshop:show");
    return 1;
}

ModshopCefHide(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    ModshopCefOpen[playerid] = false;
    if(ModshopCefReady[playerid])
    {
        CEF_EmitEvent(playerid, MODSHOP_CEF_BROWSER, "modshop:hide");
        CEF_FocusBrowser(playerid, MODSHOP_CEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, MODSHOP_CEF_BROWSER, false);
    }
    return 1;
}

ModshopCefSetValue(playerid, const text[])
{
    if(!IsPlayerConnected(playerid) || !ModshopCefReady[playerid]) return 0;

    new len = strlen(text);
    if(len > MODSHOP_VALUE_MAX) len = MODSHOP_VALUE_MAX;
    new parts = (len + MODSHOP_VALUE_PART - 1) / MODSHOP_VALUE_PART;

    for(new p = 0; p < parts; p++)
    {
        new chunk[MODSHOP_VALUE_PART];
        for(new c = 0; c < MODSHOP_VALUE_PART; c++)
        {
            new idx = p * MODSHOP_VALUE_PART + c;
            chunk[c] = (idx < len) ? text[idx] : 0;
        }
        CEF_EmitEvent(playerid, MODSHOP_CEF_BROWSER, "modshop:part", MODSHOP_ARG_INT(p), MODSHOP_ARG_PACK(chunk));
    }
    CEF_EmitEvent(playerid, MODSHOP_CEF_BROWSER, "modshop:value", MODSHOP_ARG_INT(parts));
    return 1;
}
