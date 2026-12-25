#define MAX_VEHICLE_MODELS							212
#define INVALID_SEAT_ID 						-1

#define IsValidVehicleModelID(%0)				(400 <= (%0) <= 611)

new bool:VehicleHealthSecurity[MAX_VEHICLES] = false, Float:VehicleHealthSecurityData[MAX_VEHICLES] = 1000.0;

new const g_arrVehicleNames[][] =
{
	"Landstalker", "Bravura", "Buffalo", "Linerunner", "Pereniel", "Sentinel", "Dumper", "Firetruck", "Trashmaster", 
	"Stretch", "Manana", "Infernus", "Voodoo", "Pony", "Mule", "Cheetah", "Ambulance", "Leviathan", "Moonbeam", 
	"Esperanto", "Taxi", "Washington", "Bobcat", "Mr Whoopee", "BF Injection", "Hunter", "Premier", "Enforcer", 
	"Securicar", "Banshee", "Predator", "Bus", "Rhino", "Barracks", "Hotknife", "Trailer", "Previon", "Coach", 
	"Cabbie", "Stallion", "Rumpo", "RC Bandit", "Romero", "Packer", "Monster", "Admiral", "Squalo", "Seasparrow",
	"Pizzaboy", "Tram", "Trailer", "Turismo", "Speeder", "Reefer", "Tropic", "Flatbed", "Yankee", "Caddy", "Solair", 
	"Berkley's RC Van", "Skimmer", "PCJ-600", "Faggio", "Freeway", "RC Baron", "RC Raider", "Glendale", "Oceanic", 
	"Sanchez", "Sparrow", "Patriot", "Quad", "Coastguard", "Dinghy", "Hermes", "Sabre", "Rustler", "ZR-350", "Walton", 
	"Regina", "Comet", "BMX", "Burrito", "Camper", "Marquis", "Baggage", "Dozer", "Maverick", "News Chopper", "Rancher", 
	"FBI Rancher", "Virgo", "Greenwood", "Jetmax", "Hotring", "Sandking", "Blista", "Police Maverick", 
	"Boxville", "Benson", "Mesa", "RC Goblin", "Hotring-Racer", "Hotring-Racer", "Bloodring-Banger", "Rancher", 
	"Super-GT", "Elegant", "Journey", "Bike", "Mountain Bike", "Beagle", "Cropdust", "Stunt", "Tanker", "RoadTrain", 
	"Nebula", "Majestic", "Buccaneer", "Shamal", "Hydra", "FCR-900", "NRG-500", "HPV1000", "Cement Truck", "Tow Truck", 
	"Fortune", "Cadrona", "FBI Truck", "Willard", "Forklift", "Tractor", "Combine", "Feltzer", "Remington", "Slamvan", 
	"Blade", "Freight", "Streak", "Vortex", "Vincent", "Bullet", "Clover", "Sadler", "Firetruck", "Hustler", "Intruder", 
	"Primo", "Cargobob", "Tampa", "Sunrise", "Merit", "Utility", "Nevada", "Yosemite", "Windsor", "Monster Truck A", "Monster Truck B", 
	"Uranus", "Jester", "Sultan", "Stratum", "Elegy", "Raindance", "RC Tiger", "Flash", "Tahoma", "Savanna", "Bandito", 
	"Freight", "Trailer", "Kart", "Mower", "Duneride", "Sweeper", "Broadway", "Tornado", "AT-400", "DFT-30", 
	"Huntley", "Stafford", "BF-400", "Newsvan", "Tug", "Trailer", "Emperor", "Wayfarer", "Euros", "Hotdog", "Club", 
	"Trailer", "Trailer", "Andromada", "Dodo", "RC Cam", "Launch", "LSPD Car", "SFPD Car", "LVPD Car", 
	"Police Ranger", "Picador", "S.W.A.T. Van", "Alpha", "Phoenix", "Glendale", "Sadler", "Luggage Trailer", "Luggage Trailer", "Stair Trailer", 
	"Boxville", "Farm Plow", "Utility Trailer"
};

enum NeonOffset {
	Float:NeonX,
	Float:NeonY,
	Float:NeonZ
};

#define MAX_PRIVATE_VEHICLE 1800
#define MAX_PLAYER_VEHICLE 4
#define MAX_FUEL_FULL 1000

#define MAX_BAGASI_ITEMS 100

#define MAX_VEHICLE_NEON_SLOT						3
#define RED_NEON									18647
#define BLUE_NEON									18648
#define GREEN_NEON									18649
#define YELLOW_NEON									18650
#define PINK_NEON 									18651
#define WHITE_NEON									18652

enum e_VehCore
{
	Float:vCoreHealth,
	vCoreFuel,
	bool:vCoreLocked,
	vCoreDamage[4],
	Float:vSpeedLimit,
	bool:vUsedSL,
	vWorld,
	vInterior,
	bool:vIsBlink,
	bool:vIsDeath,
	vBlink,
	bool:vIsBodyUpgraded,
	bool:vIsBodyBroken,
	Float:vMaxHealth,

	bool:vIsRemoted,
	vRemotedType,
	vRemotedCount,

	STREAMER_TAG_OBJECT:pizzaBox[10]
};
new VehicleCore[MAX_VEHICLES][e_VehCore];

enum e_VehDetails
{
	pVehID, //id database
	pVehOwnerID,
	pVehModelID,
	pVehPrice,
	pVehLoanRemaining,
	pVehLoanInstallments,
	pVehLoanNextPayment,
	pVehLoanPayment,
	pVehParked,
	pVehFamGarage,
	pVehHouseGarage,
	pVehRentTime,
	pVehRental,
	pVehPlate[64],
	pVehPlateTime,
	Float:pVehHealth,
	bool:pVehLocked,
	pVehFuel,
	pVehMod[17],
	pVehDamage[4],
	Float:pVehPos[4],
	pVehNeon,
	pVehPaintjob,
	pVehColor1,
	pVehColor2,
	pVehWorld,
	pVehInterior,
	bool:pVehImpounded,
	pVehImpoundDuration,
	pVehImpoundFee,
	pVehImpoundReason[128],
	bool:pVehInsuranced,
	bool:pVehTireLocked,
	bool:pVehBodyUpgraded,
	bool:pVehBodyBroken,
	Float:pVehMaxHealth,
	
	//not save
	STREAMER_TAG_3D_TEXT_LABEL:pVehTireLockLabel,
	pVehToySelected,
	bool:pVehHandbraked,
	pVehPhysic
};
new bool:VehicleLoanPending[MAX_PLAYERS],
    VehicleLoanPendingOwner[MAX_PLAYERS],
    VehicleLoanPendingRemaining[MAX_PLAYERS],
    VehicleLoanPendingInstallments[MAX_PLAYERS],
    VehicleLoanPendingNextPayment[MAX_PLAYERS],
    VehicleLoanPendingPayment[MAX_PLAYERS];

new PlayerVehicle[MAX_PRIVATE_VEHICLE][e_VehDetails],
	Iterator:PvtVehicles<MAX_PRIVATE_VEHICLE + 1>;

enum e_vehiclebagasi
{
    vehicleBagasiID,
	vehicleBagasiVDBID,
    vehicleBagasiTemp[32],
    vehicleBagasiModel,
    vehicleBagasiQuant,

	//not save
	bool:vehicleBagasiExists
};
new VehicleBagasi[MAX_PRIVATE_VEHICLE][MAX_BAGASI_ITEMS][e_vehiclebagasi];

enum e_VehicleHolster
{
	vHolsterID,
	bool:vHolsterTaken,
	vHolsterWeaponID,
	vHolsterWeaponAmmo
};
new VehicleHolster[MAX_PRIVATE_VEHICLE][e_VehicleHolster][3];


IsStingerVehicle(vehicleid)
{
	if(IsAPlane(vehicleid) || IsAHelicopter(vehicleid) || IsABoat(vehicleid)) return false;
	return true;
}

IsABike(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 448, 461..463, 468, 521..523, 581, 586, 481, 509, 510: return 1;
    }
    return 0;
}

IsVehicleEmpty(vehicleid)
{
	for(new i=0; i<MAX_PLAYERS; i++)
	{
		if(IsPlayerInVehicle(i, vehicleid)) return 0;
	}
	return 1;
}

IsABoat(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595: return 1;
    }
    return 0;
}

IsLSPDVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_LSPD]) return 1;
	}
	return 0;
}

IsLSFDVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_LSFD]) return 1;
	}
	return 0;
}

IsSAGOVVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_SAGOV]) return 1;
	}
	return 0;
}


IsTexasVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_LOUNGE]) return 1;
	}
	return 0;
}

IsUberVehicle(vehicleid)
{
	foreach(new i : Player)
	{
		if(vehicleid == PlayerFactionVehicle[i][FACTION_UBER]) return 1;
	}
	return 0;
}

IsAPlane(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 460, 464, 476, 511, 512, 513, 519, 520, 553, 577, 592, 593: return 1;
    }
    return 0;
}

IsAHelicopter(vehicleid)
{
    switch (GetVehicleModel(vehicleid)) 
	{
        case 417, 425, 447, 465, 469, 487, 488, 497, 501, 548, 563: return 1;
    }
    return 0;
}

IsAUnique(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
		case 441, 449, 464, 465, 501, 537, 538: return 1;
	}
	return 0;
}


IsATruck(vehicleid)
{
	switch(GetVehicleModel(vehicleid))
	{
	    case 414, 455, 456, 498, 499, 609: return 1;
	    default: return 0;
	}

	return 0;
}

GetEmptyBackSeat(vehicleid)
{
	new bool:Taken[7], Seat, Seats;
	Seats = GetVehicleModelSeats(GetVehicleModel(vehicleid));
	for(new i=0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerInVehicle(i, vehicleid))
        {
            Seat = GetPlayerVehicleSeat(i);
			Taken[(Seat > 3) ? 3 : Seat] = true;
        }
    }

	for(new d; d < Seats; d++)
	{
        if(!Taken[d] && d != 0 && d != 1)
		{
			return d;
		}
	}
    return INVALID_SEAT_ID;
}

GetEmptySeat(vehicleid)
{
    new bool:Taken[7],Seat,Seats; // [4] ?
    Seats = GetVehicleModelSeats(GetVehicleModel(vehicleid));
    for(new i=0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerInVehicle(i, vehicleid))
        {
            Seat = GetPlayerVehicleSeat(i);
			Taken[(Seat > 3) ? 3 : Seat] = true;
        }
    }

    for(new d; d < Seats; d++)
	{
        if(!Taken[d] && d != 0)
		{
			return d;
		}
	}
    return INVALID_SEAT_ID;
}

GetVehiclePrice(modelid)
{
	new price;
	switch(modelid)
	{
		//light truck
		case 422: price = 8500; // Bobcat
		case 543: price = 6500; // Sadler
		case 478: price = 7000; // Walton
		case 554: price = 9500; // Yosemite
		case 600: price = 7800; // Picador

		//heavy truck
		case 414: price = 15000; // Mule
		case 455: price = 19000; // Flatbed
		case 456: price = 16000; // Yankee
		case 499: price = 17500; // Benson

		//SUV Wagon
		case 579: price = 19500; // Huntley
		case 400: price = 18000; // Landstalker
		case 404: price = 12000; // Perennial
		case 489: price = 17000; // Rancher
		case 479: price = 13000; // Regina
		case 458: price = 13500; // Solair
		case 418: price = 12500; // Moonbeam
		case 482: price = 16000; // Burrito
		case 459: price = 15000; // RC Van

		//motorbike
		case 462: price = 1500; // Faggio
		case 581: price = 3000; // BF-400
		case 521: price = 4900; // FCR-900
		case 461: price = 4000; // PCJ-600
		case 468: price = 3500; // Sanchez
		case 463: price = 4500; // Freeway
		case 586: price = 3800; // Wayfarer

		//lowrider
		case 536: price = 18500; // Blade
		case 575: price = 16000; // Broadway
		case 534: price = 18000; // Remington
		case 567: price = 19500; // Savanna
		case 412: price = 15500; // Voodoo
		case 576: price = 15000; // Tornado
		
		//two door
		case 549: price = 35000; // Tampa
		case 491: price = 34000; // Virgo
		case 480: price = 50000; // Comet
		case 442: price = 36000; // Romero
		case 439: price = 37000; // Stallion
		case 419: price = 34500; // Esperanto
		case 545: price = 42000; // Hustler
		case 602: price = 48000; // Alpha
		case 496: price = 38000; // Blista Compact
		case 401: price = 34000; // Bravura
		case 527: price = 36000; // Cadrona
		case 533: price = 39000; // Feltzer
		case 526: price = 38500; // Fortune
		case 410: price = 33000; // Manana
		case 436: price = 35500; // Previon
		case 542: price = 36500; // Clover
		case 475: price = 40000; // Sabre
		case 555: price = 39500; // Windsor
		case 518: price = 41000; // Buccaneer
		case 589: price = 45000; // Club
		case 474: price = 47000; // Hermes
		case 517: price = 37000; // Majestic
		case 500: price = 46000; // Mesa

		//four door
		case 445: price = 45000; // Admiral
		case 507: price = 46000; // Elegant
		case 492: price = 44000; // Greenwood
		case 585: price = 45000; // Emperor
		case 546: price = 43000; // Intruder
		case 551: price = 46000; // Merit
		case 516: price = 42000; // Nebula
		case 426: price = 55000; // Premier
		case 547: price = 43000; // Primo
		case 405: price = 50000; // Sentinel
		case 580: price = 52000; // Stafford
		case 550: price = 44000; // Sunrise
		case 566: price = 45000; // Tahoma
		case 540: price = 47000; // Vincent
		case 421: price = 50000; // Washington
		case 529: price = 42000; // Willard
		case 561: price = 65000; // Stratum
		case 560: price = 70000; // Sultan
		case 467: price = 43000; // Oceanic
		case 466: price = 41000; // Glendale
		default: price = 45000;
	}
	return price;
}
