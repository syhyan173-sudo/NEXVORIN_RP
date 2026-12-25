#include <YSI_Coding/y_hooks>

CheckTailorTimer(playerid)
{
    if(pTakingWoolTimer[playerid]) return 1;
    else if(pMakingFabricTimer[playerid]) return 1;
    else if(pClothingTimer[playerid]) return 1;
    return 0;
}

IsPlayerInFabricArea(playerid)
{
    for(new x; x < sizeof(__g_MakeFabric); x++)
    {
        if(IsPlayerInDynamicArea(playerid, PenjahitFabricArea[x]))
        {
            return true;
        }
    }
    return false;
}

IsPlayerInClothingArea(playerid)
{
    for(new x; x < sizeof(__g_MakeClothes); x++)
    {
        if(IsPlayerInDynamicArea(playerid, PenjahitJahitArea[x]))
        {
            return true;
        }
    }
    return false;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
        if(areaid == Penjahit_TakeWoolArea)
        {
            ShowNotifBox(playerid, "untuk ambil Wool", "ALT");
        }

        for(new x; x < sizeof(__g_MakeFabric); x++)
        {
            if(areaid == PenjahitFabricArea[x])
            {
                ShowNotifBox(playerid, "untuk buat Kain", "ALT");
            }
        }

        for(new x; x < sizeof(__g_MakeClothes); x++)
        {
            if(areaid == PenjahitJahitArea[x])
            {
                ShowNotifBox(playerid, "untuk jahit Pakaian", "ALT");
            }
        }
    }
    return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(areaid == Penjahit_TakeWoolArea)
    {
        HideNotifBox(playerid);
        PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
    }
    for(new x; x < sizeof(__g_MakeFabric); x++)
    {
        if(areaid == PenjahitFabricArea[x])
        {
            HideNotifBox(playerid);
            PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
        }
    }
    for(new x; x < sizeof(__g_MakeClothes); x++)
    {
        if(areaid == PenjahitJahitArea[x])
        {
            HideNotifBox(playerid);
            PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
        }
    }
    return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(IsPlayerInDynamicArea(playerid, Penjahit_TakeWoolArea))
        {
            if(AccountData[playerid][pJob] != JOB_TAILOR) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penjahit!");
            if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
            if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
    
            new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(GetItemWeight("Wool"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda telah penuh!");

            AccountData[playerid][pActivityTime] = 1;
            pTakingWoolTimer[playerid] = true;
            PB_SetLabel(playerid, "MENGAMBIL WOOL");
            ShowProgressBar(playerid);

            ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

            HideNotifBox(playerid);
        }

        for(new x; x < sizeof(__g_MakeFabric); x++)
        {
            if(IsPlayerInDynamicArea(playerid, PenjahitFabricArea[x]))
            {
                if(AccountData[playerid][pJob] != JOB_TAILOR) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penjahit!");
                if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(Inventory_Count(playerid, "Wool") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Wool anda tidak cukup! (Min: 5)");
                
                new Float:countingtotalweight;
                countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Kain"))/1000;
                if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                pMakingFabricTimer[playerid] = true;
                PB_SetLabel(playerid, "MEMBUAT KAIN");
                ShowProgressBar(playerid);
                
                ApplyAnimation(playerid, "OTB", "betslp_loop", 4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }
    
        for(new x; x < sizeof(__g_MakeClothes); x++)
        {
            if(IsPlayerInDynamicArea(playerid, PenjahitJahitArea[x]))
            {
                if(AccountData[playerid][pJob] != JOB_TAILOR) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang Penjahit!");
                if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
                if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
                if(Inventory_Count(playerid, "Kain") < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kain anda tidak cukup! (Min: 5)");

                new Float:countingtotalweight;
                countingtotalweight = GetTotalWeightFloat(playerid) + float(5 * GetItemWeight("Pakaian"))/1000;
                if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

                AccountData[playerid][pActivityTime] = 1;
                pClothingTimer[playerid] = true;
                PB_SetLabel(playerid, "MENJAHIT");
                ShowProgressBar(playerid);

                ApplyAnimation(playerid,"BD_FIRE","wash_up",4.1, true, false, false, false, 0, SYNC_ALL);

                HideNotifBox(playerid);
            }
        }
    }
    return 1;
}