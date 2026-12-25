YCMD:modif(playerid, params[], help)
{
    if(!IsWorkshopEmployeE(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah ini hanya dapat diakses oleh pegawai workshop!");
    if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak harus turun dari kendaraan!");
    
    new wsid = IsPlayerInRangeAreaWorkshop(playerid, 5.0);

    if(wsid == -1)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di bengkel!");

    if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");

    new carid, foundnearby = 0;

    if((carid = Vehicle_Nearest(playerid, 4.0)) != INVALID_VEHICLE_ID)
    {
        Vehicle_GetStatus(carid);

        AccountData[playerid][pTempVehIterID] = carid;
        AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];
        ShowModifCef(playerid);

        ModifType[playerid] = MODIF_MAIN;
        ModifPage[playerid] = 0;

        UpdateModifPage(playerid);
        
        foundnearby++;
    }
    if(!foundnearby)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan pribadi di sekitarmu!");
    return 1;
}

YCMD:buycomponent(playerid, params[], help)
{
    if(!IsWorkshopEmployeE(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah ini hanya dapat diakses oleh pegawai workshop!");

    if(!IsPlayerInRangeOfPoint(playerid, 3.0, -168.2616,1032.5665,19.7344)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di component depot!");

    new value, pricing;
    if(sscanf(params, "d", value)) return SUM(playerid, "/buycomponent [ammount]");
    if(value < 1 || value > GM[g_ComponentStock]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid ammount!.");

    new Float:countingtotalweight;
    countingtotalweight = GetTotalWeightFloat(playerid) + float(value * GetItemWeight("Component"))/1000;
    if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

    pricing = value * GM[g_ComponentPrice];
    if(AccountData[playerid][pMoney] < RoundNegativeToPositive(pricing)) 
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

    TakePlayerMoneyEx(playerid, pricing);
    Inventory_Add(playerid, "Komponen", 2040, value);
    ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(pricing)), 1212, 4);
	ShowItemBox(playerid, "Komponen", sprintf("Received %dx", value), 2040, 5);

    GM[g_ComponentStock] -= value;

    static string[512];
    format(string, sizeof(string), "[Gudang Komponen]\n"WHITE"Harga: "GREEN"$%s/komponen\n"WHITE"Stock: "YELLOW"%d/100000\n"WHITE"Gunakan "YELLOW"'/buycomponent' "WHITE"untuk membeli komponen", FormatMoney(GM[g_ComponentPrice]), GM[g_ComponentStock]);
    UpdateDynamic3DTextLabelText(g_ComponentLabel, 0xc0c0c8A6, string);
    return 1;
}

YCMD:tow(playerid, params[], help)
{
    if(!IsWorkshopEmployeE(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah ini hanya dapat diakses oleh pegawai workshop!");

    if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus di kursi pengemudi!");

    if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dalam Tow Truck!");

    new towtruckvehID, hookedvehID, Float:bootX, Float:bootY, Float:bootZ;

    towtruckvehID = GetPlayerVehicleID(playerid);
    GetVehicleBoot(towtruckvehID, bootX, bootY, bootZ);

    hookedvehID = GetNearestVehicleToPos(bootX, bootY, bootZ,GetPlayerVirtualWorld(playerid),GetPlayerInterior(playerid),3.0,false);
    if(!IsValidVehicle(hookedvehID)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan yang dekat dengan tow truck anda!");
	if(GetVehicleDriver(hookedvehID) != INVALID_PLAYER_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut sedang disetir seseorang!");
    if(IsABike(hookedvehID) || IsABoat(hookedvehID) || IsAPlane(hookedvehID) || IsAHelicopter(hookedvehID) || IsATruck(hookedvehID) || IsAUnique(hookedvehID))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dapat diderek!");
        
    AttachTrailerToVehicle(hookedvehID, towtruckvehID);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menderek kendaraan tersebut.");
    return 1;
}

YCMD:untow(playerid, params[], help)
{
    if(!IsWorkshopEmployeE(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah ini hanya dapat diakses oleh pegawai workshop!");

    if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus di kursi pengemudi!");

    if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dalam Tow Truck!");

    new hookedvehID = GetVehicleTrailer(GetPlayerVehicleID(playerid));
    if(!hookedvehID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan yang sedang diderek!");


    DetachTrailerFromVehicle(GetPlayerVehicleID(playerid));

    ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah melepaskan derek terhadap kendaraan tersebut.");
    return 1;
}