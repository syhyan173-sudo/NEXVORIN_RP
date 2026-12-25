#include <YSI_Coding/y_hooks>

CheckMinerTimer(playerid)
{
    if(pTakingStoneTimer[playerid]) return 1;
    if(pWashingStoneTimer[playerid]) return 1;
    if(pSmeltingStoneTimer[playerid]) return 1;
    return 0;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(AccountData[playerid][pJob] == JOB_MINER && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        for(new x; x < sizeof(__g_MinerTakeStone); x++)
        {
            if(areaid == Miner_TakeStoneArea[x])
            {
                ShowNotifBox(playerid, "untuk ambil Batu", "ALT");
            }
        }
        if(areaid == Miner_WashStoneArea)
        {
            ShowNotifBox(playerid, "untuk cuci Batu", "ALT");
        }
        if(areaid == Miner_SmeltStoneArea)
        {
            ShowNotifBox(playerid, "untuk lebur Batu", "ALT");
        }
    }
    return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    for(new x; x < sizeof(__g_MinerTakeStone); x++)
    {
        if(areaid == Miner_TakeStoneArea[x])
        {
            PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
            HideNotifBox(playerid);
        }
    }
    if(areaid == Miner_WashStoneArea)
    {
        PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
        HideNotifBox(playerid);
    }
    if(areaid == Miner_SmeltStoneArea)
    {
        PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
        HideNotifBox(playerid);
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        for(new x; x < sizeof(__g_MinerTakeStone); x++)
        {
            if(IsPlayerInDynamicArea(playerid, Miner_TakeStoneArea[x]))
            {
                if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penambang!");
                if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

                new Float:countingtotalweight;
                countingtotalweight = GetTotalWeightFloat(playerid) + float(2 * GetItemWeight("Batu"))/1000;
                if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda telah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                pTakingStoneTimer[playerid] = true;
                PB_SetLabel(playerid, "MENAMBANG");
                ShowProgressBar(playerid);

                SetPlayerAttachedObject(playerid, 9, 19631, 6, 0.071000, 0.082999, 0.017000, -9.800041, 107.400207, 2.799999, 1.000000, 1.000000, 1.000000);
                ApplyAnimation(playerid, "BASEBALL", "Bat_4", 4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }

        if(IsPlayerInDynamicArea(playerid, Miner_WashStoneArea))
        {
            if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penambang!");
            if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
            if(Inventory_Count(playerid, "Batu") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Batu! (Min: 5)");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

            new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Batu Cucian"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pWashingStoneTimer[playerid] = true;
            PB_SetLabel(playerid, "MENCUCI BATU");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }

        if(IsPlayerInDynamicArea(playerid, Miner_SmeltStoneArea))
        {
            if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penambang!");
            if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
            if(Inventory_Count(playerid, "Batu Cucian") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Batu Cucian! (Min: 2)");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
            if(GetTotalWeightFloat(playerid) > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pSmeltingStoneTimer[playerid] = true;
            PB_SetLabel(playerid, "MELEBUR BATU");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }
    }
    return 1;
}