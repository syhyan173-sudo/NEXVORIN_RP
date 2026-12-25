#include <YSI_Coding/y_hooks>

forward OnBeanbagShoot(playerid);
public OnBeanbagShoot(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
	return SetPlayerArmedWeapon(playerid, WEAPON_SHOTGUN);
}

Beanbag_OnPlayerGiveDamage(playerid, damagedid, weaponid)
{
    #pragma unused weaponid
    if(GetPlayerState(damagedid) != PLAYER_STATE_ONFOOT)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Player harus berjalan kaki untuk terkena beanbag!");

    if(!IsPlayerNearPlayer(playerid, damagedid, 25.00))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Jarak Pemain tersebut terlalu jauh untuk terkena beanbag!");

    static string[64];

    format(string, sizeof(string), "Anda telah terkena peluru ~r~karet~w~ oleh %s", AccountData[playerid][pName]);

    AccountData[damagedid][pBeanbagTime] = 10;
    TogglePlayerControllable(damagedid, false);

    SetPlayerDrunkLevel(damagedid, GetPlayerDrunkLevel(damagedid)+1000);

    ApplyAnimation(damagedid, "SWEET", "Sweet_injuredloop", 4.1, true, true, true, true, 0, SYNC_ALL);
    ShowPlayerFooter(damagedid, string, 10000);
    
    PlayerPlaySound(damagedid, 36400, 0.0, 0.0, 0.0);
    return 1;
}

hook OnPlayerWeaponShot(playerid, WEAPON:weaponid_, BULLET_HIT_TYPE:hittype_, hitid, Float:fX, Float:fY, Float:fZ)
{
    new weaponid = _:weaponid_;
    new hittype = _:hittype_;
    if(weaponid == 25 && AccountData[playerid][pUseBeanbag] && AccountData[playerid][pFaction] == FACTION_LSPD) 
	{
		PlayerPlayNearbySound(playerid, 19401);

		SetPlayerArmedWeapon(playerid, WEAPON:0);
		ApplyAnimation(playerid, "BUDDY", "buddy_reload", 4.0, false, false, false, false, 0, SYNC_ALL);
		SetTimerEx("OnBeanbagShoot", 1655, false, "i", playerid);

        if (hittype == _:BULLET_HIT_TYPE_VEHICLE)
		{
			return 0;
		}
	}
    return 1;
}