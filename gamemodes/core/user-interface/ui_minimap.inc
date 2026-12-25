

#if defined _UI_MINIMAP_INC
    #endinput
#endif
#define _UI_MINIMAP_INC

new HudMapLastX[MAX_PLAYERS],
    HudMapLastY[MAX_PLAYERS],
    HudMapLastA[MAX_PLAYERS],
    HudMapLastIn[MAX_PLAYERS];

new bool:HudMapLastOK[MAX_PLAYERS];

new bool:HudMapRouteActive[MAX_PLAYERS];
new Float:HudMapRouteX[MAX_PLAYERS];
new Float:HudMapRouteY[MAX_PLAYERS];


stock HudMapSendIcon(playerid, slot)
{
    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:mapicon",
        HUD_ARG_INT(slot),
        HUD_ARG_INT(floatround(HudMapX[slot])),
        HUD_ARG_INT(floatround(HudMapY[slot])),
        HUD_ARG_INT(HudMapColor[slot]),
        HUD_ARG_INT(HudMapType[slot]));
    return 1;
}

stock HudMapSendRemove(playerid, slot)
{
    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:mapdel",
        HUD_ARG_INT(slot));
    return 1;
}

stock HudMapSendRoute(playerid)
{
    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:route",
        HUD_ARG_INT(floatround(HudMapRouteX[playerid])),
        HUD_ARG_INT(floatround(HudMapRouteY[playerid])),
        HUD_ARG_INT(HudMapRouteActive[playerid] ? 1 : 0));
    return 1;
}


stock HudMapSetWaypoint(playerid, Float:x, Float:y, Float:z)
{
    #pragma unused z

    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    if (!IsPlayerConnected(playerid)) return 0;

    HudMapRouteX[playerid] = x;
    HudMapRouteY[playerid] = y;
    HudMapRouteActive[playerid] = true;
    HudMapRouteRef[playerid] = 0;

    if (HudReady[playerid]) HudMapSendRoute(playerid);
    return 1;
}

public HudMapOnRaceCP(playerid, Float:x, Float:y, Float:z)
{
    return HudMapSetWaypoint(playerid, x, y, z);
}

stock HudMapClearWaypoint(playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    if (!IsPlayerConnected(playerid)) return 0;

    HudMapRouteActive[playerid] = false;
    HudMapRouteX[playerid] = 0.0;
    HudMapRouteY[playerid] = 0.0;
    HudMapRouteRef[playerid] = 0;

    if (HudReady[playerid]) HudMapSendRoute(playerid);
    return 1;
}

public HudMapOnRouteGone(playerid)
{
    return HudMapClearWaypoint(playerid);
}


stock HudMapBroadcast(slot, bool:isremove)
{
    new owner = HudMapOwner[slot];

    if (owner == -1)
    {
        for (new i = 0; i < MAX_PLAYERS; i++)
        {
            if (!IsPlayerConnected(i) || !HudReady[i]) continue;

            if (isremove) HudMapSendRemove(i, slot);
            else HudMapSendIcon(i, slot);
        }
    }
    else if (owner >= 0 && owner < MAX_PLAYERS &&
        IsPlayerConnected(owner) && HudReady[owner])
    {
        if (isremove) HudMapSendRemove(owner, slot);
        else HudMapSendIcon(owner, slot);
    }
    return 1;
}

public HudMapOnAdd(slot)
{
    HudMapBroadcast(slot, false);
    return 1;
}

public HudMapOnRemove(slot)
{
    HudMapBroadcast(slot, true);
    return 1;
}

public HudMapOnMove(slot)
{
    HudMapBroadcast(slot, false);
    return 1;
}


public HudMapSync(playerid)
{
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_RADAR, false);

    for (new s = 0; s < MINIMAP_MAX_ICONS; s++)
    {
        if (!HudMapUsed[s]) continue;
        if (HudMapOwner[s] != -1 && HudMapOwner[s] != playerid) continue;

        HudMapSendIcon(playerid, s);
    }

    HudMapSendRoute(playerid);

    HudMapLastOK[playerid] = false;
    return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason

    for (new s = 0; s < MINIMAP_MAX_ICONS; s++)
    {
        if (HudMapUsed[s] && HudMapOwner[s] == playerid)
        {
            HudMapUsed[s] = false;
            HudMapOnRemove(s);
        }
    }

    HudMapLastOK[playerid] = false;
    HudMapRouteActive[playerid] = false;
    HudMapRouteX[playerid] = 0.0;
    HudMapRouteY[playerid] = 0.0;
    HudMapRouteRef[playerid] = 0;
    return 1;
}


ptask UpdateMinimapPlayer[50](playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 1;

    if (!IsPlayerConnected(playerid) || !HudReady[playerid]) return 1;

    new Float:x, Float:y, Float:z, Float:a;

    if (IsPlayerInAnyVehicle(playerid))
    {
        new vehicleid = GetPlayerVehicleID(playerid);

        GetVehiclePos(vehicleid, x, y, z);
        GetVehicleZAngle(vehicleid, a);
    }
    else
    {
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, a);
    }

    new ix = floatround(x);
    new iy = floatround(y);
    new ia = floatround(a);

    new inside = (GetPlayerInterior(playerid) != 0) ? 1 : 0;

    if (HudMapLastOK[playerid] &&
        ix == HudMapLastX[playerid] &&
        iy == HudMapLastY[playerid] &&
        ia == HudMapLastA[playerid] &&
        inside == HudMapLastIn[playerid])
    {
        return 1;
    }

    HudMapLastOK[playerid] = true;
    HudMapLastX[playerid] = ix;
    HudMapLastY[playerid] = iy;
    HudMapLastA[playerid] = ia;
    HudMapLastIn[playerid] = inside;

    CEF_EmitEvent(playerid, HUD_CEF_BROWSER, "hud:map",
        HUD_ARG_INT(ix),
        HUD_ARG_INT(iy),
        HUD_ARG_INT(ia),
        HUD_ARG_INT(inside)
    );

    return 1;
}


hook OnPlayerSpawn(playerid)
{
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_RADAR, false);
    HudMapLastOK[playerid] = false;
    return 1;
}
