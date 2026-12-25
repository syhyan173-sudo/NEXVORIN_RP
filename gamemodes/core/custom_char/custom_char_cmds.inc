#if defined _CUSTOM_CHAR_CMDS_INC
    #endinput
#endif
#define _CUSTOM_CHAR_CMDS_INC

YCMD:customchar(playerid, params[], help)
{
    #pragma unused help
    if(isnull(params) || !strcmp(params, "creator", true))
        return CustomChar_Open(playerid, CUSTOMCHAR_PAGE_CREATOR);

    if(!strcmp(params, "shop", true))
        return CustomChar_Open(playerid, CUSTOMCHAR_PAGE_SHOP);

    if(!strcmp(params, "barber", true))
        return CustomChar_Open(playerid, CUSTOMCHAR_PAGE_BARBER);

    if(!strcmp(params, "tattoo", true) || !strcmp(params, "tatto", true))
        return CustomChar_Open(playerid, CUSTOMCHAR_PAGE_TATTOO);

    if(!strcmp(params, "police", true))
        return CustomChar_Open(playerid, CUSTOMCHAR_PAGE_POLICE);

    if(!strcmp(params, "board", true))
    {
        if(!CustomChar_IsOpen(playerid))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Buka studio terlebih dahulu dengan /customchar.");
        return CustomChar_SetBoard(playerid, !gCustomChar[playerid][ccBoard]);
    }

    if(!strcmp(params, "close", true))
    {
        if(!CustomChar_IsOpen(playerid))
            return 1;
        return CustomChar_Close(playerid, false);
    }

    if(!strcmp(params, "info", true))
    {
        SendClientMessageEx(playerid, X11_LIGHTBLUE,
            "[CustomChar] sampx: %s (client=%d) | CEF: %s | Browser: %s | VW: %d | Asset: %s",
            SX_IsActive(playerid) ? ("ON") : ("OFF"),
            SX_GetClient(playerid),
            CustomCharCefOk[playerid] ? ("OK") : ("NO"),
            CustomCharBrowser[playerid] ? ("CREATED") : ("IDLE"),
            GetPlayerVirtualWorld(playerid),
            CUSTOMCHAR_ASSET_URL
        );
        return 1;
    }

    return SUM(playerid, "/customchar [creator|shop|barber|tattoo|police|board|close|info]");
}
YCMD:ccustom(playerid, params[], help) = customchar;
