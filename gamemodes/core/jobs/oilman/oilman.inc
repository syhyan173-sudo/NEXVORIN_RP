#include <YSI_Coding/y_hooks>

IsPlayerInTakeOilArea(playerid)
{
    for(new x; x < sizeof(__g_OilTakePos); x++)
    {
        if(IsPlayerInDynamicArea(playerid, Oilman_TakeOilArea[x]))
        {
            return 1;
        }
    }
    return 0;
}

IsPlayerInMixingOilArea(playerid)
{
    for(new x; x < sizeof(__g_OilMixingPos); x++)
    {
        if(IsPlayerInDynamicArea(playerid, Oilman_MixingOilArea[x]))
        {
            return 1;
        }
    }
    return 0;
}

CheckOilmanTimer(playerid)
{
    if(pTakingOilTimer[playerid]) return 1;
    else if(pRefiningOilTimer[playerid]) return 1;
    else if(pMixingOilTimer[playerid]) return 1;

    return 0;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {

        for(new x; x < sizeof(__g_OilTakePos); x++)
        {
            if(IsPlayerInDynamicArea(playerid, Oilman_TakeOilArea[x]))
            {
                if(AccountData[playerid][pJob] != JOB_OILMAN) return 1;
                if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

                new Float:countingtotalweight;
                countingtotalweight = GetTotalWeightFloat(playerid) + float(2 * GetItemWeight("Minyak Bumi"))/1000;
                if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda telah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                pTakingOilTimer[playerid] = true;
                PB_SetLabel(playerid, "MENGAMBIL");
                ShowProgressBar(playerid);

                ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }

        if(IsPlayerInDynamicArea(playerid, Oilman_RefinedArea))
        {
            if(AccountData[playerid][pJob] != JOB_OILMAN) return 1;
            if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
            if(Inventory_Count(playerid, "Minyak Bumi") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Minyak Bumi! (Min: 5)");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

            new Float:countingtotalweight;
            countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Minyak Saringan"))/1000;
            if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pRefiningOilTimer[playerid] = true;
            PB_SetLabel(playerid, "MENYARING");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }

        for(new x; x < sizeof(__g_OilMixingPos); x++)
        {
            if(IsPlayerInDynamicArea(playerid, Oilman_MixingOilArea[x]))
            {
                if(AccountData[playerid][pJob] != JOB_OILMAN) return 1;
                if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
                if(Inventory_Count(playerid, "Minyak Saringan") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki cukup Minyak Saringan! (Min: 5)");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(GetTotalWeightFloat(playerid) > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                pMixingOilTimer[playerid] = true;
                PB_SetLabel(playerid, "MENGOLAH");
                ShowProgressBar(playerid);

                ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }
        
    }
    return 1;
}