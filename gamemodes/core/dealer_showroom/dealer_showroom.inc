#include <YSI_Coding/y_hooks>

forward CardealerCefOpen(playerid);

new ShowroomIndex_ID[MAX_PLAYERS] = 0,
    ShowroomBuyType[MAX_PLAYERS],
    bool:ShowroomActivity[MAX_PLAYERS],
    ShowroomTimer[MAX_PLAYERS];


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(!AccountData[playerid][pKnockdown])
		{
            if(IsValidDynamicCP(CarDealerCP) && IsPlayerInDynamicCP(playerid, CarDealerCP))
            {
                if(CardealerCefOpen(playerid)) return 1;

                AccountData[playerid][pTempValue2] = -1;

                ShowTDN(playerid, NOTIFICATION_INFO, "UI dealer sedang dimuat, coba lagi sebentar.");
            }
        }
    }
    return 1;
}

YCMD:canceltestdrive(playerid, params[], help)
{
    return ShowTDN(playerid, NOTIFICATION_INFO, "Test drive dealer sekarang berakhir otomatis setelah 30 detik.");
}
