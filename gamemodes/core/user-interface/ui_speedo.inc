

#include "core/cef/cef_api"

#define CEF_RESOURCE_SPEEDO      "ui_speedo"
#define CEF_URL_SPEEDO           "http://cef/ui_speedo/index.html"

#define SPEEDO_TOTALED_HP        350.0
#define SPEEDO_MAX_MPH           999
#define SPEEDO_MAX_KMH           999

#define SPEEDO_MODE_DEFAULT      1
#define SPEEDO_MODE_MAX          4

#define SPEEDO_ARG_INT(%0)       1, %0
#define SPEEDO_ARG_BOOL(%0)      1, ((%0) ? 1 : 0)

new bool:SpeedoReady[MAX_PLAYERS],
    bool:SpeedoWanted[MAX_PLAYERS],
    SpeedoLast[MAX_PLAYERS][5],
    SpeedoMode[MAX_PLAYERS];

#define SPEEDO_TEXT_CELLS           8
#define SPEEDO_EMIT_TEXT(%0)        1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]
#define SPEEDO_NO_PLATE_TEXT        "No plate"

new SpeedoInfoVeh[MAX_PLAYERS];

forward OnSpeedoReady(playerid, browserid);
forward NewbieSyncSpeedo(playerid);


SpeedoOnCefInitialize(playerid, success)
{
    SpeedoReady[playerid] = false;
    SpeedoWanted[playerid] = false;
    SpeedoInfoVeh[playerid] = 0;

    for(new i = 0; i < 5; i++)
    {
        SpeedoLast[playerid][i] = -1;
    }

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, SPEEDO_CEF_BROWSER, CEF_URL_SPEEDO, false, true);
    CEF_SetBrowserVisible(playerid, SPEEDO_CEF_BROWSER, false);

    return 1;
}


SpeedoOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(
        playerid,
        SPEEDO_CEF_BROWSER,
        false
    );

    CEF_SetBrowserVisible(
        playerid,
        SPEEDO_CEF_BROWSER,
        false
    );

    return 1;
}


CreateSpeedoUI()
{
    CEF_AddResource(CEF_RESOURCE_SPEEDO);

    CEF_RegisterEvent(
        "speedo:ready",
        "OnSpeedoReady"
    );

    return 1;
}


stock SpeedoSetMode(playerid, mode)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(mode < SPEEDO_MODE_DEFAULT || mode > SPEEDO_MODE_MAX)
        mode = SPEEDO_MODE_DEFAULT;

    SpeedoMode[playerid] = mode;

    if(SpeedoReady[playerid])
    {
        CEF_EmitEvent(
            playerid,
            SPEEDO_CEF_BROWSER,
            "speedo:mode",
            SPEEDO_ARG_INT(SpeedoMode[playerid])
        );
    }

    return 1;
}

SpeedoApply(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(!SpeedoReady[playerid])
        return 0;

    if(SpeedoWanted[playerid])
    {
        CEF_SetBrowserVisible(
            playerid,
            SPEEDO_CEF_BROWSER,
            true
        );

        CEF_EmitEvent(
            playerid,
            SPEEDO_CEF_BROWSER,
            "speedo:mode",
            SPEEDO_ARG_INT(SpeedoMode[playerid])
        );

        CEF_EmitEvent(
            playerid,
            SPEEDO_CEF_BROWSER,
            "speedo:show"
        );

        for(new i = 0; i < 5; i++)
        {
            SpeedoLast[playerid][i] = -1;
        }
        SpeedoInfoVeh[playerid] = 0;

        SpeedoPush(playerid);
    }
    else
    {
        CEF_FocusBrowser(
            playerid,
            SPEEDO_CEF_BROWSER,
            false
        );

        CEF_SetBrowserVisible(
            playerid,
            SPEEDO_CEF_BROWSER,
            false
        );
    }

    return 1;
}


ShowSpeedoUI(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    SpeedoWanted[playerid] = true;

    SpeedoApply(playerid);
    SettingHudRefreshSpeedoAvailability(playerid);
    NewbieSyncSpeedo(playerid);

    SettingHudApplyOne(playerid, 4);

    return 1;
}


HideSpeedoUI(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    SpeedoWanted[playerid] = false;

    SpeedoApply(playerid);
    SettingHudRefreshSpeedoAvailability(playerid);
    NewbieSyncSpeedo(playerid);

    return 1;
}


stock SpeedoPackText(const text[], cells[SPEEDO_TEXT_CELLS])
{
    new len = strlen(text), index = 0;

    for(new cell = 0; cell < SPEEDO_TEXT_CELLS; cell++)
    {
        new value = 0;

        for(new byte = 0; byte < 4; byte++)
        {
            new character = 0;

            if(index < len)
            {
                character = text[index];

                if(character < 32 || character > 126)
                    character = '?';
            }

            value |= (character << (byte * 8));
            index++;
        }

        cells[cell] = value;
    }
    return 1;
}

stock bool:SpeedoGetPlate(vid, plate[], len)
{
    plate[0] = EOS;

    foreach(new pv : PvtVehicles)
    {
        if(PlayerVehicle[pv][pVehPhysic] == vid)
        {
            strcopy(plate, PlayerVehicle[pv][pVehPlate], len);
            break;
        }
    }

    if(plate[0] == EOS || !strcmp(plate, "-"))
    {
        plate[0] = EOS;
        return false;
    }
    return true;
}

stock SpeedoSendInfo(playerid, vid)
{
    new name[SPEEDO_TEXT_CELLS * 4 + 1], plate[SPEEDO_TEXT_CELLS * 4 + 1];
    new nameCells[SPEEDO_TEXT_CELLS], plateCells[SPEEDO_TEXT_CELLS];

    format(name, sizeof(name), "%s", GetVehicleModelName(GetVehicleModel(vid)));

    if(!SpeedoGetPlate(vid, plate, sizeof(plate)))
        format(plate, sizeof(plate), "%s", SPEEDO_NO_PLATE_TEXT);

    SpeedoPackText(name, nameCells);
    SpeedoPackText(plate, plateCells);

    CEF_EmitEvent(
        playerid,
        SPEEDO_CEF_BROWSER,
        "speedo:info",
        SPEEDO_EMIT_TEXT(nameCells),
        SPEEDO_EMIT_TEXT(plateCells)
    );

    SpeedoInfoVeh[playerid] = vid;
    return 1;
}


SpeedoPush(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(!SpeedoReady[playerid] || !SpeedoWanted[playerid])
        return 0;

    new vid = SavingVehID[playerid];

    if(vid == INVALID_VEHICLE_ID || vid <= 0 || !IsValidVehicle(vid))
        return 0;

    if(SpeedoInfoVeh[playerid] != vid)
        SpeedoSendInfo(playerid, vid);


    new Float:kmh = EVF::GetVehicleSpeed(vid);

    if(kmh < 0.0)
        kmh = 0.0;

    new mph = floatround(
        kmh * 0.621371,
        floatround_round
    );

    if(mph < 0)
        mph = 0;

    if(mph > SPEEDO_MAX_MPH)
        mph = SPEEDO_MAX_MPH;


    new kmhi = floatround(
        kmh,
        floatround_round
    );

    if(kmhi > SPEEDO_MAX_KMH)
        kmhi = SPEEDO_MAX_KMH;


    new fuel = VehicleCore[vid][vCoreFuel];

    if(fuel < 0)
        fuel = 0;

    if(fuel > 100)
        fuel = 100;


    new Float:vDmg;
    new Float:maxhp;

    GetVehicleHealth(vid, vDmg);

    maxhp = VehicleCore[vid][vMaxHealth];

    if(maxhp <= 0.0)
        maxhp = 1000.0;

    if(vDmg < 0.0)
        vDmg = 0.0;

    if(vDmg > maxhp)
        vDmg = maxhp;

    new health = floatround(
        vDmg * 100.0 / maxhp,
        floatround_round
    );

    if(health < 0)
        health = 0;

    if(health > 100)
        health = 100;


    new bool:engine = bool:(
        IsEngineVehicle(vid) &&
        GetEngineStatus(vid)
    );

    new bool:lights = bool:GetLightStatus(vid);

    new bool:locked = bool:VehicleCore[vid][vCoreLocked];

    new bool:totaled = bool:(
        vDmg <= SPEEDO_TOTALED_HP
    );


    new bool:buckled = bool:AccountData[playerid][pBuckledOn];

    new flags =
        (engine ? 1 : 0) |
        (lights ? 2 : 0) |
        (locked ? 4 : 0) |
        (totaled ? 8 : 0) |
        (buckled ? 16 : 0);


    if(
        SpeedoLast[playerid][0] == mph &&
        SpeedoLast[playerid][1] == fuel &&
        SpeedoLast[playerid][2] == health &&
        SpeedoLast[playerid][3] == flags &&
        SpeedoLast[playerid][4] == kmhi
    )
    {
        return 1;
    }


    SpeedoLast[playerid][0] = mph;
    SpeedoLast[playerid][1] = fuel;
    SpeedoLast[playerid][2] = health;
    SpeedoLast[playerid][3] = flags;
    SpeedoLast[playerid][4] = kmhi;


    new battery = engine ? 100 : 0;


    CEF_EmitEvent(
        playerid,
        SPEEDO_CEF_BROWSER,
        "speedo:update",
        SPEEDO_ARG_INT(mph),
        SPEEDO_ARG_INT(fuel),
        SPEEDO_ARG_INT(health),
        SPEEDO_ARG_BOOL(engine),
        SPEEDO_ARG_BOOL(lights),
        SPEEDO_ARG_BOOL(locked),
        SPEEDO_ARG_BOOL(totaled),
        SPEEDO_ARG_INT(kmhi),
        SPEEDO_ARG_INT(battery),
        SPEEDO_ARG_BOOL(buckled)
    );

    return 1;
}


public OnSpeedoReady(playerid, browserid)
{
    if(!IsPlayerConnected(playerid) || browserid != SPEEDO_CEF_BROWSER)
        return 0;

    SpeedoReady[playerid] = true;
    SettingHudApplyOne(playerid, 4);

    for(new i = 0; i < 5; i++)
    {
        SpeedoLast[playerid][i] = -1;
    }
    SpeedoInfoVeh[playerid] = 0;

    SpeedoApply(playerid);

    return 1;
}


hook OnPlayerConnect(playerid)
{
    SpeedoMode[playerid] = SPEEDO_MODE_DEFAULT;
    SpeedoWanted[playerid] = false;
    SpeedoReady[playerid] = false;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    SpeedoWanted[playerid] = false;
    SpeedoReady[playerid] = false;
    return 1;
}
