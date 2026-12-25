#include <YSI_Coding/y_hooks>

new Float:__g_FishingLoc[][3] =
{
    {403.8386,-2088.7981,7.9359},
    {398.7301,-2088.7908,7.9359},
    {396.1581,-2088.7903,7.9359},
    {391.0529,-2088.7981,7.9359},
    {383.4729,-2088.7910,7.9359},
    {374.9562,-2088.7976,7.9359},
    {369.8450,-2088.7976,7.9359},
    {367.2522,-2088.7920,7.9359},
    {362.1185,-2088.7979,7.9359},
    {354.5533,-2088.7915,7.9359},
    {349.9594,-2072.5090,7.9359},
    {349.9337,-2067.2839,7.9359},
    {349.9271,-2064.7588,7.9359},
    {349.9040,-2059.6938,7.9359},
    {349.8698,-2052.0752,7.9359}
};

enum
{
    BUTTON_NONE,
    BUTTON_ALT,
    BUTTON_F,
    BUTTON_H,
    BUTTON_Y,
    BUTTON_N
}

new bool:IsPlayerFishing[MAX_PLAYERS],
    FishingButton[MAX_PLAYERS];

IsPlayerInFishingArea(playerid)
{
    for(new x; x < sizeof(__g_FishingLoc); x++)
    {
        if(IsPlayerInRangeOfPoint(playerid, 3.0, __g_FishingLoc[x][0], __g_FishingLoc[x][1], __g_FishingLoc[x][2]) && GetPlayerVirtualWorld(playerid) == 0 && GetPlayerInterior(playerid) == 0)
        {
            return 1;
        }
    }
    return 0;
}

forward FishingFunc(playerid);
public FishingFunc(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
    if(!PlayerHasItem(playerid, "Pancingan"))
    {
        PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
        IsPlayerFishing[playerid] = false;
        ClearAnimations(playerid, SYNC_ALL);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        RemovePlayerAttachedObject(playerid, 9);

        FishingButton[playerid] = BUTTON_NONE;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Pancingan!");
    }

    if(!IsPlayerInFishingArea(playerid))
    {
        PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
        IsPlayerFishing[playerid] = false;
        ClearAnimations(playerid, SYNC_ALL);
        StopLoopingAnim(playerid);
        SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
        RemovePlayerAttachedObject(playerid, 9);

        FishingButton[playerid] = BUTTON_NONE;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di Fishing Point/Fishing Area!");
    }

    new randbutton = RandomEx(1, 53);
    switch(randbutton)
    {
        case 1.. 9: //BUTTON_ALT
        {
            FishingButton[playerid] = BUTTON_ALT;
            SendClientMessage(playerid, -1, "[i] Umpan anda bergerak, gunakan "YELLOW"'ALT' "WHITE"untuk strike!");
        }
        case 10.. 20: //BUTTON_F
        {
            FishingButton[playerid] = BUTTON_F;
            SendClientMessage(playerid, -1, "[i] Umpan anda bergerak, gunakan "YELLOW"'F' "WHITE"untuk strike!");
        }
        case 21.. 31: //BUTTON_H
        {
            FishingButton[playerid] = BUTTON_H;
            SendClientMessage(playerid, -1, "[i] Umpan anda bergerak, gunakan "YELLOW"'H' "WHITE"untuk strike!");
        }
        case 32.. 42: //BUTTON_Y
        {
            FishingButton[playerid] = BUTTON_Y;
            SendClientMessage(playerid, -1, "[i] Umpan anda bergerak, gunakan "YELLOW"'Y' "WHITE"untuk strike!");
        }
        case 43.. 53: //BUTTON_N
        {
            FishingButton[playerid] = BUTTON_N;
            SendClientMessage(playerid, -1, "[i] Umpan anda bergerak, gunakan "YELLOW"'N' "WHITE"untuk strike!");
        }
    }
    return 1;
}

hook OnGameModeInit()
{
    for(new x; x < sizeof(__g_FishingLoc); x++)
    {
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"Mancing", Y_GREEN, __g_FishingLoc[x][0], __g_FishingLoc[x][1], __g_FishingLoc[x][2], 2.5, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 2.5, -1, 0);
    }

    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"Jual Penyu", Y_RED, 2161.5310,-103.1758,2.7500, 2.5, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 2.5, -1, 0);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"Jual Hiu", Y_RED, -489.2872,613.1413,1.7813, 2.5, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 2.5, -1, 0);
    return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(FishingButton[playerid] == BUTTON_NONE)
    {
        if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            if(IsPlayerInRangeOfPoint(playerid, 3.5, 2161.5310,-103.1758,2.7500))
            {
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(Iter_Count(LSPDDuty) < 4 || Iter_Count(LSFDDuty) < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sabhara On Duty: 4~n~EMS On Duty: 2");
                if(!PlayerHasItem(playerid, "Penyu")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Penyu untuk dijual!");

                AccountData[playerid][pActivityTime] = 1;
                AccountData[playerid][pCountingValue] = Inventory_Count(playerid, "Penyu") + 1;
                pSellingTurtleTimer[playerid] = true;
                PB_SetLabel(playerid, "JUAL PENYU");
                ShowProgressBar(playerid);

                SendTeamMessage(FACTION_LSPD, 0xff4b4bff, "> Telah terjadi penjualan penyu <");

                ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }

            if(IsPlayerInRangeOfPoint(playerid, 3.5, -489.2872,613.1413,1.7813))
            {
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(Iter_Count(LSPDDuty) < 4 || Iter_Count(LSFDDuty) < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sabhara On Duty: 4~n~EMS On Duty: 2");
                if(!PlayerHasItem(playerid, "Hiu")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Hiu untuk dijual!");

                AccountData[playerid][pActivityTime] = 1;
                AccountData[playerid][pCountingValue] = Inventory_Count(playerid, "Hiu") + 1;
                pSellingSharkTimer[playerid] = true;
                PB_SetLabel(playerid, "JUAL HIU");
                ShowProgressBar(playerid);

                SendTeamMessage(FACTION_LSPD, 0xff4b4bff, "> Telah terjadi penjualan hiu <");

                ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }

            if(IsPlayerInFishingArea(playerid))
            {
                if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

                if(!PlayerHasItem(playerid, "Pancingan"))
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki pancingan!");

                if(!PlayerHasItem(playerid, "Umpan"))
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki umpan!");

                if(IsPlayerFishing[playerid])
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang memancing!");

                if(AccountData[playerid][pKnockdown])
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak bisa melakukannya saat ini!");

                new randfishtime = RandomEx(20000, 35000);
                new randevent = Random(101);

                Inventory_Remove(playerid, "Umpan");
                switch(randevent)
                {
                    case 0.. 95: //fishing berhasil
                    {
                        SetTimerEx("FishingFunc", randfishtime, false, "i", playerid);
                        IsPlayerFishing[playerid] = true;
                        ApplyAnimation(playerid, "SWORD", "sword_block", 4.1, false, true, true, true, 1, SYNC_ALL);
                        SetPlayerAttachedObject(playerid, 9, 18632, 6, 0.00000, 0.00000, 0.00000, 0.00000, 180.00000, 90.00000, 1, 1, 1);
                        SendClientMessage(playerid, -1, "[i] Anda mulai memancing.");
                    }

                    case 96.. 101: //pancingan kecebur
                    {
                        Inventory_Remove(playerid, "Pancingan");
                        SendClientMessage(playerid, -1, "[i] Saat anda ingin melemparkan umpan, pancingan anda ikut terlempar ke air.");
                    }
                }
            }
        }
    }

    if(FishingButton[playerid] == BUTTON_ALT)
    {
        if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) //nanda
        {
            new randresult = Random(115);

            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);

            FishingButton[playerid] = BUTTON_NONE;
            switch(randresult)
            {
                case 0.. 4: //sempak nenek
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"sempak nenek-nenek.");
                }
                case 5.. 9: //kondom bocor
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"kondom bocor.");
                }
                case 10.. 100: //ikan
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Ikan", "Received 1x", 19630, 5);
                    Inventory_Add(playerid, "Ikan", 19630);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Ikan.");
                }
                case 101.. 109: //Penyu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Penyu", "Received 1x", 1609, 5);
                    Inventory_Add(playerid, "Penyu", 1609);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Penyu.");
                }
                case 110.. 114: //hiu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Hiu", "Received 1x", 1608, 5);
                    Inventory_Add(playerid, "Hiu", 1608);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Hiu.");
                }
            }
        }
        else if(newkeys != KEY_WALK) //nanda
        {
            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);
            FishingButton[playerid] = BUTTON_NONE;
            SendClientMessage(playerid, X11_YELLOW, "[i] Anda salah menekan tombol, ikan anda lepas!");
        }
    }
    if(FishingButton[playerid] == BUTTON_F)
    {
        if(newkeys & KEY_SECONDARY_ATTACK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            new randresult = Random(115);

            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);

            FishingButton[playerid] = BUTTON_NONE;
            switch(randresult)
            {
                case 0.. 4: //sempak nenek
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"sempak nenek-nenek.");
                }
                case 5.. 9: //kondom bocor
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"kondom bocor.");
                }
                case 10.. 100: //ikan
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Ikan", "Received 1x", 19630, 5);
                    Inventory_Add(playerid, "Ikan", 19630);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Ikan.");
                }
                case 101.. 109: //Penyu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Penyu", "Received 1x", 1609, 5);
                    Inventory_Add(playerid, "Penyu", 1609);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Penyu.");
                }
                case 110.. 114: //hiu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Hiu", "Received 1x", 1608, 5);
                    Inventory_Add(playerid, "Hiu", 1608);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Hiu.");
                }
            }
        }
        else if(newkeys != KEY_SECONDARY_ATTACK)
        {
            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);
            FishingButton[playerid] = BUTTON_NONE;
            SendClientMessage(playerid, X11_YELLOW, "[i] Anda salah menekan tombol, ikan anda lepas!");
        }
    }
    if(FishingButton[playerid] == BUTTON_H)
    {
        if(newkeys & KEY_CTRL_BACK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            new randresult = Random(115);

            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);

            FishingButton[playerid] = BUTTON_NONE;
            switch(randresult)
            {
                case 0.. 4: //sempak nenek
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"sempak nenek-nenek.");
                }
                case 5.. 9: //kondom bocor
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"kondom bocor.");
                }
                case 10.. 100: //ikan
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Ikan", "Received 1x", 19630, 5);
                    Inventory_Add(playerid, "Ikan", 19630);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Ikan.");
                }
                case 101.. 109: //Penyu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Penyu", "Received 1x", 1609, 5);
                    Inventory_Add(playerid, "Penyu", 1609);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Penyu.");
                }
                case 110.. 114: //hiu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Hiu", "Received 1x", 1608, 5);
                    Inventory_Add(playerid, "Hiu", 1608);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Hiu.");
                }
            }
        }
        else if(newkeys != KEY_CTRL_BACK)
        {
            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);
            FishingButton[playerid] = BUTTON_NONE;
            SendClientMessage(playerid, X11_YELLOW, "[i] Anda salah menekan tombol, ikan anda lepas!");
        }
    }
    if(FishingButton[playerid] == BUTTON_Y)
    {
        if(newkeys & KEY_YES && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            new randresult = Random(115);

            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);

            FishingButton[playerid] = BUTTON_NONE;
            switch(randresult)
            {
                case 0.. 4: //sempak nenek
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"sempak nenek-nenek.");
                }
                case 5.. 9: //kondom bocor
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"kondom bocor.");
                }
                case 10.. 100: //ikan
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Ikan", "Received 1x", 19630, 5);
                    Inventory_Add(playerid, "Ikan", 19630);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Ikan.");
                }
                case 101.. 109: //Penyu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Penyu", "Received 1x", 1609, 5);
                    Inventory_Add(playerid, "Penyu", 1609);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Penyu.");
                }
                case 110.. 114: //hiu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Hiu", "Received 1x", 1608, 5);
                    Inventory_Add(playerid, "Hiu", 1608);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Hiu.");
                }
            }
        }
        else if(newkeys != KEY_YES)
        {
            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);
            FishingButton[playerid] = BUTTON_NONE;
            SendClientMessage(playerid, X11_YELLOW, "[i] Anda salah menekan tombol, ikan anda lepas!");
        }
    }
    if(FishingButton[playerid] == BUTTON_N)
    {
        if(newkeys & KEY_NO && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            new randresult = Random(115);

            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);

            FishingButton[playerid] = BUTTON_NONE;
            switch(randresult)
            {
                case 0.. 4: //sempak nenek
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"sempak nenek-nenek.");
                }
                case 5.. 9: //kondom bocor
                {
                    SendClientMessage(playerid, -1, "[i] Zonk, anda mendapatkan "AQUAMARINE"kondom bocor.");
                }
                case 10.. 100: //ikan
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Ikan", "Received 1x", 19630, 5);
                    Inventory_Add(playerid, "Ikan", 19630);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Ikan.");
                }
                case 101.. 109: //Penyu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Penyu", "Received 1x", 1609, 5);
                    Inventory_Add(playerid, "Penyu", 1609);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Penyu.");
                }
                case 110.. 114: //hiu
                {
                    AccountData[playerid][pStress] -= 5;
                    
                    ShowItemBox(playerid, "Hiu", "Received 1x", 1608, 5);
                    Inventory_Add(playerid, "Hiu", 1608);
                    SendClientMessage(playerid, -1, "[i] Anda mendapatkan seekor "AQUAMARINE"Hiu.");
                }
            }
        }
        else if(newkeys != KEY_NO)
        {
            IsPlayerFishing[playerid] = false;
            ClearAnimations(playerid, SYNC_ALL);
            StopLoopingAnim(playerid);
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
            RemovePlayerAttachedObject(playerid, 9);
            FishingButton[playerid] = BUTTON_NONE;
            SendClientMessage(playerid, X11_YELLOW, "[i] Anda salah menekan tombol, ikan anda lepas!");
        }
    }
    return 1;
}

// enum
//     AREA_TYPE_OCEAN,
//     AREA_TYPE_OCEAN_BOAT,
//     AREA_TYPE_LAKE,
//     AREA_TYPE_RIVER

// enum
//     AREA_DENSITY_LOW,
//     AREA_DENSITY_MEDIUM,
//     AREA_DENSITY_HIGH

// enum _e_fishareadata
//     Float:Pos[3],
//     Type,
//     Density


// enum e_PFishDetails
//     Weight,
//     Type

// enum
//     BUTTON_NONE,
//     BUTTON_ALT,
//     BUTTON_F,
//     BUTTON_H,
//     BUTTON_Y,
//     BUTTON_N


//         case AREA_TYPE_OCEAN, AREA_TYPE_OCEAN_BOAT:
//         case AREA_TYPE_LAKE:
//         case AREA_TYPE_RIVER:


//         case 1.. 9: //BUTTON_ALT
//         case 10.. 20: //BUTTON_F
//         case 21.. 31: //BUTTON_H
//         case 32.. 42: //BUTTON_Y
//         case 43.. 53: //BUTTON_N


//                 case 0.. 4: //sempak nenek
//                 case 5.. 9: //kondom bocor
//                 case 10.. 110: //ikan


//                 case 0.. 4: //sempak nenek
//                 case 5.. 9: //kondom bocor
//                 case 10.. 110: //ikan


//                 case 0.. 4: //sempak nenek
//                 case 5.. 9: //kondom bocor
//                 case 10.. 110: //ikan


//                 case 0.. 4: //sempak nenek
//                 case 5.. 9: //kondom bocor
//                 case 10.. 110: //ikan


//                 case 0.. 4: //sempak nenek
//                 case 5.. 9: //kondom bocor
//                 case 10.. 110: //ikan


//         case AREA_TYPE_OCEAN:
//         case AREA_TYPE_OCEAN_BOAT.. AREA_TYPE_RIVER:
//                 case AREA_DENSITY_LOW:
//                 case AREA_DENSITY_MEDIUM:
//                 case AREA_DENSITY_HIGH:

//         case 2:
//         case 3:
//         case 4:
//         case 5:


