

#if defined _UI_NEWBIE_INC
    #endinput
#endif
#define _UI_NEWBIE_INC

#include "core/cef/cef_api"

#define NEWBIE_UI_ENABLED    1

#define NEWBIE_START_SEC     86400
#define NEWBIE_SAVE_TICKS    60
#define NEWBIE_WARN_TICKS    5

new bool:NewbieCefOk[MAX_PLAYERS],
    bool:NewbieBrowser[MAX_PLAYERS],
    bool:NewbieReady[MAX_PLAYERS],
    bool:NewbieShown[MAX_PLAYERS],
    bool:NewbiePending[MAX_PLAYERS],
    NewbieTicks[MAX_PLAYERS],
    NewbieFistWarn[MAX_PLAYERS];

forward OnNewbieReady(playerid, browserid);


stock NewbieIsActive(playerid)
{
    return AccountData[playerid][pNewbieLeft] > 0;
}

stock NewbieSaveDB(playerid)
{
    if(!AccountData[playerid][IsLoggedIn]) return 0;

    new query[128];

    mysql_format(
        g_SQL,
        query,
        sizeof(query),
        "UPDATE `player_characters` SET `Char_NewbieLeft` = %d WHERE `pID` = %d",
        AccountData[playerid][pNewbieLeft],
        AccountData[playerid][pID]
    );

    mysql_pquery(g_SQL, query);
    return 1;
}

stock NewbieSetLeft(playerid, sec)
{
    AccountData[playerid][pNewbieLeft] = (sec < 0) ? 0 : sec;

    NewbieSaveDB(playerid);
    return 1;
}


stock NewbieEnsureBrowser(playerid)
{
    #if NEWBIE_UI_ENABLED

        if(!NewbieCefOk[playerid]) return 0;
        if(NewbieBrowser[playerid]) return 1;

        NewbieBrowser[playerid] = true;

        CEF_CreateBrowser(playerid, NEWBIE_CEF_BROWSER, CEF_URL_NEWBIE, false, true);
        CEF_SetBrowserVisible(playerid, NEWBIE_CEF_BROWSER, false);

        return 1;

    #else

        #pragma unused playerid
        return 0;

    #endif
}


stock NewbieEmitState(playerid)
{
    if(!NewbieBrowser[playerid] || !NewbieReady[playerid]) return 0;

    CEF_EmitEvent(
        playerid,
        NEWBIE_CEF_BROWSER,
        "newbie:state",
        1,
        AccountData[playerid][pNewbieLeft]
    );

    return 1;
}

NewbieSyncSpeedo(playerid)
{
    if(!NewbieBrowser[playerid] || !NewbieReady[playerid]) return 0;

    CEF_EmitEvent(
        playerid,
        NEWBIE_CEF_BROWSER,
        "newbie:speedo",
        1,
        SpeedoWanted[playerid] ? 1 : 0
    );

    return 1;
}

stock ShowNewbieUI(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
        return 0;

    if(!NewbieIsActive(playerid))
    {
        HideNewbieUI(playerid);
        return 0;
    }

    if(!NewbieReady[playerid])
    {
        NewbiePending[playerid] = true;
        NewbieEnsureBrowser(playerid);
        return 1;
    }

    NewbiePending[playerid] = false;

    if(!NewbieShown[playerid])
    {
        CEF_FocusBrowser(playerid, NEWBIE_CEF_BROWSER, false);
    }

    CEF_SetBrowserVisible(playerid, NEWBIE_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, NEWBIE_CEF_BROWSER, false);
    CEF_EmitEvent(playerid, NEWBIE_CEF_BROWSER, "newbie:show");

    NewbieShown[playerid] = true;

    NewbieSyncSpeedo(playerid);
    NewbieEmitState(playerid);
    return 1;
}

stock HideNewbieUI(playerid)
{
    NewbiePending[playerid] = false;

    if(!NewbieShown[playerid]) return 1;

    NewbieShown[playerid] = false;

    if(NewbieBrowser[playerid] && NewbieReady[playerid])
    {
        CEF_EmitEvent(playerid, NEWBIE_CEF_BROWSER, "newbie:hide");
        CEF_SetBrowserVisible(playerid, NEWBIE_CEF_BROWSER, false);
    }

    return 1;
}


CreateNewbieUI()
{
    #if NEWBIE_UI_ENABLED

        CEF_AddResource(CEF_RESOURCE_NEWBIE);
        CEF_RegisterEvent("newbie:ready", "OnNewbieReady");

        return 1;

    #else

        return 0;

    #endif
}

stock NewbieOnCefInitialize(playerid, success)
{
    NewbieCefOk[playerid] = (success != 0);
    NewbieBrowser[playerid] = false;
    NewbieReady[playerid] = false;
    NewbieShown[playerid] = false;
    NewbiePending[playerid] = false;

    return 1;
}

stock NewbieOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, NEWBIE_CEF_BROWSER, false);
    return 1;
}

public OnNewbieReady(playerid, browserid)
{
    if(!IsPlayerConnected(playerid) || browserid != NEWBIE_CEF_BROWSER)
        return 0;

    NewbieReady[playerid] = true;

    if(NewbiePending[playerid] && AccountData[playerid][pSpawned])
    {
        ShowNewbieUI(playerid);
    }

    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason

    NewbieCefOk[playerid] = false;
    NewbieBrowser[playerid] = false;
    NewbieReady[playerid] = false;
    NewbieShown[playerid] = false;
    NewbiePending[playerid] = false;
    NewbieTicks[playerid] = 0;
    NewbieFistWarn[playerid] = 0;
    return 1;
}


ptask NewbieTimer[1000](playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(!IsPlayerConnected(playerid)) return 1;
    if(!AccountData[playerid][IsLoggedIn]) return 1;
    if(!AccountData[playerid][pSpawned]) return 1;

    if(!NewbieIsActive(playerid))
    {
        HideNewbieUI(playerid);
        return 1;
    }

    NewbieTicks[playerid]++;

    if(_:GetPlayerWeapon(playerid) != 0)
    {
        ResetPlayerWeapons(playerid);

        if(NewbieTicks[playerid] % NEWBIE_WARN_TICKS == 0)
        {
            ShowTDN(
                playerid,
                NOTIFICATION_ERROR,
                "Warga baru tidak boleh menggunakan senjata atau benda tajam!"
            );
        }
    }

    // Hitung mundur.
    AccountData[playerid][pNewbieLeft]--;

    if(!NewbieIsActive(playerid))
    {
        NewbieSaveDB(playerid);
        HideNewbieUI(playerid);

        SendClientMessageEx(
            playerid,
            Y_SERVER,
            "(Server) "WHITE"Masa warga baru kamu sudah selesai. Selamat bergabung sepenuhnya di Nexvorin Roleplay!"
        );

        return 1;
    }

    if(NewbieTicks[playerid] % NEWBIE_SAVE_TICKS == 0)
    {
        NewbieSaveDB(playerid);
    }

    if(NewbieShown[playerid])
    {
        NewbieEmitState(playerid);
    }

    return 1;
}


stock NewbieOnKeyState(playerid, KEY:newkeys)
{
    if(!NewbieIsActive(playerid)) return 0;
    if(!(newkeys & KEY_FIRE)) return 0;

    if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 0;

    if(_:GetPlayerWeapon(playerid) != 0) return 0;

    ClearAnimations(playerid);

    if(GetTickCount() - NewbieFistWarn[playerid] > 3000)
    {
        NewbieFistWarn[playerid] = GetTickCount();

        ShowTDN(
            playerid,
            NOTIFICATION_ERROR,
            "Warga baru tidak boleh melakukan pukulan!"
        );
    }

    return 1;
}


hook OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    #pragma unused bodypart

    if(issuerid == INVALID_PLAYER_ID || !IsPlayerConnected(issuerid)) return 1;
    if(issuerid == playerid) return 1;
    if(!NewbieIsActive(issuerid)) return 1;

    if(_:weaponid < 0 || _:weaponid > 45) return 1;
    if(amount <= 0.0) return 1;

    new Float:hp;
    GetPlayerHealth(playerid, hp);

    hp += amount;
    if(hp > 100.0) hp = 100.0;

    SetPlayerHealthEx(playerid, hp);

    if(GetTickCount() - NewbieFistWarn[issuerid] > 3000)
    {
        NewbieFistWarn[issuerid] = GetTickCount();

        ShowTDN(
            issuerid,
            NOTIFICATION_ERROR,
            "Warga baru tidak boleh menyerang pemain lain!"
        );
    }

    return 1;
}
