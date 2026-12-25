#define NEXVORIN_RED               "{FF4D4D}"
#define CMDEA                     "{00FFFF}"
#define NEXVORIN                  "{FFD700}"

#define Y_NEXVORIN_RED               0xFF4D4DAA
#define Y_SERVER                    0x90EE90AA
#define Y_LIGHTRED                     0xFF6347FF
#define Y_NEXVORIN                   0xFFD700AA

#include "utils/utils_defines"
#include "utils/utils_variabels"
#include "utils/utils_vehicles"


stock Compat_GetPlayerWeaponData(playerid, slot, &weapon, &ammo)
{
	new WEAPON:tmpWeapon;
	new bool:ret = GetPlayerWeaponData(playerid, WEAPON_SLOT:slot, tmpWeapon, ammo);
	weapon = _:tmpWeapon;
	return _:ret;
}

stock Compat_GetVehicleDamageStatus(vehicleid, &panels, &doors, &lights, &tires)
{
	new VEHICLE_PANEL_STATUS:tmpPanels, VEHICLE_DOOR_STATUS:tmpDoors, VEHICLE_LIGHT_STATUS:tmpLights, VEHICLE_TYRE_STATUS:tmpTires;
	new bool:ret = GetVehicleDamageStatus(vehicleid, tmpPanels, tmpDoors, tmpLights, tmpTires);
	panels = _:tmpPanels;
	doors = _:tmpDoors;
	lights = _:tmpLights;
	tires = _:tmpTires;
	return _:ret;
}

stock Compat_GetPlayerKeys(playerid, &keys, &updown, &leftright)
{
	new KEY:tmpKeys;
	new bool:ret = GetPlayerKeys(playerid, tmpKeys, updown, leftright);
	keys = _:tmpKeys;
	return _:ret;
}
