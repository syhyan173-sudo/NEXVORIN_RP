#include <YSI_Coding/y_hooks>
#include "core/fuel_system/fuel_station"

GasPump_Nearest(playerid)
{
    for(new gp; gp < sizeof(__g_GasPumpLoc); gp++) if (IsPlayerInRangeOfPoint(playerid, 0.65, __g_GasPumpLoc[gp][0], __g_GasPumpLoc[gp][1], __g_GasPumpLoc[gp][2]) && GetPlayerVirtualWorld(playerid) == 0 && GetPlayerInterior(playerid) == 0)
	{
        return gp;
	}
	return -1;
}

GasPump_DoFill(playerid, gp)
{
    new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
    if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat pompa!");
    return GasStation_Alt(playerid, gp, vehid);
}

GasPump_DoBuyJerigen(playerid)
{
    if(AccountData[playerid][pMoney] < 1200) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

    TakePlayerMoneyEx(playerid, 1200);
    Inventory_Add(playerid, "Jerigen", 1650);
    return ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda telah berhasil membeli Jerigen.");
}

GasPump_DoPomp(playerid, gp)
{
    if(GetNearestVehicleToPlayer(playerid, 4.0, false) != INVALID_VEHICLE_ID) return GasPump_DoFill(playerid, gp);
    return GasPump_DoBuyJerigen(playerid);
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if((newkeys & GAS_KEY_FILL) && !(oldkeys & GAS_KEY_FILL))
    {
        if(GasState[playerid] == 1) GasStation_StartFill(playerid);
        else if(GasState[playerid] == 2) GasStation_StopFill(playerid, 0);
    }

    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        new nzGp = GasPump_Nearest(playerid);
        if(nzGp != -1 && GasStation_AltPressed(playerid, nzGp)) return 1;

        if(!AccountData[playerid][pKnockdown])
		{
            if(PlayerHasItem(playerid, "Jerigen") && AccountData[playerid][pHoldingFuelCan] && GetNearestVehicleToPlayer(playerid, 4.0, false) != INVALID_VEHICLE_ID)
            {
                new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false), gplstr[128];
                if(vehid != INVALID_VEHICLE_ID)
                {
                    if(!AccountData[playerid][pDuringRefueling])
                    {
                        if(GetEngineStatus(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mematikan mesin terlebih dahulu!");

                        if(VehicleCore[vehid][vCoreFuel] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bahan bakar kendaraan anda masih penuh!");

                        AccountData[playerid][pDuringRefueling] = true;
                        ApplyAnimation(playerid, "CAMERA", "camstnd_lkabt", 4.33, true, false, false, false, 0, SYNC_ALL);

                        format(gplstr, sizeof(gplstr), "%d persen", VehicleCore[vehid][vCoreFuel]);
                        UpdateDynamic3DTextLabelText(g_GasProgressLabel[playerid], Y_WHITE, gplstr);

                        Inventory_Remove(playerid, "Jerigen");
                        ShowItemBox(playerid, "Jerigen", "Removed 1x", 1650, 5);

                        AccountData[playerid][pTempVehID] = vehid;
                        pRefuelJerrycanTimer[playerid] = true;
                    }
                }
            }
            else
            {
                new gp;
                if((gp = GasPump_Nearest(playerid)) != -1)
                {
                    ShowTargetUI(playerid, TARGET_POMP, gp);
                }
            }
        }
    }
    return 1;
}
