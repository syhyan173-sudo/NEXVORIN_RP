YCMD:emsheli(playerid, params[], help)
{
    if(AccountData[playerid][pFaction] != FACTION_LSFD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Paramedis Nexvorin!");

    if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1780.3328,-1112.9495,38.1213)) return SEM(playerid, "You aren't at EMS Spawn Heli Point!");

    if(Iter_Contains(Vehicle, JobVehicle[playerid]))
    {
        DestroyVehicle(JobVehicle[playerid]);

        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah mengembalikan helikopter Maverick Paramedis Nexvorin.");
    }
    else
    {
        JobVehicle[playerid] = CreateVehicle(487, 1772.9725,-1121.7661,38.2911,88.4195, 3, 3, 60000, false);
        VehicleCore[JobVehicle[playerid]][vCoreFuel] = 1000;
        SetValidVehicleHealth(JobVehicle[playerid], 2000.0); 
        VehicleCore[JobVehicle[playerid]][vMaxHealth] = 2000.0;
        VehicleCore[JobVehicle[playerid]][vIsBodyUpgraded] = true;
        VehicleCore[JobVehicle[playerid]][vIsBodyBroken] = false;
        VehicleCore[JobVehicle[playerid]][vCoreLocked] = false;
        SwitchVehicleEngine(JobVehicle[playerid], true);
        SwitchVehicleDoors(JobVehicle[playerid], false);

        ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah mengeluarkan helikopter Maverick Paramedis Nexvorin.");
    }
    return 1;
}


Dialog:InjuredList(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

    if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih signal apapun!");

    if (!strcmp(inputtext, ">> Selanjutnya", true))
    {
        index_pagination[playerid]++;
        ShowInjuredList(playerid);
    }
    else if (!strcmp(inputtext, "<< Prev", true))
    {
        index_pagination[playerid]--;
        if (index_pagination[playerid] < 0)
        {
            index_pagination[playerid] = 0;
        }
        ShowInjuredList(playerid);
    }
    else
    {
        static targetid, string[144];
        targetid = PlayerListitem[playerid][listitem];

        if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
        if(!AccountData[targetid][pSpawned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut belum spawn!");
        if(AccountData[targetid][pDelayKnockdownSignalSent] <= gettime()) return SEM(playerid, "Pemain tersebut sudah tidak mengirim sinyal lagi!");

        new Float:x, Float:y, Float:z;
        GetPlayerPos(targetid, x, y, z);

        if(DestroyDynamicMapIcon(AccountData[playerid][pSignalIcon]))
            AccountData[playerid][pSignalIcon] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

        AccountData[playerid][pSignalIcon] = CreateDynamicMapIcon(x, y, z, 36, 0, -1, -1, playerid, 10000.00, MAPICON_GLOBAL, -1, 0);

        format(string, sizeof(string), "(Paramedis - %s %s): "WHITE"> Menuju panggilan sinyal darurat atas nama %s di %s <.", GetRankName(playerid), GetPlayerRoleplayName(playerid), GetPlayerRoleplayName(targetid), GetLocation(x, y, z));
        SendClientMessageToAll(0xFF1A1AFF, string);

        ShowTDN(playerid, NOTIFICATION_WARNING, "Mohon ikuti checkpoint di map!");

        SendClientMessageEx(targetid, -1, "Sinyal darurat anda telah direspon oleh petugas Paramedis %s", GetPlayerRoleplayName(playerid));
        AccountData[targetid][pDelayKnockdownSignalSent] = 0;

        for(new d; d < 200; d++)
        {
            PlayerListitem[playerid][d] = INVALID_PLAYER_ID;
        }
    }
    return 1;
}
