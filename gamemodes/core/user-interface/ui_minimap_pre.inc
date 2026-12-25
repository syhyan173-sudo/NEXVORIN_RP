

#if defined _UI_MINIMAP_PRE_INC
    #endinput
#endif
#define _UI_MINIMAP_PRE_INC

#define MINIMAP_MAX_ICONS 512

new bool:HudMapUsed[MINIMAP_MAX_ICONS],
    HudMapStreamerID[MINIMAP_MAX_ICONS],
    HudMapOwner[MINIMAP_MAX_ICONS],
    HudMapType[MINIMAP_MAX_ICONS],
    HudMapColor[MINIMAP_MAX_ICONS];

new Float:HudMapX[MINIMAP_MAX_ICONS],
    Float:HudMapY[MINIMAP_MAX_ICONS];

forward HudMapOnAdd(slot);
forward HudMapOnRemove(slot);
forward HudMapOnMove(slot);
forward HudMapSync(playerid);
forward HudMapOnRaceCP(playerid, Float:x, Float:y, Float:z);
forward HudMapOnRouteGone(playerid);

new HudMapRouteRef[MAX_PLAYERS];

stock HudMapFindFree()
{
    for (new i = 0; i < MINIMAP_MAX_ICONS; i++)
    {
        if (!HudMapUsed[i]) return i;
    }
    return -1;
}

stock HudMapFindByStreamer(sid)
{
    for (new i = 0; i < MINIMAP_MAX_ICONS; i++)
    {
        if (HudMapUsed[i] && HudMapStreamerID[i] == sid) return i;
    }
    return -1;
}


stock HudMapCreateRaw(Float:x, Float:y, Float:z, type, color,
    worldid, interiorid, playerid, Float:streamdistance, style, areaid, priority)
{
    return CreateDynamicMapIcon(x, y, z, type, color,
        worldid, interiorid, playerid, streamdistance, style, areaid, priority);
}

stock HudMapCreate(Float:x, Float:y, Float:z, type, color,
    worldid = -1, interiorid = -1, playerid = -1,
    Float:streamdistance = STREAMER_MAP_ICON_SD,
    style = MAPICON_LOCAL, areaid = -1, priority = 0)
{
    new sid = HudMapCreateRaw(x, y, z, type, color,
        worldid, interiorid, playerid, streamdistance, style, areaid, priority);

    if (sid == INVALID_STREAMER_ID) return sid;

    new slot = HudMapFindFree();
    if (slot != -1)
    {
        HudMapUsed[slot] = true;
        HudMapStreamerID[slot] = sid;
        HudMapOwner[slot] = playerid;
        HudMapType[slot] = type;
        HudMapColor[slot] = color;
        HudMapX[slot] = x;
        HudMapY[slot] = y;
        HudMapOnAdd(slot);
    }
    return sid;
}

stock HudMapDestroyRaw(sid)
{
    return DestroyDynamicMapIcon(sid);
}

stock HudMapDestroy(sid)
{
    new slot = HudMapFindByStreamer(sid);
    if (slot != -1)
    {
        HudMapUsed[slot] = false;
        HudMapOnRemove(slot);
    }
    return HudMapDestroyRaw(sid);
}


stock STREAMER_TAG_RACE_CP:HudMapRaceCPCreateRaw(type,
    Float:x, Float:y, Float:z,
    Float:nextx, Float:nexty, Float:nextz,
    Float:size,
    worldid = -1,
    interiorid = -1,
    playerid = -1,
    Float:streamdistance = STREAMER_RACE_CP_SD,
    STREAMER_TAG_AREA:areaid = STREAMER_TAG_AREA:-1,
    priority = 0)
{
    return CreateDynamicRaceCP(type,
        x, y, z,
        nextx, nexty, nextz,
        size,
        worldid, interiorid, playerid,
        streamdistance, areaid, priority);
}

stock STREAMER_TAG_RACE_CP:HudMapRaceCPCreate(type,
    Float:x, Float:y, Float:z,
    Float:nextx, Float:nexty, Float:nextz,
    Float:size,
    worldid = -1,
    interiorid = -1,
    playerid = -1,
    Float:streamdistance = STREAMER_RACE_CP_SD,
    STREAMER_TAG_AREA:areaid = STREAMER_TAG_AREA:-1,
    priority = 0)
{
    new STREAMER_TAG_RACE_CP:checkpointid = HudMapRaceCPCreateRaw(
        type,
        x, y, z,
        nextx, nexty, nextz,
        size,
        worldid, interiorid, playerid,
        streamdistance, areaid, priority);

    if (_:checkpointid == INVALID_STREAMER_ID) return checkpointid;

    if (playerid >= 0 && playerid < MAX_PLAYERS && IsPlayerConnected(playerid))
    {
        HudMapOnRaceCP(playerid, x, y, z);

        HudMapRouteRef[playerid] = _:checkpointid + 1;
    }

    return checkpointid;
}

stock HudMapRaceCPDestroyRaw(STREAMER_TAG_RACE_CP:checkpointid)
{
    return DestroyDynamicRaceCP(checkpointid);
}

stock HudMapRaceCPDestroy(STREAMER_TAG_RACE_CP:checkpointid)
{
    new cpid = _:checkpointid;

    if (cpid >= 0)
    {
        for (new p = 0; p < MAX_PLAYERS; p++)
        {
            if (HudMapRouteRef[p] == cpid + 1) HudMapOnRouteGone(p);
        }
    }
    return HudMapRaceCPDestroyRaw(checkpointid);
}


#define CreateDynamicMapIcon(%0)  HudMapCreate(%0)
#define DestroyDynamicMapIcon(%0) HudMapDestroy(%0)
#define CreateDynamicRaceCP(%0)   HudMapRaceCPCreate(%0)
#define DestroyDynamicRaceCP(%0)  HudMapRaceCPDestroy(%0)

stock HudMapSetPos(sid, Float:x, Float:y)
{
    new slot = HudMapFindByStreamer(sid);
    if (slot == -1) return 0;

    HudMapX[slot] = x;
    HudMapY[slot] = y;
    HudMapOnMove(slot);
    return 1;
}

stock HudMapSetType(sid, type)
{
    new slot = HudMapFindByStreamer(sid);
    if (slot == -1) return 0;

    HudMapType[slot] = type;
    HudMapOnMove(slot);
    return 1;
}
