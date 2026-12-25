#include <YSI_Coding/y_hooks>

new acHighPing[MAX_PLAYERS], acHighLoss[MAX_PLAYERS];
new vslapCount[MAX_VEHICLES];

hook OnPlayerUpdate(playerid)
{
	if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(!AccountData[playerid][pSpawned] || !AccountData[playerid][IsLoggedIn])
    {
        if(_:GetPlayerWeapon(playerid) != 0)
        {
            SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(_:GetPlayerWeapon(playerid)));
            KickEx(playerid);
            return 0;
        }
    }

    if(_:GetPlayerWeapon(playerid) == 40)
    {
        Kick(playerid);
        return 0;
    }
    return 1;
}

task AntiCheatVehSlap[1000]() 
{
    foreach(new v : Vehicle)
    {
        if(IsValidVehicle(v) && v != INVALID_VEHICLE_ID)
        {
            new Float:vlx[3], impstr[158];
            GetVehicleVelocity(v, vlx[0], vlx[1], vlx[2]);

            new Float:vmag = floatsqroot((vlx[0] * vlx[0]) + (vlx[1] * vlx[1]) + (vlx[2] * vlx[2]));
            new vdrv = GetVehicleDriverID(v);
            new bool:vexempt = (vdrv != INVALID_PLAYER_ID && AC_IsExempt(vdrv)) ? true : false;

            if(vmag > 6.0 && !vexempt) vslapCount[v]++;
            else vslapCount[v] = 0;

            if(vslapCount[v] >= 2)
            {
                vslapCount[v] = 0;
                if(!IsAPlane(v))
                {
                    foreach(new i : Player)
                    {
                        if(v == JobVehicle[i])
                        {
                            DestroyVehicle(JobVehicle[i]);
                        }
                        
                        if(v == TrailerVehicle[i])
                        {
                            DestroyVehicle(TrailerVehicle[i]);
                        }

                        if(v == FactionHeliVeh[i])
                        {
                            DestroyVehicle(FactionHeliVeh[i]);
                        }

                        if(v == ShowroomVeh[i])
                        {
                            DestroyVehicle(ShowroomVeh[i]);
                        }

                        if(v == DMVVeh[i])
                        {
                            DestroyVehicle(DMVVeh[i]);
                        }

                        if(v == PlayerFactionVehicle[i][AccountData[i][pFaction]])
                        {
                            if(VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vIsDeath])
                            {
                                DestroyVehicle(PlayerFactionVehicle[i][AccountData[i][pFaction]]);
                                FactionVehHasCallsign[PlayerFactionVehicle[i][AccountData[i][pFaction]]] = false;

                                LSPDPlayerCallsign[i][0] = EOS;

                                static string[168];
                                mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `demand_vehicles` WHERE `ownerid` = %d", AccountData[i][pID]);
                                mysql_pquery(g_SQL, string);
                            }
                            else
                            {
                                SetVehiclePos(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehPos][0], PlayerFactionVehStats[i][pFactVehPos][1], PlayerFactionVehStats[i][pFactVehPos][2]);
                                SetVehicleZAngle(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehPos][3]);
                                ChangeVehicleColours(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehColor1], PlayerFactionVehStats[i][pFactVehColor2]);
                                VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vCoreFuel] = PlayerFactionVehStats[i][pFactVehFuel];
                                VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vMaxHealth] = PlayerFactionVehStats[i][pFactVehMaxHealth];
                                VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vIsBodyUpgraded] = PlayerFactionVehStats[i][pFactVehBodyUpgraded];
                                VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vIsBodyBroken] = PlayerFactionVehStats[i][pFactVehBodyBroken];
                                SetVehicleVirtualWorldEx(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehWorld]);

                                if(PlayerFactionVehStats[i][pFactVehHealth] < 350.0)
                                {
                                    SetValidVehicleHealth(PlayerFactionVehicle[i][AccountData[i][pFaction]], 350.0);
                                }
                                else
                                {
                                    SetValidVehicleHealth(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehHealth]);
                                }
                                UpdateVehicleDamageStatus(PlayerFactionVehicle[i][AccountData[i][pFaction]], VEHICLE_PANEL_STATUS:PlayerFactionVehStats[i][pFactVehDamage][0], VEHICLE_DOOR_STATUS:PlayerFactionVehStats[i][pFactVehDamage][1], VEHICLE_LIGHT_STATUS:PlayerFactionVehStats[i][pFactVehDamage][2], VEHICLE_TYRE_STATUS:PlayerFactionVehStats[i][pFactVehDamage][3]);
                                SwitchVehicleEngine(PlayerFactionVehicle[i][AccountData[i][pFaction]], false);
                                SwitchVehicleDoors(PlayerFactionVehicle[i][AccountData[i][pFaction]], PlayerFactionVehStats[i][pFactVehLocked]);
                                VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vCoreLocked] = PlayerFactionVehStats[i][pFactVehLocked];
                            }
                        }
                            
                        if(v == EventVehicle[i])
                        {
                            DestroyVehicle(EventVehicle[i]);
                        }

                        if((pInSpecMode[i] == 2 || pInSpecMode[i] == 3) && SavingVehID[i] == v)
                        {
                            GetVehicleBoot(v, AccountData[i][pPos][0], AccountData[i][pPos][1], AccountData[i][pPos][2]);

                            AccountData[i][pInterior] = GetVehicleInterior(v);
                            AccountData[i][pWorld] = GetVehicleVirtualWorld(v);

                            SetSpawnInfo(i, NO_TEAM, AccountData[i][pSkin], AccountData[i][pPos][0], AccountData[i][pPos][1], AccountData[i][pPos][2], 180.0, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
                            TogglePlayerSpectating(i, false);

                            PlayerSpectatePlayer(i, INVALID_PLAYER_ID);
                            PlayerSpectateVehicle(i, INVALID_VEHICLE_ID);
                            
                            SavingVehID[i] = INVALID_VEHICLE_ID;
                            pInSpecMode[i] = 0;

                            ShowTDN(i, NOTIFICATION_INFO, "Anda telah keluar dari trunk kendaraan.");

                            PlayerPlaySound(i, 12200, 0, 0, 0);
                        }

                        if(AccountData[i][pDuringCarsteal])
                        {
                            if(v == g_CarstealCarPhysic[i])
                            {
                                DestroyVehicle(g_CarstealCarPhysic[i]);

                                g_CarstealCountdown = 0;
                                AccountData[i][pDuringCarsteal] = false;
                                g_IsCarstealStarted = false;
                                g_CarstealCarFound[i] = false;
                                g_CarstealCooldown = gettime() + 1800;

                                ResetAllRaceCP(i);
                                
                                foreach(new x : LSPDDuty)
                                {
                                    if(DestroyDynamicMapIcon(AccountData[i][g_CarstealIcon][x]))
                                        AccountData[i][g_CarstealIcon][x] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;
                                }

                                ShowFivemNotify(i, "Nexvorin Roleplay~n~CAR STEAL", "Kendaraan carsteal telah hancur, misi dinyatakan gagal!", "hud:radar_qmark", 25);
                            }
                        }
                    }
                    
                    foreach(new vid : PvtVehicles)
                    {
                        if(v == PlayerVehicle[vid][pVehPhysic])
                        {
                            if(!PlayerVehicle[vid][pVehInsuranced])
                            {
                                SetVehiclePos(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehPos][0], PlayerVehicle[vid][pVehPos][1], PlayerVehicle[vid][pVehPos][2]);
                                SetVehicleZAngle(v, PlayerVehicle[vid][pVehPos][3]);
                                ChangeVehicleColours(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehColor1], PlayerVehicle[vid][pVehColor2]);
                                VehicleCore[PlayerVehicle[vid][pVehPhysic]][vCoreFuel] = PlayerVehicle[vid][pVehFuel];
                                SetVehicleNumberPlate(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehPlate]);
                                SetVehicleVirtualWorldEx(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehWorld]);
                                LinkVehicleToInteriorEx(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehInterior]);

                                if(PlayerVehicle[vid][pVehHealth] < 350.0)
                                {
                                    SetValidVehicleHealth(PlayerVehicle[vid][pVehPhysic], 350.0);
                                }
                                else
                                {
                                    SetValidVehicleHealth(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehHealth]);
                                    VehicleCore[PlayerVehicle[vid][pVehPhysic]][vMaxHealth] = PlayerVehicle[vid][pVehMaxHealth];
                                    VehicleCore[PlayerVehicle[vid][pVehPhysic]][vIsBodyUpgraded] = PlayerVehicle[vid][pVehBodyUpgraded];
                                    VehicleCore[PlayerVehicle[vid][pVehPhysic]][vIsBodyBroken] = PlayerVehicle[vid][pVehBodyBroken];
                                }
                                UpdateVehicleDamageStatus(PlayerVehicle[vid][pVehPhysic], VEHICLE_PANEL_STATUS:PlayerVehicle[vid][pVehDamage][0], VEHICLE_DOOR_STATUS:PlayerVehicle[vid][pVehDamage][1], VEHICLE_LIGHT_STATUS:PlayerVehicle[vid][pVehDamage][2], VEHICLE_TYRE_STATUS:PlayerVehicle[vid][pVehDamage][3]);
                                if(PlayerVehicle[vid][pVehPaintjob] != -1)
                                {
                                    ChangeVehiclePaintjob(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehPaintjob]);
                                }
                                
                                for(new z = 0; z < 17; z++)
                                {
                                    if(PlayerVehicle[vid][pVehMod][z]) AddVehicleComponent(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehMod][z]);
                                }

                                if(PlayerVehicle[vid][pVehLocked])
                                {
                                    SwitchVehicleDoors(PlayerVehicle[vid][pVehPhysic], true);
                                    VehicleCore[PlayerVehicle[vid][pVehPhysic]][vCoreLocked] = true;
                                }
                                else
                                {
                                    SwitchVehicleDoors(PlayerVehicle[vid][pVehPhysic], false);
                                    VehicleCore[PlayerVehicle[vid][pVehPhysic]][vCoreLocked] = false;
                                }

                                if(IsEngineVehicle(PlayerVehicle[vid][pVehPhysic]))
                                {
                                    SwitchVehicleEngine(PlayerVehicle[vid][pVehPhysic], false);
                                }
                                else
                                {
                                    SwitchVehicleEngine(PlayerVehicle[vid][pVehPhysic], true);
                                }
                            }
                            else
                            {
                                if(PlayerVehicle[vid][pVehRental] > -1 || PlayerVehicle[vid][pVehRentTime] > 0)
                                {
                                    PlayerVehicle[vid][pVehRental] = -1;
                                    PlayerVehicle[vid][pVehRentTime] = 0;

                                    if(IsValidVehicle(PlayerVehicle[vid][pVehPhysic]))
                                    {
                                        SetVehicleNeonLights(PlayerVehicle[vid][pVehPhysic], false, PlayerVehicle[vid][pVehNeon], 0);

                                    }
                                    DestroyVehicle(PlayerVehicle[vid][pVehPhysic]);
                                    PlayerVehicle[vid][pVehHandbraked] = false;
                                    mysql_format(g_SQL, impstr, sizeof(impstr), "DELETE FROM `vehicle_bagasi` WHERE `Veh_DBID`=%d", PlayerVehicle[vid][pVehID]);
                                    mysql_pquery(g_SQL, impstr);
                                    mysql_format(g_SQL, impstr, sizeof(impstr), "DELETE FROM `vehicle_holster` WHERE `Veh_DBID`=%d", PlayerVehicle[vid][pVehID]);
                                    mysql_pquery(g_SQL, impstr);
                                    mysql_format(g_SQL, impstr, sizeof(impstr), "DELETE FROM `player_vehicles` WHERE `id` = %d", PlayerVehicle[vid][pVehID]);
                                    mysql_pquery(g_SQL, impstr);
                                    mysql_format(g_SQL, impstr, sizeof(impstr), "DELETE FROM `vtoys` WHERE `Veh_DBID`=%d", PlayerVehicle[vid][pVehID]);
                                    mysql_pquery(g_SQL, impstr);

                                    for(new x; x < MAX_BAGASI_ITEMS; x++)
                                    {
                                        VehicleBagasi[vid][x][vehicleBagasiExists] = false;
                                        VehicleBagasi[vid][x][vehicleBagasiID] = 0;
                                        VehicleBagasi[vid][x][vehicleBagasiVDBID] = 0;
                                        VehicleBagasi[vid][x][vehicleBagasiTemp][0] = EOS;
                                        VehicleBagasi[vid][x][vehicleBagasiModel] = 0;
                                        VehicleBagasi[vid][x][vehicleBagasiQuant] = 0;
                                    }

                                    for(new z; z < 3; z++)
                                    {
                                        VehicleHolster[vid][vHolsterTaken][z] = false;
                                        VehicleHolster[vid][vHolsterID][z] = -1;
                                        VehicleHolster[vid][vHolsterWeaponID][z] = 0;
                                        VehicleHolster[vid][vHolsterWeaponAmmo][z] = 0;
                                    }

                                    for(new x; x < 6; x++)
                                    {
                                        vtData[vid][x][vtoy_modelid] = 0;
                                        vtData[vid][x][vtoy_text][0] = EOS;
                                        strcopy(vtData[vid][x][vtoy_font], "Arial");
                                        vtData[vid][x][vtoy_fontsize] = 11;
                                        vtData[vid][x][vtoy_fontcolor][0] = 255;
                                        vtData[vid][x][vtoy_fontcolor][1] = 0;
                                        vtData[vid][x][vtoy_fontcolor][2] = 0;
                                        vtData[vid][x][vtoy_fontcolor][3] = 0;
                                        vtData[vid][x][vtoy_fontcolor][4] = 0;
                                        vtData[vid][x][vtoy_objectcolor][0] = 255;
                                        vtData[vid][x][vtoy_objectcolor][1] = 0;
                                        vtData[vid][x][vtoy_objectcolor][2] = 0;
                                        vtData[vid][x][vtoy_objectcolor][3] = 0;
                                        vtData[vid][x][vtoy_objectcolor][4] = 0;
                                        vtData[vid][x][vtoy_x] = 0.0;
                                        vtData[vid][x][vtoy_y] = 0.0;
                                        vtData[vid][x][vtoy_z] = 0.0;
                                        vtData[vid][x][vtoy_rx] = 0.0;
                                        vtData[vid][x][vtoy_ry] = 0.0;
                                        vtData[vid][x][vtoy_rz] = 0.0;
                                    }

                                    Iter_Remove(PvtVehicles, vid);
                                }
                                else
                                {
                                    if(IsValidVehicle(PlayerVehicle[vid][pVehPhysic]))
                                    {
                                        SetVehicleNeonLights(PlayerVehicle[vid][pVehPhysic], false, PlayerVehicle[vid][pVehNeon], 0);

                                    }
                                    DestroyVehicle(PlayerVehicle[vid][pVehPhysic]);
                                    PlayerVehicle[vid][pVehInsuranced] = true;
                                    PlayerVehicle[vid][pVehHandbraked] = false;
                                    mysql_format(g_SQL, impstr, sizeof(impstr), "UPDATE `player_vehicles` SET `PVeh_Insuranced` = 1 WHERE `id`=%d", PlayerVehicle[vid][pVehID]);
                                    mysql_pquery(g_SQL, impstr);
                                }
                            }
                        }
                    }

                    for(new i; i < MAX_ADMIN_VEHICLES; i++)
                    {
                        if(v == GM[adminV][i])
                        {
                            DestroyVehicle(GM[adminV][i]);
                        }
                    }
                    VehicleCore[v][vIsDeath] = true;
                }
            }
        }
    }
    return 1;
}

task AntiCheatVehicleHealth[1000]()
{
    for(new x = 0; x < MAX_VEHICLES; x++)
    {
        if(!IsValidVehicle(x))
        {
            VehicleHealthSecurityData[x] = 1000.0;
            VehicleHealthSecurity[x] = false;
        }
    }

    foreach(new v : Vehicle)
    {
        if(!IsValidVehicle(v) || !GetVehicleModel(v))
            continue;

        new Float:health;
        GetVehicleHealth(v, health);

        if(health > VehicleCore[v][vMaxHealth])
        {
            SetValidVehicleHealth(v, VehicleCore[v][vMaxHealth]);
            health = VehicleCore[v][vMaxHealth];
        }

        if(health > VehicleHealthSecurityData[v] && !VehicleHealthSecurity[v])
        {
            new driverid = GetVehicleDriverID(v);
            if(driverid != INVALID_PLAYER_ID && IsPlayerConnected(driverid) && GetPlayerState(driverid) == PLAYER_STATE_DRIVER)
            {
                SetValidVehicleHealth(v, VehicleHealthSecurityData[v]);
                health = VehicleHealthSecurityData[v];

                if(!AC_IsExempt(driverid) && AC_Strike(driverid))
                {
                    SendClientMessage(driverid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Vehicle Health Hack!");
                    KickEx(driverid);
                }
            }
        }

        if(VehicleHealthSecurity[v])
            VehicleHealthSecurity[v] = false;

        VehicleHealthSecurityData[v] = health;
    }
    return 1;
}

ptask AntiCheatWeapon[1000](playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 1;

    if(AC_IsExempt(playerid)) return 1;

    if(IsPlayerInAnyVehicle(playerid))
    {
        if(!IsAPlane(GetPlayerVehicleID(playerid)))
        {
            if(GetPlayerSpeed(playerid) > 300)
            {
                if(AC_Strike(playerid))
                {
                    SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang dari server karena diduga Vehicle Speed Hack.", GetName(playerid), playerid);
                    SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Player Vehicle Speed Hack.");
                    KickEx(playerid);
                }
            }
        }
    }
    else if(GetPlayerSpeed(playerid) > 300)
    {
        if(AC_Strike(playerid))
        {
            SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang dari server karena diduga Player Speed Hack.", GetName(playerid), playerid);
            SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Player Speed Hack.");
            KickEx(playerid);
        }
    }

    if(_:GetPlayerWeapon(playerid) == 40)
    {
        static string[522];
        mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_ucp` SET `Blocked`=1, `Block_Duration`=0, `Block_Reason`='Crasher', `Block_AdminName`='AV_AntiCheat', `Block_IssuedDate`=CURRENT_TIMESTAMP() WHERE `UCP`='%e'", AccountData[playerid][pUCP]);
        mysql_pquery(g_SQL, string);

        SetWeapons(playerid);
        printf("[AntiCheat] %s(%i) ditendang dari server karena diduga Crasher.", GetName(playerid), playerid);
        KickEx(playerid, 1555);
    }

    if(IsPlayerInAnyVehicle(playerid))
    {
        new PLAYER_STATE:pstate = GetPlayerState(playerid);
        if(pstate != PLAYER_STATE_DRIVER && pstate != PLAYER_STATE_PASSENGER && pstate != PLAYER_STATE_ENTER_VEHICLE_DRIVER && pstate != PLAYER_STATE_ENTER_VEHICLE_PASSENGER && pstate != PLAYER_STATE_EXIT_VEHICLE)
        {
            if(AC_Strike(playerid))
            {
                SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang dari server karena diduga Vehicle Troll.", GetName(playerid), playerid);
                SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Vehicle Troll.");
                KickEx(playerid);
            }
        }
    }

    if(!AccountData[playerid][pInEvent])
    {
        if(IsAFireArm(_:GetPlayerWeapon(playerid)) && AccountData[playerid][pLevel] < 5)
        {
            SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Senjata ini membutuhkan level minimal 5.");
            SetWeapons(playerid);
        }
    }

    if(!AccountData[playerid][pInEvent])
    {
        static pwpid[MAX_PLAYERS];
        if(_:GetPlayerWeapon(playerid) != pwpid[playerid])
        {
            pwpid[playerid] = _:GetPlayerWeapon(playerid);

            if(pwpid[playerid] >= 1 && pwpid[playerid] <= 45)
            {
                new bool:unauthorized = false;

                if(pwpid[playerid] != 40 && GunData[playerid][g_aWeaponSlots[pwpid[playerid]]][WeaponType] == WEAPON_TYPE_NONE)
                {
                    unauthorized = true;
                }

                if(!AccountData[playerid][pTaser] && !AccountData[playerid][pUseBeanbag])
                {
                    if(pwpid[playerid] != 40 && GunData[playerid][g_aWeaponSlots[pwpid[playerid]]][WeaponID] != pwpid[playerid])
                    {
                        unauthorized = true;
                    }
                }

                if(unauthorized)
                {
                    SetWeapons(playerid);
                    if(AC_Strike(playerid))
                    {
                        SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(pwpid[playerid]));
                        KickEx(playerid);
                    }
                }
            }
        }
    }
    else
    {
        static pwpid[MAX_PLAYERS];
        if(_:GetPlayerWeapon(playerid) != pwpid[playerid])
        {
            pwpid[playerid] = _:GetPlayerWeapon(playerid);

            if(Iter_Contains(EvRedTeam, playerid))
            {
                if(pwpid[playerid] != 0 && pwpid[playerid] != EventInfo[redWeapon][0] && pwpid[playerid] != EventInfo[redWeapon][1] && pwpid[playerid] != EventInfo[redWeapon][2])
                {
                    SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(pwpid[playerid]));
                    SetWeapons(playerid);
                    KickEx(playerid);
                }
            }
            else if(Iter_Contains(EvBlueTeam, playerid))
            {
                if(pwpid[playerid] != 0 && pwpid[playerid] != EventInfo[blueWeapon][0] && pwpid[playerid] != EventInfo[blueWeapon][1] && pwpid[playerid] != EventInfo[blueWeapon][2])
                {
                    SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(pwpid[playerid]));
                    SetWeapons(playerid);
                    KickEx(playerid);
                }
            }
        }
        if(!EventInfo[eventStarted] && !EventInfo[eventOpened])
        {
            ResetPlayerWeapons(playerid);
        }
    }
    return 1;
}

ptask AntiCheatCheckTwo[1000](playerid) 
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(GetPlayerMoney(playerid) != AccountData[playerid][pMoney])
    {
        ResetPlayerMoney(playerid);
        GivePlayerMoney(playerid, AccountData[playerid][pMoney]);
    }

    if(AccountData[playerid][IsLoggedIn])
    {
        new Float:Healthx;
        if(!AccountData[playerid][pAdminDuty])
        {
            GetPlayerHealth(playerid, Healthx);
            if(Healthx > 100)
            {
                SetPlayerHealthEx(playerid, 100.0);
            }
        }

        if(GunData[playerid][0][WeaponAmmo] > 500)
        {
            GunData[playerid][0][WeaponAmmo] = 500;
            SetWeapons(playerid);
        }
        if(GunData[playerid][1][WeaponAmmo] > 500){
            GunData[playerid][1][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][2][WeaponAmmo] > 500){
            GunData[playerid][2][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][3][WeaponAmmo] > 500){
            GunData[playerid][3][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][4][WeaponAmmo] > 500){
            GunData[playerid][4][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][5][WeaponAmmo] > 500){
            GunData[playerid][5][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][6][WeaponAmmo] > 500){
            GunData[playerid][6][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][7][WeaponAmmo] > 500){
            GunData[playerid][7][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][8][WeaponAmmo] > 500){
            GunData[playerid][8][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][9][WeaponAmmo] > 500){
            GunData[playerid][9][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][10][WeaponAmmo] > 500){
            GunData[playerid][10][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][11][WeaponAmmo] > 500){
            GunData[playerid][11][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        if(GunData[playerid][12][WeaponAmmo] > 500){
            GunData[playerid][12][WeaponAmmo] = 500;
            SetWeapons(playerid);}
        
        if(!AC_IsExempt(playerid))
        {
            //anti jetpack
            if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
            {
                SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Jetpack Hack.");
                KickEx(playerid);
            }
            
            if(IsProhibitedWeapon(_:GetPlayerWeapon(playerid)))
            {
                SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena memegang senjata terlarang.");
                KickEx(playerid);
            }
        }
        
        if(!AC_IsExempt(playerid))
        {
            if(GetPlayerPing(playerid) >= 650) acHighPing[playerid]++;
            else acHighPing[playerid] = 0;

            if(acHighPing[playerid] >= 30)
            {
                acHighPing[playerid] = 0;
                SendClientMessageEx(playerid, Y_RED, "[Anti-Lag] {DBD7D2}Anda ditendang dari server karena high-ping "YELLOW"(%d/650).", GetPlayerPing(playerid));
                KickEx(playerid);
            }

            new formulas = NetStats_GetConnectedTime(playerid)/1000;
            if(GetPlayerPacketLoss(playerid) >= 10.00 && formulas >= 360) acHighLoss[playerid]++;
            else acHighLoss[playerid] = 0;

            if(acHighLoss[playerid] >= 60)
            {
                acHighLoss[playerid] = 0;
                SendClientMessageEx(playerid, Y_RED, "[Anti-Lag] {DBD7D2}Anda ditendang dari server karena packetloss tinggi "YELLOW"(%.2f/10.00).", GetPlayerPacketLoss(playerid));
                KickEx(playerid);
            }
        }
    }
    return 1;
}

ptask AntiCheatCheckThree[1000](playerid) 
{   
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(AccountData[playerid][IsLoggedIn] && AccountData[playerid][pSpawned])
    {
        if(gettime() > Anticheat[playerid][acArmorTime])
        {
            if(!AccountData[playerid][pHasArmor] && !AccountData[playerid][pInEvent] && !AC_IsExempt(playerid))
            {
                static Float:A[MAX_PLAYERS];
                GetPlayerArmour(playerid, A[playerid]);
                if(A[playerid] > 0.0)
                {
                    SetPlayerArmour(playerid, 0.0);
                    AccountData[playerid][pArmor] = 0.0;
                    AccountData[playerid][pHasArmor] = false;
                    AccountData[playerid][pArmorEmpty] = true;

                    SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Stop gunakan Armour Hacks atau anda akan dibanned!");
                    if(AC_Strike(playerid)) return KickEx(playerid);
                }
            }
        }

    }
    return 1;
}

ptask AntiFlyHack[1000](playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(AC_IsExempt(playerid)) return 1;

    if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        switch(GetPlayerAnimationIndex(playerid))
        {
            case 958, 1538, 1539, 1543:
            {
                new
                    Float:z,
                    Float:vx,
                    Float:vy,
                    Float:vz;

                GetPlayerPos(playerid, z, z, z);
                GetPlayerVelocity(playerid, vx, vy, vz);

                new Float:speed = floatsqroot((vx * vx) + (vy * vy) + (vz * vz));

                if(_:GetPlayerWeapon(playerid) != 46 && z > 20.0 && speed >= 0.9 && speed <= 1.9)
                {
                    if(AC_Strike(playerid))
                    {
                        SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang dari server karena diduga Flyhacks.", GetName(playerid), playerid);
                        SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena Flyhacks.");
                        KickEx(playerid);
                    }
                }
            }
        }
    }

    if(AccountData[playerid][pSpawned])
    {
        if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
        {
            if(pInSpecMode[playerid] == 0 && AccountData[playerid][pSpec] == INVALID_PLAYER_ID)
            {
                if(!AccountData[playerid][pApprentice])
                {
                    SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena Invalid State.");
                    KickEx(playerid);
                }
            }
        }

        if(!IsPlayerInAnyVehicle(playerid))
        {
            switch(GetPlayerAnimationIndex(playerid))
            {
                case 123, 1128:
                {
                    if(AC_Strike(playerid))
                    {
                        SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}ditendang dari server karena diduga slapper.", GetName(playerid), playerid);
                        SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena diduga slapper.");
                        KickEx(playerid);
                    }
                }
            }
        }
    }
    return 1;
}

forward AntiKnifeKill(playerid);
public AntiKnifeKill(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
    GivePlayerWeaponEx(playerid, 4, 1, WEAPON_TYPE_PLAYER);
    return 1;
}

ptask UpdateSpecialAction[1000](playerid) 
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(GetPlayerAnimationIndex(playerid) == 748)
    {
        ResetWeapon(playerid, 4);
        SetTimerEx("AntiKnifeKill", 2555, false, "i", playerid);
    }
    return 1;
}

ptask UpateAntiFConn[1000](playerid) 
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(IsPlayerNPC(playerid))
    {
        return Ban(playerid);
    }

    if(!AccountData[playerid][pSpawned] || !AccountData[playerid][IsLoggedIn])
    {
        if(_:GetPlayerWeapon(playerid) != 0)
        {
            SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(_:GetPlayerWeapon(playerid)));
            KickEx(playerid);
            return 1;
        }
    }

    if(IsPlayerSpawned(playerid))
    {
        if(!AVC_PConnected[playerid] || !AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
        {
            SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena terdeteksi Fake Connect.");
            return KickEx(playerid);
        }
        
        if(GetPlayerColor(playerid) == 0x7F7F83FF)
        {
            SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena terdeteksi Fake Connect.");
            return KickEx(playerid);
        }
    }
    
    if(IsPlayerMoving(playerid))
    {
        if(!AVC_PConnected[playerid] || !AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
        {
            SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena terdeteksi Fake Connect [IPM].");
            return KickEx(playerid);
        }
    }
    return 1;
}