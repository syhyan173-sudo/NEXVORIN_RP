
CompassUpdate(playerid)
{
    if(!CompassReady[playerid] || !CompassWanted[playerid])
        return 0;

    static Float:fx, Float:fy, Float:fz, Float:x, Float:y, Float:z;
    static Float:ang, location[32], city[32];

    GetPlayerCameraFrontVector(playerid, fx, fy, fz);

    ang = atan2(fx, fy);
    if(ang < 0.0)
        ang += 360.0;

    new hd = floatround(ang, floatround_floor) % 360;

    if(hd != CompassHeadingLast[playerid])
    {
        CompassHeadingLast[playerid] = hd;
        CEF_EmitEvent(playerid, COMPASS_CEF_BROWSER, "compass:heading", COMPASS_ARG_INT(hd * 10));
    }

    new now = GetTickCount();

    if(now - CompassZoneTick[playerid] < 1000)
        return 1;

    CompassZoneTick[playerid] = now;

    GetPlayerPos(playerid, x, y, z);

    // NAMA DAERAH
    format(location, sizeof(location), "%s", GetLocation(x, y, z));

    if(strcmp(location, CompassZoneLast[playerid]))
    {
        format(CompassZoneLast[playerid], sizeof(CompassZoneLast[]), "%s", location);

        new pkZone[8];
        CompassPack(location, pkZone);
        CEF_EmitEvent(playerid, COMPASS_CEF_BROWSER, "compass:zone", COMPASS_ARG_PACK(pkZone));
    }

    format(city, sizeof(city), "%s", GetCityName(x, y, z));

    if(strcmp(city, CompassCityLast[playerid]))
    {
        format(CompassCityLast[playerid], sizeof(CompassCityLast[]), "%s", city);

        new pkCity[8];
        CompassPack(city, pkCity);
        CEF_EmitEvent(playerid, COMPASS_CEF_BROWSER, "compass:city", COMPASS_ARG_PACK(pkCity));
    }
    return 1;
}

ptask CompassTimerUpdate[250](playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(!IsPlayerConnected(playerid))
        return 1;

    if(AccountData[playerid][pSpawned] &&
        CompassWanted[playerid] &&
        GetPVarInt(playerid, "HudType") < 1)
    {
        CompassUpdate(playerid);
    }
    return 1;
}
