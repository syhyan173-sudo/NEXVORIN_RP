#if defined _UI_SETTINGHUD_INC
    #endinput
#endif
#define _UI_SETTINGHUD_INC

#include "core/cef/cef_api"

#define SETTINGHUD_RESOURCE      "ui_settinghud"
#define SETTINGHUD_URL           "http://cef/ui_settinghud/index.html"
#define SETTINGHUD_COUNT         (5)
#define SETTINGHUD_ARG_INT       (1)

#define SETTINGHUD_MAX_OFFSET    (2000)
#define SETTINGHUD_MIN_SCALE     (10)
#define SETTINGHUD_MAX_SCALE     (1000)

new bool:SettingHudReady[MAX_PLAYERS], bool:SettingHudOpen[MAX_PLAYERS];
new SettingHudX[MAX_PLAYERS][SETTINGHUD_COUNT], SettingHudY[MAX_PLAYERS][SETTINGHUD_COUNT], SettingHudScale[MAX_PLAYERS][SETTINGHUD_COUNT];
new SettingHudRot[MAX_PLAYERS][SETTINGHUD_COUNT];

forward OnSettingHudReady(playerid, browserid);
forward OnSettingHudChange(playerid, browserid, item, x, y, scale);
forward OnSettingHudSave(playerid, browserid);
forward OnSettingHudClose(playerid, browserid);
forward OnSettingHudHbeMode(playerid, browserid, mode);
forward OnSettingHudSpeedoMode(playerid, browserid, mode);
forward OnSettingHudStatsMode(playerid, browserid, mode);
forward OnSettingHudRotChange(playerid, browserid, item, deg);
forward OnSettingHudMapMode(playerid, browserid, mode);
forward OnSettingHudCompassMode(playerid, browserid, mode);

stock SettingHudDefaults(playerid)
{
    for(new i; i < SETTINGHUD_COUNT; i++)
    {
        SettingHudX[playerid][i] = 0;
        SettingHudY[playerid][i] = 0;
        SettingHudScale[playerid][i] = 100;
        SettingHudRot[playerid][i] = 0;
    }
    return 1;
}

CreateSettingHudUI()
{
    CEF_AddResource(SETTINGHUD_RESOURCE);
    CEF_RegisterEvent("settinghud:ready", "OnSettingHudReady");
    CEF_RegisterEvent("settinghud:change", "OnSettingHudChange", SETTINGHUD_ARG_INT, SETTINGHUD_ARG_INT, SETTINGHUD_ARG_INT, SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:save", "OnSettingHudSave");
    CEF_RegisterEvent("settinghud:close", "OnSettingHudClose");
    CEF_RegisterEvent("settinghud:hbemode", "OnSettingHudHbeMode", SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:speedomode", "OnSettingHudSpeedoMode", SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:mapmode", "OnSettingHudMapMode", SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:compassmode", "OnSettingHudCompassMode", SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:statsmode", "OnSettingHudStatsMode", SETTINGHUD_ARG_INT);
    CEF_RegisterEvent("settinghud:rotchange", "OnSettingHudRotChange", SETTINGHUD_ARG_INT, SETTINGHUD_ARG_INT);
    return 1;
}

SettingHudOnCefInitialize(playerid, success)
{
    SettingHudReady[playerid] = false;
    SettingHudOpen[playerid] = false;
    SettingHudDefaults(playerid);
    if(!success) return 1;
    CEF_CreateBrowser(playerid, SETTINGHUD_BROWSER, SETTINGHUD_URL, false, true);
    CEF_SetBrowserVisible(playerid, SETTINGHUD_BROWSER, false);
    return 1;
}

SettingHudOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, SETTINGHUD_BROWSER, false);
    CEF_SetBrowserVisible(playerid, SETTINGHUD_BROWSER, false);
    return 1;
}

public OnSettingHudReady(playerid, browserid)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER) return 0;
    SettingHudReady[playerid] = true;
    if(!SettingHudOpen[playerid])
    {
        CEF_FocusBrowser(playerid, SETTINGHUD_BROWSER, false);
        CEF_SetBrowserVisible(playerid, SETTINGHUD_BROWSER, false);
    }
    SettingHudApplyAll(playerid);
    return 1;
}

stock bool:SettingHudSpeedoAvailable(playerid)
{
    if(!IsPlayerConnected(playerid)) return false;
    if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return false;

    new vehicleid = GetPlayerVehicleID(playerid);
    if(vehicleid == INVALID_VEHICLE_ID || vehicleid <= 0 || !IsValidVehicle(vehicleid)) return false;
    if(!IsEngineVehicle(vehicleid) || !SpeedoWanted[playerid] || !SpeedoReady[playerid]) return false;
    return true;
}

stock SettingHudRefreshSpeedoAvailability(playerid)
{
    if(!IsPlayerConnected(playerid) || !SettingHudOpen[playerid] || !SettingHudReady[playerid]) return 0;

    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:speedoavailability",
        1, SettingHudSpeedoAvailable(playerid) ? 1 : 0);
    return 1;
}

stock SettingHudSanitize(playerid, item)
{
    if(SettingHudX[playerid][item] < -SETTINGHUD_MAX_OFFSET) SettingHudX[playerid][item] = -SETTINGHUD_MAX_OFFSET;
    if(SettingHudX[playerid][item] > SETTINGHUD_MAX_OFFSET) SettingHudX[playerid][item] = SETTINGHUD_MAX_OFFSET;
    if(SettingHudY[playerid][item] < -SETTINGHUD_MAX_OFFSET) SettingHudY[playerid][item] = -SETTINGHUD_MAX_OFFSET;
    if(SettingHudY[playerid][item] > SETTINGHUD_MAX_OFFSET) SettingHudY[playerid][item] = SETTINGHUD_MAX_OFFSET;
    if(SettingHudScale[playerid][item] < SETTINGHUD_MIN_SCALE) SettingHudScale[playerid][item] = SETTINGHUD_MIN_SCALE;
    if(SettingHudScale[playerid][item] > SETTINGHUD_MAX_SCALE) SettingHudScale[playerid][item] = SETTINGHUD_MAX_SCALE;
    if(SettingHudRot[playerid][item] < -180) SettingHudRot[playerid][item] = -180;
    if(SettingHudRot[playerid][item] > 180) SettingHudRot[playerid][item] = 180;
    return 1;
}

stock SettingHudApplyOne(playerid, item)
{
    if(!IsPlayerConnected(playerid) || item < 0 || item >= SETTINGHUD_COUNT) return 0;

    if(item <= 2 && !HudReady[playerid]) return 1;
    if(item == 3 && !CompassReady[playerid]) return 1;
    if(item == 4 && !SettingHudSpeedoAvailable(playerid)) return 1;

    new browser = HUD_CEF_BROWSER;
    if(item == 3) browser = COMPASS_CEF_BROWSER;
    else if(item == 4) browser = SPEEDO_CEF_BROWSER;
    CEF_EmitEvent(playerid, browser, "settinghud:layout",
        SETTINGHUD_ARG_INT, item,
        SETTINGHUD_ARG_INT, SettingHudX[playerid][item],
        SETTINGHUD_ARG_INT, SettingHudY[playerid][item],
        SETTINGHUD_ARG_INT, SettingHudScale[playerid][item]);
    CEF_EmitEvent(playerid, browser, "settinghud:rot",
        SETTINGHUD_ARG_INT, item,
        SETTINGHUD_ARG_INT, SettingHudRot[playerid][item]);
    return 1;
}

stock SettingHudApplyAll(playerid)
{
    for(new i; i < SETTINGHUD_COUNT; i++) SettingHudApplyOne(playerid, i);
    return 1;
}

stock SettingHudShow(playerid)
{
    if(!IsPlayerConnected(playerid) || !AccountData[playerid][pSpawned]) return 0;
    if(!SettingHudReady[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "UI pengaturan HUD belum siap, coba lagi sebentar.");
    SettingHudOpen[playerid] = true;
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:speedoavailability",
        1, SettingHudSpeedoAvailable(playerid) ? 1 : 0);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:item",
        1, 0, 1, SettingHudX[playerid][0], 1, SettingHudY[playerid][0], 1, SettingHudScale[playerid][0]);
    for(new i = 1; i < SETTINGHUD_COUNT; i++)
        CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:item", 1, i, 1, SettingHudX[playerid][i], 1, SettingHudY[playerid][i], 1, SettingHudScale[playerid][i]);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:mode", 1, HudMode[playerid]);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:speedomode", 1, SpeedoMode[playerid]);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:statsmode", 1, HudStatsMode[playerid]);
    for(new i; i < SETTINGHUD_COUNT; i++)
        CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:rotitem", 1, i, 1, SettingHudRot[playerid][i]);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:mapmode", 1, HudMapMode[playerid]);
    CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:compassmode", 1, CompassMode[playerid]);
    CEF_SetBrowserVisible(playerid, SETTINGHUD_BROWSER, true);
    CEF_FocusBrowser(playerid, SETTINGHUD_BROWSER, true);
    return 1;
}

stock SettingHudHide(playerid)
{
    SettingHudOpen[playerid] = false;
    if(IsPlayerConnected(playerid))
    {
        CEF_FocusBrowser(playerid, SETTINGHUD_BROWSER, false);
        CEF_SetBrowserVisible(playerid, SETTINGHUD_BROWSER, false);
    }
    return 1;
}

public OnSettingHudChange(playerid, browserid, item, x, y, scale)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    if(item < 0 || item >= SETTINGHUD_COUNT) return 0;
    if(item == 4 && !SettingHudSpeedoAvailable(playerid)) return 0;

    SettingHudX[playerid][item] = x;
    SettingHudY[playerid][item] = y;
    SettingHudScale[playerid][item] = scale;
    SettingHudSanitize(playerid, item);
    SettingHudApplyOne(playerid, item);
    return 1;
}

public OnSettingHudSave(playerid, browserid)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER) return 0;
    new query[1024];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `player_hud_settings` (`char_id`,`hud_id`,`pos_x`,`pos_y`,`scale`) VALUES (%d,0,%d,%d,%d),(%d,1,%d,%d,%d),(%d,2,%d,%d,%d),(%d,3,%d,%d,%d),(%d,4,%d,%d,%d),(%d,5,%d,0,100),(%d,6,%d,0,100),(%d,7,%d,0,100),(%d,8,%d,0,100),(%d,9,%d,0,100),(%d,10,%d,0,100),(%d,11,%d,0,100),(%d,12,%d,0,100),(%d,13,%d,0,100),(%d,14,%d,0,100) ON DUPLICATE KEY UPDATE `pos_x`=VALUES(`pos_x`),`pos_y`=VALUES(`pos_y`),`scale`=VALUES(`scale`)",
        AccountData[playerid][pID], SettingHudX[playerid][0], SettingHudY[playerid][0], SettingHudScale[playerid][0],
        AccountData[playerid][pID], SettingHudX[playerid][1], SettingHudY[playerid][1], SettingHudScale[playerid][1],
        AccountData[playerid][pID], SettingHudX[playerid][2], SettingHudY[playerid][2], SettingHudScale[playerid][2],
        AccountData[playerid][pID], SettingHudX[playerid][3], SettingHudY[playerid][3], SettingHudScale[playerid][3],
        AccountData[playerid][pID], SettingHudX[playerid][4], SettingHudY[playerid][4], SettingHudScale[playerid][4],
        AccountData[playerid][pID], HudMode[playerid],
        AccountData[playerid][pID], SpeedoMode[playerid],
        AccountData[playerid][pID], HudMapMode[playerid],
        AccountData[playerid][pID], CompassMode[playerid],
        AccountData[playerid][pID], HudStatsMode[playerid],
        AccountData[playerid][pID], SettingHudRot[playerid][0],
        AccountData[playerid][pID], SettingHudRot[playerid][1],
        AccountData[playerid][pID], SettingHudRot[playerid][2],
        AccountData[playerid][pID], SettingHudRot[playerid][3],
        AccountData[playerid][pID], SettingHudRot[playerid][4]);
    mysql_tquery(g_SQL, query);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pengaturan HUD berhasil disimpan.");
    SettingHudHide(playerid);
    return 1;
}

public OnSettingHudMapMode(playerid, browserid, mode)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    HudSetMapMode(playerid, mode);
    return 1;
}

public OnSettingHudCompassMode(playerid, browserid, mode)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    CompassSetMode(playerid, mode);
    return 1;
}

public OnSettingHudSpeedoMode(playerid, browserid, mode)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    SpeedoSetMode(playerid, mode);
    return 1;
}

public OnSettingHudStatsMode(playerid, browserid, mode)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    HudSetStatsMode(playerid, mode);
    return 1;
}

public OnSettingHudRotChange(playerid, browserid, item, deg)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    if(item < 0 || item >= SETTINGHUD_COUNT) return 0;
    if(item == 4 && !SettingHudSpeedoAvailable(playerid)) return 0;
    if(deg < -180) deg = -180;
    if(deg > 180) deg = 180;
    SettingHudRot[playerid][item] = deg;
    SettingHudApplyOne(playerid, item);
    return 1;
}

public OnSettingHudHbeMode(playerid, browserid, mode)
{
    if(!IsPlayerConnected(playerid) || browserid != SETTINGHUD_BROWSER || !SettingHudOpen[playerid]) return 0;
    HudSetMode(playerid, mode);
    return 1;
}

public OnSettingHudClose(playerid, browserid)
{
    if(browserid != SETTINGHUD_BROWSER) return 0;
    return SettingHudHide(playerid);
}

forward OnSettingHudDataLoaded(playerid, expected_charid);
public OnSettingHudDataLoaded(playerid, expected_charid)
{
    if(!IsPlayerConnected(playerid) || AccountData[playerid][pID] != expected_charid) return 1;

    for(new row, item; row < cache_num_rows(); row++)
    {
        cache_get_value_name_int(row, "hud_id", item);
        if(item == 5)
        {
            new mode;
            cache_get_value_name_int(row, "pos_x", mode);
            HudSetMode(playerid, mode);
            continue;
        }
        if(item == 9)
        {
            new stmode;
            cache_get_value_name_int(row, "pos_x", stmode);
            HudSetStatsMode(playerid, stmode);
            continue;
        }
        if(item == 7)
        {
            new mmode;
            cache_get_value_name_int(row, "pos_x", mmode);
            HudSetMapMode(playerid, mmode);
            continue;
        }
        if(item == 6)
        {
            new smode;
            cache_get_value_name_int(row, "pos_x", smode);
            SpeedoSetMode(playerid, smode);
            continue;
        }
        if(item == 8)
        {
            new cmode;
            cache_get_value_name_int(row, "pos_x", cmode);
            CompassSetMode(playerid, cmode);
            continue;
        }
        if(item >= 10 && item <= 14)
        {
            new rot;
            cache_get_value_name_int(row, "pos_x", rot);
            SettingHudRot[playerid][item - 10] = rot;
            continue;
        }
        if(item < 0 || item >= SETTINGHUD_COUNT) continue;
        cache_get_value_name_int(row, "pos_x", SettingHudX[playerid][item]);
        cache_get_value_name_int(row, "pos_y", SettingHudY[playerid][item]);
        cache_get_value_name_int(row, "scale", SettingHudScale[playerid][item]);

        SettingHudSanitize(playerid, item);
    }
    SettingHudApplyAll(playerid);
    if(SettingHudOpen[playerid])
    {
        CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:speedoavailability",
            1, SettingHudSpeedoAvailable(playerid) ? 1 : 0);
        for(new i; i < SETTINGHUD_COUNT; i++)
            CEF_EmitEvent(playerid, SETTINGHUD_BROWSER, "settinghud:item", 1, i, 1, SettingHudX[playerid][i], 1, SettingHudY[playerid][i], 1, SettingHudScale[playerid][i]);
    }
    return 1;
}

stock SettingHudLoad(playerid)
{
    if(!IsPlayerConnected(playerid) || AccountData[playerid][pID] <= 0) return 0;
    SettingHudDefaults(playerid);
    new query[128];
    mysql_format(g_SQL, query, sizeof(query), "SELECT `hud_id`,`pos_x`,`pos_y`,`scale` FROM `player_hud_settings` WHERE `char_id`=%d", AccountData[playerid][pID]);
    mysql_tquery(g_SQL, query, "OnSettingHudDataLoaded", "ii", playerid, AccountData[playerid][pID]);
    return 1;
}

hook OnPlayerConnect(playerid)
{
    SettingHudReady[playerid] = false;
    SettingHudOpen[playerid] = false;
    SettingHudDefaults(playerid);
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    SettingHudReady[playerid] = false;
    SettingHudOpen[playerid] = false;
    return 1;
}

YCMD:settinghud(playerid, params[], help)
{
    #pragma unused params, help
    if(!AccountData[playerid][pSpawned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus spawn!");
    return SettingHudShow(playerid);
}
