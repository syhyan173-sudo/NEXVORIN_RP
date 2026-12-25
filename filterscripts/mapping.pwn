#define FILTERSCRIPT

#define SAMP_COMPAT
#include <open.mp>

#undef MAX_PLAYERS
#define MAX_PLAYERS	500

#include <streamer>

#include <YSI_Data/y_iterate>

#include "./mapping/ext/ext_clothesext.pwn"
#include "./mapping/ext/ext_electronic.pwn"
#include "./mapping/ext/ext_fleeca.pwn"
#include "./mapping/ext/ext_carsteal.pwn"
#include "./mapping/ext/ext_supermarket.pwn"
#include "./mapping/ext/ext_cityhall.pwn"
#include "./mapping/ext/ext_kanabisproc.pwn"
#include "./mapping/ext/ext_burgershot.pwn"
#include "./mapping/ext/ext_bennys.pwn"
#include "./mapping/ext/ext_hospital.pwn"
#include "./mapping/ext/ext_ammunation.pwn"
#include "./mapping/ext/ext_pombensin.pwn"
#include "./mapping/ext/ext_toll.pwn"
#include "./mapping/ext/ext_meth.pwn"
#include "./mapping/ext/ext_shortcut.pwn"
#include "./mapping/ext/ext_sidejob.pwn"
#include "./mapping/ext/ext_lspd.pwn"
#include "./mapping/ext/ext_lumberjack.pwn"
#include "./mapping/ext/ext_job.pwn"
#include "./mapping/ext/ext_uber.pwn"
#include "./mapping/ext/ext_badside.pwn"
#include "./mapping/ext/ext_modshop.pwn"
#include "./mapping/ext/ext_oilman.pwn"
#include "./mapping/ext/ext_basement.pwn"
#include "./mapping/ext/ext_garkot.pwn"
#include "./mapping/ext/ext_carnaval.pwn"
#include "./mapping/ext/ext_showroom.pwn"
#include "./mapping/ext/ext_konser.pwn"
#include "./mapping/ext/ext_environment.pwn"
#include "./mapping/ext/lunaris_chicago.pwn"

#include "./mapping/int/int_jobcenter.pwn"
#include "./mapping/int/int_jailooc.pwn"

#include "./mapping/int/int_badside.pwn"

#include "./mapping/int/int_house.pwn"
#include "./mapping/int/int_biz.pwn"
#include "./mapping/int/int_blackmarket.pwn"

#include "./mapping/int/int_tambang.pwn"
#include "./mapping/int/int_lspd.pwn"
#include "./mapping/int/int_motel.pwn"
#include "./mapping/int/int_amber.pwn"
#include "./mapping/int/int_rpschool.pwn"
#include "./mapping/int/int_basement.pwn"
#include "./mapping/int/int_casino.pwn"
#include "./mapping/int/int_ikea.pwn"
#include "./mapping/int/int_moneywash.pwn"
#include "./mapping/int/int_airport.pwn"

public OnPlayerConnect(playerid)
{
	RemoveVendingMachines(playerid);
	RemoveFleecaBuilding(playerid);
	RemoveSuperMarketBuilding(playerid);
	RemoveClothesBuilding(playerid);
	RemoveWalkotBuilding(playerid);
	RemoveKanabisProcBuilding(playerid);
	RemoveLSPDBuilding(playerid);
	RemoveBurgershotBuilding(playerid);
	RemoveModshopBuilding(playerid);

	RemoveMethBuilding(playerid);

	RemoveJobBuilding(playerid);


	RemoveGarkotBuilding(playerid);
	RemoveHospitalBuilding(playerid);
	RemoveCarnavalBuilding(playerid);
	RemoveShowroomBuilding(playerid);


	return 1;
}

RemoveVendingMachines(playerid)
{
	//basement casino
	RemoveBuildingForPlayer(playerid, 625, 556.210, -1500.390, 14.343, 0.250);
	RemoveBuildingForPlayer(playerid, 625, 556.210, -1516.780, 14.343, 0.250);
	RemoveBuildingForPlayer(playerid, 1346, 546.382, -1497.489, 14.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1346, 546.382, -1499.180, 14.804, 0.250);

	RemoveBuildingForPlayer(playerid, 1280, 159.335, -1794.589, 3.171, 0.250);

	//shortcut
	RemoveBuildingForPlayer(playerid, 1503, 1749.709, 776.437, 10.210, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 153.671, -1547.020, 12.140, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 133.647, -1581.130, 13.578, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 132.289, -1565.199, 12.125, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 162.522, -1569.930, 14.312, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 73.812, -1543.130, 7.531, 0.250);
	RemoveBuildingForPlayer(playerid, 1283, 93.210, -1517.630, 7.085, 0.250);

	RemoveBuildingForPlayer(playerid, 956, 1634.1487,-2238.2810,13.5077, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2480.9885,-1958.5117,13.5831, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 1729.7935,-1944.0087,13.5682, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2060.1099,-1898.4543,13.5538, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2325.8708,-1645.9584,14.8270, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 1153.9130,-1460.8893,15.7969, 20.0);
	RemoveBuildingForPlayer(playerid, 955,1788.3965,-1369.2336,15.7578, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2352.9939,-1357.1105,24.3984, 20.0);
	RemoveBuildingForPlayer(playerid, 1775, 2224.3235,-1153.0692,1025.7969, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2140.2566,-1161.7568,23.9922, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2154.1199,-1015.7635,62.8840, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 662.5665,-551.4142,16.3359, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 200.2010,-107.6401,1.5513, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2271.4666,-77.2104,26.5824, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 1278.5421,372.1057,19.5547, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 1929.5527,-1772.3136,13.5469, 20.0);

	//San Fierro
	RemoveBuildingForPlayer(playerid, 1302, -2419.5835,984.4185,45.2969, 20.0);
	RemoveBuildingForPlayer(playerid, 1209, -2419.5835,984.4185,45.2969, 20.0);
	RemoveBuildingForPlayer(playerid, 956, -2229.2075,287.2937,35.3203, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -1349.3947,493.1277,11.1953, 20.0);
	RemoveBuildingForPlayer(playerid, 956, -1349.3947,493.1277,11.1953, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -1981.6029,142.7232,27.6875, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2119.6245,-422.9411,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2097.3696,-397.5220,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2068.5593,-397.5223,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2039.8802,-397.5214,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2011.1403,-397.5225,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2005.7861,-490.8688,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2034.5267,-490.8681,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2063.1875,-490.8687,35.5313, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -2091.9780,-490.8684,35.5313, 20.0);

	//Las Venturas
	RemoveBuildingForPlayer(playerid, 956, -1455.1298,2592.4138,55.8359, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -252.9574,2598.9048,62.8582, 20.0);
	RemoveBuildingForPlayer(playerid, 956, -252.9574,2598.9048,62.8582, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 1398.7617,2223.3606,11.0234, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -862.9229,1537.4246,22.5870, 20.0);
	RemoveBuildingForPlayer(playerid, 955, -14.6146,1176.1738,19.5634, 20.0);
	RemoveBuildingForPlayer(playerid, 956, -75.2839,1227.5978,19.7360, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 1519.3328,1055.2075,10.8203, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 1659.5096,1722.1096,10.8281, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2086.5872,2071.4958,11.0579, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2319.9001,2532.0376,10.8203, 20.0);
	RemoveBuildingForPlayer(playerid, 955, 2503.2061,1244.5095,10.8203, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2845.9919,1294.2975,11.3906, 20.0);
	RemoveBuildingForPlayer(playerid, 956, 2647.699, 1129.660, 10.218, 0.250);

	RemoveBuildingForPlayer(playerid, 1775, 496.0843,-23.5310,1000.6797, 20.0);
	RemoveBuildingForPlayer(playerid, 1775, 501.1219,-2.1968,1000.6797, 20.0);
	RemoveBuildingForPlayer(playerid, 1776, 501.1219,-2.1968,1000.6797, 20.0);
	RemoveBuildingForPlayer(playerid, 1775, -19.2299,-57.0460,1003.5469, 20.0);
	RemoveBuildingForPlayer(playerid, 1776, -35.9012,-57.1345,1003.5469, 20.0);
	RemoveBuildingForPlayer(playerid, 1775, -17.0036,-90.9709,1003.5469, 20.0);
	RemoveBuildingForPlayer(playerid, 1776, -17.0036,-90.9709,1003.5469, 20.0);

	RemoveBuildingForPlayer(playerid, 1226, 452.000, -1772.729, 8.304, 0.250);
	RemoveBuildingForPlayer(playerid, 621, 436.062, -1787.569, -0.601, 0.250);
	RemoveBuildingForPlayer(playerid, 712, 442.679, -1787.479, 13.984, 0.250);
	RemoveBuildingForPlayer(playerid, 620, 448.890, -1785.979, 4.382, 0.250);
	RemoveBuildingForPlayer(playerid, 1297, 452.492, -1785.790, 7.726, 0.250);
	RemoveBuildingForPlayer(playerid, 17523, 2436.219, -1788.560, 15.023, 0.250);
	RemoveBuildingForPlayer(playerid, 17765, 2436.219, -1788.560, 15.023, 0.250);

	/* Chicago Ganton */
	RemoveBuildingForPlayer(playerid, 3584, 2314.820, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3695, 2314.820, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3584, 2282.989, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3695, 2282.989, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3584, 2239.929, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3695, 2239.929, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3584, 2352.719, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3695, 2352.719, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3584, 2387.820, -1790.699, 17.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3695, 2387.820, -1790.699, 17.007, 0.250);

	/* Chicago Grove */
	RemoveBuildingForPlayer(playerid, 3556, 2363.040, -1638.760, 15.320, 0.250);
	RemoveBuildingForPlayer(playerid, 3561, 2363.040, -1638.760, 15.320, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2359.229, -1648.880, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2356.510, -1646.310, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2369.040, -1646.270, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2366.360, -1648.880, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2381.600, -1646.300, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2389.780, -1648.880, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 3648, 2394.520, -1640.510, 15.148, 0.250);
	RemoveBuildingForPlayer(playerid, 3647, 2394.520, -1640.510, 15.148, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2398.199, -1648.949, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2400.949, -1646.300, 13.804, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2406.250, -1646.300, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2408.949, -1648.839, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2419.479, -1648.839, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2422.070, -1646.300, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2422.070, -1641.030, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 1468, 2422.070, -1635.760, 13.812, 0.250);
	RemoveBuildingForPlayer(playerid, 3649, 2412.590, -1640.199, 14.851, 0.250);
	RemoveBuildingForPlayer(playerid, 3654, 2412.590, -1640.199, 14.851, 0.250);
	RemoveBuildingForPlayer(playerid, 3556, 2408.810, -1679.319, 15.343, 0.250);
	RemoveBuildingForPlayer(playerid, 3561, 2408.810, -1679.319, 15.343, 0.250);
	RemoveBuildingForPlayer(playerid, 3582, 2384.800, -1680.380, 16.312, 0.250);
	RemoveBuildingForPlayer(playerid, 3562, 2384.800, -1680.380, 16.312, 0.250);
	RemoveBuildingForPlayer(playerid, 3649, 2369.550, -1681.930, 15.007, 0.250);
	RemoveBuildingForPlayer(playerid, 3654, 2369.550, -1681.930, 15.007, 0.250);
	RemoveBuildingForPlayer(playerid, 620, 2367.600, -1706.290, 11.289, 0.250);
	RemoveBuildingForPlayer(playerid, 3558, 2384.949, -1708.770, 15.507, 0.250);
	RemoveBuildingForPlayer(playerid, 3559, 2384.949, -1708.770, 15.507, 0.250);
	RemoveBuildingForPlayer(playerid, 17934, 2401.270, -1708.380, 14.976, 0.250);
	RemoveBuildingForPlayer(playerid, 17935, 2401.270, -1708.380, 14.976, 0.250);
	RemoveBuildingForPlayer(playerid, 645, 2393.610, -1686.479, 13.195, 0.250);
	RemoveBuildingForPlayer(playerid, 1230, 2415.199, -1653.130, 12.679, 0.250);
}

public OnPlayerDisconnect(playerid, reason)
{
	return 1;
}

public OnFilterScriptExit()
{
	DestroyAllDynamicObjects();
	DestroyAllDynamicPickups();
	DestroyAllDynamicCPs();
	DestroyAllDynamicRaceCPs();
	DestroyAllDynamicMapIcons();
	DestroyAllDynamic3DTextLabels();
	DestroyAllDynamicAreas();
	return 1;
}

#define MAP_INIT_STEP_MS 25
#define MAP_INIT_STEPS 47

static g_MapInitStep = 0;

forward MapInitStep();
public MapInitStep()
{
	switch(g_MapInitStep)
	{
		case 0: CreateUberExt();
		case 1: CreateCarstealExt();
		case 2: CreateFleecaExt();
		case 3: CreateElectroExt();
		case 4: CreateSuperMarketExt();
		case 5: CreateClothesExt();
		case 6: CreateWalkotExt();
		case 7: CreateKanabisProcExt();
		case 8: CreateBurgershotExt();
		case 9: CreateBennysExt();
		case 10: CreateHospitalExt();
		case 11: CreateAmmunationExt();
		case 12: CreatePomBensinExt();
		case 13: CreateSMBToll();
		case 14: CreateMethExt();
		case 15: CreateShortcutExt();
		case 16: CreateSidejobExt();
		case 17: CreateLSPDExt();
		case 18: CreateLumberjackExt();
		case 19: CreateJobExt();
		case 20: CreateModshopExt();
		case 21: CreateOilmanExt();
		case 22: CreateBasementExt();
		case 23: CreateGarkotExt();
		case 24: CreateCarnavalExt();
		case 25: CreateShowroomExt();
		case 26: CreateChicageMap();
		case 27: CreateKonserExt();
		case 28: CreateEnvironmentExt();
		case 29: CreateIkeaInt();
		case 30: CreateAmberInt();
		case 31: CreateJobCenterInt();
		case 32: CreateJailOOCInt();
		case 33: CreateHouseStandardInt();
		case 34: CreateHouseKontemInt();
		case 35: CreateHouseModernInt();
		case 36: CreateCustomHouseInt();
		case 37: CreateBizInt();
		case 38: CreateBlackmarketInt();
		case 39: CreateTambangInt();
		case 40: CreateLSPDInt();
		case 41: CreateMotelInt();
		case 42: CreateRPSchoolInt();
		case 43: CreateBasementInt();
		case 44: CreateCasinoInt();
		case 45: CreateMoneywashInt();
		case 46: CreateAirportLSInt();
	}

	if(++g_MapInitStep < MAP_INIT_STEPS)
	{
		SetTimer("MapInitStep", MAP_INIT_STEP_MS, false);
	}
	else
	{
		print("[mapping] Map init finished.");
	}
	return 1;
}

public OnFilterScriptInit()
{
	Streamer_ToggleChunkStream(1);
	Streamer_SetChunkSize(STREAMER_TYPE_OBJECT, 100);
	Streamer_SetTickRate(50);

	foreach(new i : Player) if(IsPlayerConnected(i))
	{
		Streamer_DestroyAllVisibleItems(i, 0);
	}
	Streamer_VisibleItems(STREAMER_TYPE_OBJECT, 1000);

	g_MapInitStep = 0;
	SetTimer("MapInitStep", MAP_INIT_STEP_MS, false);
	return 1;
}
