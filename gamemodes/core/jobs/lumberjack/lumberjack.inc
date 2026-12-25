#include <YSI_Coding/y_hooks>

enum E_LUMBERJACKSTUFF
{
    STREAMER_TAG_AREA:LumberGetWoodArea[sizeof(__g_TreePos)],
    STREAMER_TAG_3D_TEXT_LABEL:LumberTreeLabel[sizeof(__g_TreePos)],
    STREAMER_TAG_OBJECT:TreeObjects[sizeof(__g_TreePos)],
    LumberWoodCountdown[sizeof(__g_TreePos)]
};
new PlayerLumberjackVars[MAX_PLAYERS][E_LUMBERJACKSTUFF];

IsPlayerInTreePos(playerid)
{
    for(new x; x < sizeof(__g_TreePos); x++)
    {
        if(IsPlayerInDynamicArea(playerid, PlayerLumberjackVars[playerid][LumberGetWoodArea][x]))
        {
            return true;
        }
    }
    return false;
}

IsPlayerInCutLog(playerid)
{
    for(new x; x < sizeof(__g_CutLog); x++)
    {
        if(IsPlayerInDynamicArea(playerid, LumberCutLogArea[x]))
        {
            return true;
        }
    }
    return false;
}

IsPlayerInPackLog(playerid)
{
    for(new x; x < sizeof(__g_PackLog); x++)
    {
        if(IsPlayerInDynamicArea(playerid, LumberPackArea[x]))
        {
            return true;
        }
    }
    return false;
}

CheckLumberjackTimer(playerid)
{
    if(pTakeWoodTimer[playerid]) return 1;
    else if(pCutWoodTimer[playerid]) return 1;
    else if(pGetBoardTimer[playerid]) return 1;

    return 0;
}

ptask UpdateWoodCountdown[1000](playerid) 
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    for(new t; t < 11; t++)
    {
        if(PlayerLumberjackVars[playerid][LumberWoodCountdown][t] > 0)
        {
            PlayerLumberjackVars[playerid][LumberWoodCountdown][t]--;

            if(IsValidDynamic3DTextLabel(PlayerLumberjackVars[playerid][LumberTreeLabel][t]))
            {
                UpdateDynamic3DTextLabelText(PlayerLumberjackVars[playerid][LumberTreeLabel][t], -1, sprintf(""GREEN"[ALT]"WHITE" Potong Kayu"));
            }

            if(PlayerLumberjackVars[playerid][LumberWoodCountdown][t] <= 0)
            {
                PlayerLumberjackVars[playerid][LumberWoodCountdown][t] = 0;

                if(IsValidDynamic3DTextLabel(PlayerLumberjackVars[playerid][LumberTreeLabel][t]))
                {
                    UpdateDynamic3DTextLabelText(PlayerLumberjackVars[playerid][LumberTreeLabel][t], -1, sprintf(""GREEN"[ALT]"WHITE" Potong Kayu"));
                }

                if(DestroyDynamicArea(PlayerLumberjackVars[playerid][LumberGetWoodArea][t]))
                    PlayerLumberjackVars[playerid][LumberGetWoodArea][t] = STREAMER_TAG_AREA: INVALID_STREAMER_ID;
                
                PlayerLumberjackVars[playerid][LumberGetWoodArea][t] = CreateDynamicSphere(__g_TreePos[t][0], __g_TreePos[t][1], __g_TreePos[t][2], 3.0, 0, 0, playerid);
            }
        }
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        for(new x; x < sizeof(__g_TreePos); x++)
        {
            if(IsPlayerInDynamicArea(playerid, PlayerLumberjackVars[playerid][LumberGetWoodArea][x]))
            {
                if(AccountData[playerid][pJob] != JOB_LUMBERJACK) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Tukang Kayu!");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(PlayerLumberjackVars[playerid][LumberWoodCountdown][x] > 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Kayu ini sedang cooldown!");

                new Float:countingtotalweight;
                countingtotalweight = GetTotalWeightFloat(playerid) + float(2 * GetItemWeight("Kayu"))/1000;
                if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                AccountData[playerid][pInTree] = x;
                pTakeWoodTimer[playerid] = true;
                PB_SetLabel(playerid, "MENGAMBIL KAYU");
                ShowProgressBar(playerid);

                SetPlayerAttachedObject(playerid, 9, 341, 6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.000000, 1.000000, 1.000000);
                ApplyAnimation(playerid, "CHAINSAW", "WEAPON_csaw", 1.33, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }

        if(IsPlayerInCutLog(playerid))
        {
            if(AccountData[playerid][pJob] != JOB_LUMBERJACK) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Tukang Kayu!");
            if(Inventory_Count(playerid, "Kayu") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kayu anda tidak cukup! (Min: 5)");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

            new Float:countingtotalweight;
            countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Kayu Potong"))/1000;
            if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pCutWoodTimer[playerid] = true;
            PB_SetLabel(playerid, "MEMOTONG KAYU");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }
    
        if(IsPlayerInPackLog(playerid))
        {
            if(AccountData[playerid][pJob] != JOB_LUMBERJACK) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Tukang Kayu!");
            if(Inventory_Count(playerid, "Kayu Potong") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kayu Potong anda tidak cukup! (Min: 5)");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
            
            new Float:countingtotalweight;
            countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Papan"))/1000;
            if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pGetBoardTimer[playerid] = true;
            PB_SetLabel(playerid, "MEMBUAT PAPAN");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }
    }
    return 1;
}