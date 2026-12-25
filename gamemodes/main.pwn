/*
	GM CEF
*/
#pragma semicolon 1
#define CGEN_MEMORY 40000
#define YSI_NO_HEAP_MALLOC

#include <open.mp>
#include <sampx>
#include <sampx_char>
#include <sscanf2>
#include <streamer>
#include <a_mysql>
#include <strlib>
#include <samp_bcrypt>
#include <TimestampToDate>
#include <garageblock>

#include <YSI_Server/y_colours>
#include <YSI_Visual/y_commands>
#include <YSI_Coding/y_inline>
#include <YSI_Extra/y_inline_timers>
#include <YSI_Extra/y_inline_mysql>
#include <YSI_Coding/y_timers>
#include <YSI_Data/y_iterate>
#include <YSI_Server/y_flooding>
#include <YSI_Coding/y_hooks>

static stock g_SprintfBuf[256];

stock YSI_sprintf_do(const fmat[], GLOBAL_TAG_TYPES:...)
{
	format(g_SprintfBuf, sizeof (g_SprintfBuf), fmat, ___(1));
	return 0;
}
stock YSI_sprintf_get(unused)
{
	#pragma unused unused
	return g_SprintfBuf;
}
#define sprintf(%0) YSI_sprintf_get(YSI_sprintf_do(%0))

#include <textdraw-streamer>
#include <mSelection>
#include <progress2>
#include <geoiplite>
#include <dini>
#include <EVF2>

#define DIALOG_CEF_HOOK
#include <easyDialog>
#include <screen-colour-fader>

new bool:FactionVehHasCallsign[MAX_VEHICLES];

HOOKED_DestroyVehicle(&vehicleid)
{
    if(Iter_Contains(Vehicle, vehicleid))
    {
        CallLocalFunction("OnVehicleDestroyed", "i", vehicleid);

		FactionVehHasCallsign[vehicleid] = false;
		DestroyFactVehToys(vehicleid);

		DisableVehicleSpeedCap(vehicleid);

		new tersi = Vehicle_GetIterID(vehicleid);
		if(tersi != -1)
		{
			DestroyVehicleToys(tersi);
		}
        DestroyVehicle(vehicleid);
    }
	
    vehicleid = INVALID_VEHICLE_ID;
}

#if defined _ALS_DestroyVehicle
	#undef DestroyVehicle
#else
	#define _ALS_DestroyVehicle
#endif
#define DestroyVehicle HOOKED_DestroyVehicle

//files modular
#include "utils/utils"

//kendaraan admin
enum __serverInfo
{
	adminV[MAX_ADMIN_VEHICLES],
	bool:pNameTagShown,
	bool:Maintenance,
	MTTime,
	g_AdvertSentPublic,
	g_TotalAdverts,
	g_ComponentPrice,
	g_ComponentStock,

	bool:HalloweenEvent,
	bool:WinterEvent,

	bool:ShopRobberyOngoing,
	ShopRobberyCooldown,

	GInsuTime,

	bool:KonserStarted,
	KonserMusicLink[144],

	PDBCDJLink[144]
};
new GM[__serverInfo];

/* Enums */
enum e_player_data
{
	pID,
	pUCP[22],
	pRegisterDate[50],
	pLastLogin[50],
	pSSN,
	pName[MAX_PLAYER_NAME + 1],

	pBodyHeight,
	pBodyWeight,

	pAdminname[MAX_PLAYER_NAME + 1],
	pIP[16 + 1],
	pAdmin,
	bool:pApprentice,
	bool:pSteward,
	pStewardTime,
	pLevel,
	Float:pPos[4],
	Float:pHealth,
	Float:pArmor,
	pDirtyMoney,
	pMoney,
	pBankMoney,
	pBankNumber,
	pCasinoChip,
	pWorld,
	pInterior,
	pSkin,
	pUniform,
	pUsingClothes,
	pBirthday[50],
	pOrigin[64],
	pGender,
	pJob,
	pFightingStyle,
	
	bool:pGVL1Lic,
	pGVL1LicTime,

	bool:pGVL2Lic,
	pGVL2LicTime,

	bool:pMBLic,
	pMBLicTime,

	bool:pBLic,
	pBLicTime,

	bool:pAir1Lic,
	pAir1LicTime,

	bool:pAir2Lic,
	pAir2LicTime,

	bool:pFirearmLic,
	pFirearmLicTime,

	bool:pHuntingLic,
	pHuntingLicTime,

	//warn
	pWarn,

	//faction
	pFaction,
	pFactionRank,
	pBadge,

	bool:pOnDuty,

	//family
	pFamily,
	pFamilyRank,

	//arrest IC
	bool:pArrested,
	pArrestTime,

    pGivenComServBy,
    pGiveComServTo,
    pTotalComServed,
    pHowMuchComServing,
    bool:pCommunityService,

	//VIP
	pVIP,
	pVIPTime,

	//knock
	bool:pKnockdown,
	pKnockdownTime,
	bool:pComma,

	pInDoor,
	pInHouse,
	pInBiz,
	pInGas,
	pInStone,
	pInTree,
	pInWs,

	//lapar haus
	pHunger,
	pThirst,
	pStress,

	pXmasGiftTime,

	//map setting
    Float:pRenderSetting,

	bool:pHasKTP,
	pKTPTime,
	bool:pEarphone,
	bool:pBoombox,
	bool:pHasHuntingRifle,

	pHasGudangID,
	pGudangRentTime,

	//phone
	pContact,
	phoneShown,
	phoneCallingTime,
	bool:phoneDurringConversation,
	bool:phoneAirplaneMode,
	bool:phoneIncomingCall,
	phoneCallingWithPlayerID,
	phoneCallRingtone[128],
	pOpenPhone,
	pShareContact,
	pNewbieLeft,
	pDelayYellowPage,
	pDelayTwitter,
	bool: CurrentlyReadYellow,

	//starterpack
	bool:pHasStarterpack,

	//delays
	pMowingSidejobDelay,
	pSweeperSidejobDelay,
	pForkliftSidejobDelay,
	pTrashCollectorDelay,
	pPizzaSidejobDelay,
	pTaxMinute,

	//shared key
	pHouseSharedID,

	bool:pTutorialPassed,

	pHours,
	pMinutes,
	pSeconds,

	pPaycheckIndex,
	
	pSlipSalary,

	pWaterInBucket,
	
	//NOT SAVE
	pTempChip,

	bool:pBuckledOn,

	bool:pBlindfolded,

	bool:pIsFallFromInterior,
	pEditModshopStatus,
	
	bool:pLivestreamMode,
	pLivestreamTitle[144],

	pHoldingCrateType,
	bool:pHoldingSledge,
	pHoldingOreType,

	bool:pFlareUsed,
	STREAMER_TAG_OBJECT:pFlareObjid,
	STREAMER_TAG_MAP_ICON:pFlareIcon[MAX_PLAYERS],

	STREAMER_TAG_MAP_ICON:pSignalIcon,
	
	bool:pUsingJoint,

	pESharedType,
	pESharedOfferer,
	
	bool:pDuringUseLocalMedic,

	pDelayKnockdownSignalSent,

	bool:pToggleNameID,
	STREAMER_TAG_3D_TEXT_LABEL:pNameIDLabel[MAX_PLAYERS],

	pRaceEventStep,

	bool:pHoldingSkate,
	bool:pSkating,

	bool:pHoldFlashlight,
	bool:pFlashlightOn,

	pCountry[MAX_COUNTRY_LENGTH],
	pCity[MAX_CITY_LENGTH],

	pTypeDisphone,
	bool:pUsedDisphone,
	pWaitingDisphone,
	STREAMER_TAG_OBJECT:pDTOObject,
	STREAMER_TAG_3D_TEXT_LABEL:pDTOLabel,

	STREAMER_TAG_RACE_CP:UberRCP,

	pAppearance[144],

	pEatingIndexID,
	pEatingStep,
	pDrinkingStep,

	bool:pTortured,
	bool:pTeleported,
	
	pAdvertDelay,
	
	//AFK check
    bool:pIsAFK,
    pAFKCount,
    pAFKTime,
    pAFKNumb,
    Float:afkx,
    Float:afky,
    Float:afkz,

	bool:pEatingDrinking,
	STREAMER_TAG_OBJECT:PoliceConeObjid,

    STREAMER_TAG_OBJECT:PoliceSpikeObjid,
    STREAMER_TAG_AREA:PoliceSpikeArea,

    STREAMER_TAG_OBJECT:PoliceRoadblockObjid,
	bool:LSFDDuringReviving,

	pAccDeathTime,
	pStuckRequest,
	pStuckWaiting,

	pVersion[24],

	bool:pVoted,
	
	bool:pInEvent,
	bool:pShowFooter,
	pFooterTimer,

	bool:pKillEffectTDShown,
	pKillEffectTimer,

	bool:pShowWarnTD,
	pWarnTDTimer,

	pQBRobbery,
	pABRobbery[128],

	pACWarns,

	bool:pHasArmor,
	bool:pArmorEmpty,

	pDragOffer,
	
	bool:pMenuShowed,
	bool:pTurningEngine,

	pIdlingTime,
	Float:idlex,
	Float:idley,
	Float:idlez,

	bool:pHiddenAdmin,

	pDuringConsficatingMeat,
	
	pSideJob,

	pMechTempComp1,
	pMechTempComp2,

	bool:pIsSmoking,
	bool:pIsSmokeBlowing,
	pSmokedTimes,

	p911Hotline,
	pMekHotline,
	pPdgHotline,
	pDinarHotline,
	pPemdaHotline,

	bool:pTaser,
	pTazedTime,
	bool:pUseBeanbag,
	pBeanbagTime,
	bool:pTackleEnable,
	pTackleTime,

	pStressedTime,

	LoginAttempts,
	
	bool:IsLoggedIn,

	bool:pHasSharedGPS,
	STREAMER_TAG_MAP_ICON:pSharedGPSIcon,

	STREAMER_TAG_MAP_ICON:g_CarstealIcon[MAX_PLAYERS],

	//report ask
	pAskTime,
	pReportTime,

	DraggingID,
	pGetDraggedBy,
	bool:pDetained,

	//hbe
	pHungerTime,
	pThirstTime,
	pStressTime,

	bool: pCuffed,
	bool: pTied,
	
	STREAMER_TAG_3D_TEXT_LABEL:pAdoTag,
	bool: pAdoActive,

	bool:pSpawned,
	pChar,

	//animchat
    bool:pChatAnim,

	//freeze
	bool:pFreeze,

	bool:pShowNotifBox,

	//activity
	Float:pActivityTime,
	Float:pInfoTimeTD,
	Float:pSuccessTimeTD,
	Float:pErrorTimeTD,
	Float:pSyntaxTimeTD,
	Float:pWarningTimeTD,

	//robbery
	bool:pDuringRobbery,
	pInRobberyID,
	STREAMER_TAG_MAP_ICON:pSignalRobberyIcon[MAX_PLAYERS],

	bool:pDuringBRobbery,

	//carsteal
	bool:pDuringCarsteal,
	STREAMER_TAG_3D_TEXT_LABEL:pCarstealLabel,
	STREAMER_TAG_3D_TEXT_LABEL:pCarstealLabelPart,
	bool:pCarstealHoldingPart,
	STREAMER_TAG_CP:pCarstealStoringCP,

	//toys
	pToySelected,
	bool:pIsToyInsertedOnMysql,

	EditingModshopSlotID,

	//blackjack id
	EditingTableBJID,
	
	//newspaper stand
	EditingNewsStandID,
	
	//vending
	EditingVendingID,

	//craft table
	EditingCraftTableID,

	//graffitti
	EditingGraffitiID,
	
	//tree
	EditingTreeID,
	
	//ore
	EditingOreID,
	
	//xmas
	EditingXmasTreeID,

	//rsign
	EditingRSignID,

	//speed cam
	EditingSCamID,

	//garbage
	EditingGarbageID,

	//fivem label
	EditingFLabelID,

	//weed editing
	EditingKanabisID,

	//robbery editing
	EditingRobberyID,

	//button
	EditingButton,
	EditingButtonID,

	//atm
	EditingAtmID,

	//deer
	EditingDeerID,

	pSpec,
	bool:pSPY,

	//admin
	bool: pAdminDuty,

	bool: pIsUsingUniform,

	//counting item
	pCountingValue,
	
	//garkot check
	pInGarkot,

	pInRent,

	//rusun check
	pInRusun,

	//gudang check
	pInGudang,

	//weed check
	pInCannabis,

	//plant check
	pInPlant,

	//inventory system
	pSelectItem,
	pSelectInv,
	pInventTargetID,
	pItemQuantity,

	//gps
	bool:pUsingGPS,
	
	//refuel
	bool:pDuringRefueling,
	bool:pHoldingFuelCan,
	pRefuelingPrice,

	//playertimer

	AntiBHOP,

	//atm temp
	pTempTransferID,
	pTempSellerID,
	pTempSellPrice,
	pTempSellIterID,

	pTempSQLFactMemberID,
	pTempSQLFactRank,
	pTempSQLImpoundID,
	pTempSQLImpoundVID,

	pTempValue,
	pTempValue2,

	//temp veh
	pTempVehID,
	pTempVehIterID,
	STREAMER_TAG_RACE_CP:pGPSCP,
	STREAMER_TAG_RACE_CP:pCarstealRCP,
	bool:pCharSelected,
	pPumpkins,
	//ws
	pMenuType,
	//relation
	pPartnerID,
	pStatus,
	pPartnerDate,
	pPartnerName[MAX_PLAYER_NAME],
	//tolkontol
	pSaldoEToll,
	//bodypart
	Float:pBodyPart[7],
	Float:pDrugAddiction,
	Float:pFever,

	STREAMER_TAG_ACTOR:pTreatActor
};

new AccountData[MAX_PLAYERS][e_player_data];

new gpsZone;

#include "core/gmcore"

#define LONGCALL_STARTUP_US		(120 * 1000 * 1000)
#define LONGCALL_STARTUP_MS		60000
#define LONGCALL_RUNTIME_US		(250 * 1000)

forward LongCall_Normalize();
public LongCall_Normalize()
{
	new usTime = LONGCALL_RUNTIME_US;
	Server_SetLongCallTime(usTime);
	Server_RestartLongCall();
	return 1;
}

public OnCodeInit()
{
	new usTime = LONGCALL_STARTUP_US;
	Server_SetLongCallTime(usTime);
	return 1;
}

hook OnGameModeInit()
{
	SetTimer("LongCall_Normalize", LONGCALL_STARTUP_MS, false);
	return 1;
}

main()
{
	print("|----------------------------------|");
	print("| Nexvorin Roleplay | A4-RC-Version |");
	print("|----------------------------------|");
}

public OnGameModeInit()
{
	Database_Connect();

	SetWorldTime(WorldTime);
	SetWeather(WorldWeather);

	mysql_tquery(g_SQL, "SELECT * FROM `doors`", "LoadDoors");
	mysql_tquery(g_SQL, "SELECT * FROM `garbages`", "LoadGarbages");
	mysql_tquery(g_SQL, "SELECT * FROM `shops`", "LoadShops");
	mysql_tquery(g_SQL, "SELECT * FROM `biz`", "LoadBizes");
	mysql_tquery(g_SQL, "SELECT * FROM `fivem_labels`", "LoadFivemLabelText");
	mysql_tquery(g_SQL, "SELECT * FROM `public_garages`", "LoadPublicGarages");
	mysql_tquery(g_SQL, "SELECT * FROM `rentals`", "LoadRentals");
	mysql_tquery(g_SQL, "SELECT * FROM `actors`", "LoadActors");
	mysql_tquery(g_SQL, "SELECT * FROM `atms`", "LoadAtms");
	mysql_tquery(g_SQL, "SELECT * FROM `bankpoints`", "LoadBankPoints");
	mysql_tquery(g_SQL, "SELECT * FROM `vendings`", "LoadVendings");
	mysql_tquery(g_SQL, "SELECT * FROM `robberies`", "LoadRobberies");
	mysql_tquery(g_SQL, "SELECT * FROM `mapicons`", "LoadMapIcons");
	mysql_tquery(g_SQL, "SELECT * FROM `houses`", "LoadHouses");
	mysql_tquery(g_SQL, "SELECT * FROM `rusun`", "LoadRusun");
	mysql_tquery(g_SQL, "SELECT * FROM `gudang`", "LoadGudang");
	mysql_tquery(g_SQL, "SELECT * FROM `basement`", "LoadBasement");
	mysql_tquery(g_SQL, "SELECT * FROM `buttons`", "LoadButtons");
	mysql_tquery(g_SQL, "SELECT * FROM `kanabis`", "LoadKanabis");
	mysql_tquery(g_SQL, "SELECT * FROM `dynamic_deer`", "LoadDeers");
	mysql_tquery(g_SQL, "SELECT * FROM `xmas_trees`", "LoadXmasTrees");
	mysql_tquery(g_SQL, "SELECT * FROM `families`", "LoadFamilies");
	mysql_tquery(g_SQL, "SELECT * FROM `dropped_items`", "LoadDropped");
	mysql_tquery(g_SQL, "SELECT * FROM `lockers`", "LoadLockers");
	mysql_tquery(g_SQL, "SELECT * FROM `armouries`", "LoadArmouries");
	mysql_tquery(g_SQL, "SELECT * FROM `vaults`", "LoadVaults");
	mysql_tquery(g_SQL, "SELECT * FROM `faction_garages`", "LoadFGarages");
	mysql_tquery(g_SQL, "SELECT * FROM `roadsigns`", "LoadRSign");
	mysql_tquery(g_SQL, "SELECT * FROM `speedcam`", "LoadSpeedCam");
	mysql_tquery(g_SQL, "SELECT * FROM `server_tags`", "LoadGraffities");
	mysql_tquery(g_SQL, "SELECT * FROM `faction_brankas`", "LoadFactionBrankas");
	mysql_tquery(g_SQL, "SELECT * FROM `badside_brankas`", "LoadBadsideBrankas");
	mysql_tquery(g_SQL, "SELECT * FROM `bj_tables`", "LoadBJTables");
	mysql_tquery(g_SQL, "SELECT * FROM `stuffs`", "LoadServerStuffs");
	mysql_tquery(g_SQL, "SELECT * FROM `farmplants`", "LoadFarmPlants");
	mysql_tquery(g_SQL, "SELECT * FROM `workshop`", "Workshop_Load");
	mysql_tquery(g_SQL, "SELECT * FROM `workshop_brankas`", "LoadWorkshopBrankas");
	GarageCefCreateTable();
	CustomChar_Init();
	CustomChar_CreateTables();

	new gmtxt[128];
	format(gmtxt, sizeof(gmtxt), "name %s", TEXT_HOSTNAME);
	SendRconCommand(gmtxt);
	format(gmtxt, sizeof(gmtxt), "%s", TEXT_GAMEMODE);
	SetGameModeText(gmtxt);
	format(gmtxt, sizeof(gmtxt), "website %s", TEXT_WEBURL);
	SendRconCommand(gmtxt);
	format(gmtxt, sizeof(gmtxt), "language %s", TEXT_LANGUAGE);
	SendRconCommand(gmtxt);
	SendRconCommand("game.map San Andreas");
	ManualVehicleEngineAndLights();
	EnableStuntBonusForAll(false);
	AllowInteriorWeapons(true);
	DisableInteriorEnterExits();
	LimitPlayerMarkerRadius(15.0);
	ShowNameTags(false);
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
	SetMaxConnections(3, e_FLOOD_ACTION_FBAN);
	
	BlockGarages();
	
	CreateInfoTextdraw();
	
	CreateAnnounceUI();
	CreateHudUI();

	CreateLockerRoomTD();
	
	CreateDocsUI();
	PhoneWaCreateTables();
	PhoneUberCreateTables();
	PhoneXCreateTables();


	CreateShopCefUIs();

	CreateRadioVoiceTD();


	CreateStressTD();

	CreateRadialUI();
	CreateTargetUI();
	CreateCharSpawnUI();
	CreateAuthUI();
	CreatePhoneUI();
	CreateSpeedoUI();
	CreateProgressBarUI();
	CreateCompassUI();
	CreateInsuranceUI();
	CreateKnockUI();
	CreateSettingHudUI();
	CreateNotifyUI();
	NotifCamCreate();

	CreateWarningUI();
	CreateBanUI();

	CreateModshopCefUI();
	CreateModifCefUI();

	CreateBlackjackTD();

	CreateTollCefUI();

	CreateEmotesTD();

	CreateJobCenterTD();
	CreateJobMixTD();

	CreateALPRTD();
	CreateDashboardTD();
	CreateMDTTD();


	for(new i; i < MAX_ADMIN_VEHICLES; i++)
	{
		DestroyVehicle(GM[adminV][i]);
		GM[adminV][i] = INVALID_VEHICLE_ID;
	}
	
	GM[Maintenance] = false;
	GM[MTTime] = 0;
	GM[HalloweenEvent] = false;
	GM[WinterEvent] = false;
	
	GM[ShopRobberyOngoing] = false;
	GM[ShopRobberyCooldown] = 0;
	ResetEvent();

	ObjRSign = LoadModelSelectionMenu("objrsign.txt");
	ModshopModel = LoadModelSelectionMenu("vtoylist.txt");

	if(gpsZone != INVALID_GANG_ZONE)
    {
        GangZoneDestroy(gpsZone);
        gpsZone = INVALID_GANG_ZONE;
    }

    gpsZone = GangZoneCreate(-20000.0000, -20000.0000, 20000.0000, 20000.0000);
	return 1;
}

public OnGameModeExit()
{
	foreach(new id : FarmPlants) if(id != INVALID_ITERATOR_SLOT)
	{
		FarmPlant_Save(id);
	}
	
	foreach(new plyid : Player)
	{
		if(!IsPlayerConnected(plyid))
		{
			OnPlayerDisconnect(plyid, 1);
		}
	}
	mysql_close(g_SQL);
	return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
	if(killerid >= 0 && killerid < MAX_PLAYERS && (!AccountData[killerid][IsLoggedIn] || !AccountData[killerid][pSpawned])) return Kick(killerid);
	foreach(new i : Player)
	{
		if(vehicleid == EventVehicle[i])
		{
			DestroyVehicle(EventVehicle[i]);
			
			ResetPlayerWeapons(i);

			if(Iter_Contains(EvBlueTeam, i))
				Iter_Remove(EvBlueTeam, i);
			
			if(Iter_Contains(EvRedTeam, i))
				Iter_Remove(EvRedTeam, i);

			if(Iter_Contains(EvHumanTeam, i))
				Iter_Remove(EvHumanTeam, i);
			
			if(Iter_Contains(EvZombieTeam, i))
				Iter_Remove(EvZombieTeam, i);
			
			if(Iter_Contains(InEvent, i))
				Iter_Remove(InEvent, i);

			LeaveEvent(i);

			SendClientMessage(i, -1, "[OOC Event] Anda dieleminasi dari event karena merusakkan kendaraan.");

			foreach(new a : InEvent)
			{
				SendClientMessageEx(a, X11_YELLOW, "[OOC Event] "RED"%s "YELLOW"got wrecked.", AccountData[i][pName]);
			}
		}
	}
	
	foreach(new vid : PvtVehicles)
	{
		if(vehicleid == PlayerVehicle[vid][pVehPhysic])
		{
			SendClientMessageEx(GetVehicleOwnerID(vid), -1, "Kendaraan "CYAN"%s "WHITE"milikmu dihancurkan oleh "YELLOW"%s(%d).", GetVehicleModelName(GetVehicleModel(PlayerVehicle[vid][pVehPhysic])), AccountData[killerid][pName], killerid);
			
			if(IsVehicleInWater(PlayerVehicle[vid][pVehPhysic]))
            {
                PlayerVehicle[vid][pVehInsuranced] = true;
            }
            else 
            {
				PlayerVehicle[vid][pVehInsuranced] = false;
            }
		}
	}
	
	if(IsVehicleInWater(vehicleid))
	{
		VehicleCore[vehicleid][vIsDeath] = true;
	}
	else
	{
		VehicleCore[vehicleid][vIsDeath] = false;
	}
	return 1;
}

public OnVehicleDestroyed(vehicleid)
{
	return 1;
}

public e_COMMAND_ERRORS:OnPlayerCommandReceived(playerid, cmdtext[], e_COMMAND_ERRORS:success)
{
	if (GetTickCount() - AC_CMDSpamTime[playerid] < 777)
    {
		ShowTDN(playerid, NOTIFICATION_ERROR, "Mohon tunggu, jangan spam command!");
		Command_SetDeniedReturn(true);
		return COMMAND_DENIED;
	}

	AC_CMDSpamTime[playerid] = GetTickCount();

	if(strfind(cmdtext, "tb.", true) != -1)
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion TrollBoss!");
        KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	if(!strcmp(cmdtext, "/tr", true))
    {
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cheat Slap!");
        KickEx(playerid);
        Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
    }

	else if(!strcmp(cmdtext, "/menu", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cleo Menu!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/invisible", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Invisible!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/invis", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Invisible!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/marker", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Marker Teleport!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/rem", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion REM.cs!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/fcrash", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Crasher.luac!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/fspawn", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion FSpawn.cs!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/be", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion FSpawn.cs!");
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/xray", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Wallhack!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/kill", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Kill.cs!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/gunspawn", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Gun Spawn!");
		SetWeapons(playerid);
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/whack", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Gun Spawn!");
		SetWeapons(playerid);
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/dgun", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Gun Spawn!");
		SetWeapons(playerid);
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/pgun", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Gun Spawn!");
		SetWeapons(playerid);
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/xgun", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Gun Spawn!");
		SetWeapons(playerid);
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/skema", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Skema!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/sekema", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Skema!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/cboom", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion CBoom!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/fdeath", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Death/Fake Kill!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/fkill", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Death/Fake Kill!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/intoarce", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cheat Troll!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/co", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cheat Troll!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/zboara", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cheat Troll!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/bubule", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Cheat Troll!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/reconnect", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Client!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/recon", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Client!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/name", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Client!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/connect", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Client!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/disconnect", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Client!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/massban", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Massive Ban!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/massiveban", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Massive Ban!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/maprecord", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Map Stealer!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	else if(!strcmp(cmdtext, "/mapinfo", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Map Stealer!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}
	
	else if(!strcmp(cmdtext, "/mapsave", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Map Stealer!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/mapstealer", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Map Stealer!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	else if(!strcmp(cmdtext, "/mapsteal", true))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Map Stealer!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

	if(success != COMMAND_OK)
    {
		ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Perintah tidak diketahui '%s' gunakan '/help' untuk info lanjut!", cmdtext));
		Command_SetDeniedReturn(true);
        return COMMAND_OK;
    }

	if(!AVC_PConnected[playerid])
	{
        SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server due to access CMD without logged in!");
		KickEx(playerid);
		Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
	}

    if(!AccountData[playerid][IsLoggedIn])
    {
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus login atau spawn sebelum menggunakan CMD!");
        Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
    }
	
    if(!AccountData[playerid][pSpawned])
    {
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus login atau spawn sebelum menggunakan CMD!");
        Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
    }

    if(AccountData[playerid][pActivityTime] != 0)
    {
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang melakukan sesuatu, mohon tunggu!");
        Command_SetDeniedReturn(true);
        return COMMAND_DENIED;
    }
    return COMMAND_OK;
}

public OnIncomingConnection(playerid, ip_address[], port)
{
	if(IsPlayerNPC(playerid)) 
	{
        Ban(playerid);
    }
	return 1;
}

public OnPlayerConnect(playerid)
{

	g_MysqlRaceCheck[playerid]++;

	if(IsPlayerNPC(playerid)) 
	{
        Ban(playerid);
        return 0;
    }
	
	ResetVariables(playerid);

	CreateInfoTextDrawPlayer(playerid);


	CreateProgressBarTD(playerid);

	CreateRobberyTD(playerid);
	CreateRadioVoiceInfoTD(playerid);
	CreateRadioVoiceFreqTD(playerid);


	CreateFooterTD(playerid);


	CreateEmotesPTD(playerid);

	CreatePlayerJMixTD(playerid);

	CreateInvoiceTD(playerid);
	CreateALPRPTD(playerid);
	CreateDashboardPTD(playerid);
	CreateMDTPTD(playerid);

	CreateRelationTD(playerid);

	CreateAmmoTD(playerid);

	CreateBodyConditionTD(playerid);


	SetPlayerColor(playerid, 0x7F7F83FF);

	AccountData[playerid][pCarstealLabel] = CreateDynamic3DTextLabel(""LIGHTGREEN"Gangster: "WHITE"Apa kau ingin melakukan tugas dariku?\n\
    Jika kau berani melakukannya maka akan kuberi bayaran yang setimpal.\n"YELLOW"CMD: "WHITE"/carsteal", Y_WHITE, 930.9570,2065.1104,10.8203+1.5, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, playerid, 5.0, -1, 0);

	GetPlayerIp(playerid, AccountData[playerid][pIP], 17);
	GetPlayerName(playerid, AccountData[playerid][pUCP], MAX_PLAYER_NAME);

	if(isnull(AccountData[playerid][pUCP]))
	{
		Kick(playerid);
		return 0;
	}

	GetPlayerVersion(playerid, AccountData[playerid][pVersion], 24);
	if(strcmp(AccountData[playerid][pVersion], "0.3.7") != 0 && strcmp(AccountData[playerid][pVersion], "0.3.7-R3") != 0)
    {
        SendClientMessage(playerid, Y_RED, "[WARNING] CLIENT SA-MP ANDA TIDAK COCOK DENGAN SERVER KAMI! (GUNAKAN 0.3.7 ATAU 0.3.7-R3).");
        SendClientMessage(playerid, Y_RED, "[WARNING] GANTI CLIENT JIKA TERJADI MASALAH DAN GUNAKAN 0.3.7 atau 0.3.7-R3.");
    }
	
	AVC_PConnected[playerid] = false;
	return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
	g_MysqlRaceCheck[playerid]++;

	if(IsPlayerInAnyVehicle(playerid))
        RemovePlayerFromVehicle(playerid);

	if(AccountData[playerid][IsLoggedIn])
	{
		CustomChar_RestoreForDisconnect(playerid);
		if(AVC_PConnected[playerid])
		{
			UpdateAccountData(playerid);
			RemovePlayerVehicle(playerid);
			RemovePlayerFactionVehicle(playerid);
			RemovePlayerWeapons(playerid);

			if(PhoneState[playerid] != 0)
			{
				CutCallingLine(playerid);
			}

			new g = Iter_Free(PeLabelExit), Float:x, Float:y, Float:z, lexst[200], reastr[54];
			switch(reason)
			{
				case 0: { strcopy(reastr, "Crash/Timeout"); }
				case 1: { strcopy(reastr, "Quit/Exit"); }
				case 2: { strcopy(reastr, "Kick/Banned"); }
			}

			GetPlayerPos(playerid, x, y, z);
			format(lexst, sizeof(lexst), "[%s | %s (%d)] has left the server.\nReason: [%s]", AccountData[playerid][pName], AccountData[playerid][pUCP], playerid, reastr);
			if(g != -1)
			{
				PlayerLabelExit[g] = CreateDynamic3DTextLabel(lexst, 0x89CFF0FF, x, y, z-0.3, 30, _, _, 1, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
				Iter_Add(PeLabelExit, g);
				SetTimerEx("ResetLabelExit", 25000, false, "i", g);
			}

			if(AccountData[playerid][pInEvent])
			{
				foreach(new i : InEvent)
				{
					SendClientMessageEx(i, X11_YELLOW, "[OOC Event] "RED"%s "YELLOW"has left the event (%s).", AccountData[playerid][pName], reastr);
				}
			}
		}
	}
	ResetVariables(playerid);

	new repid = GetPlayerReportID(playerid);
	if(repid != INVALID_ITERATOR_SLOT)
		Report_Remove(repid);

	new askid = GetPlayerAskID(playerid);
	if(askid != INVALID_ITERATOR_SLOT)
		Ask_Remove(askid);
	return 1;
}

public OnPlayerRequestClass(playerid, classid)
{
	if(IsPlayerNPC(playerid))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena tidak terdeteksi login. "YELLOW"(NPC OPRC)");
		return Kick(playerid);
	}

	if(!AccountData[playerid][IsLoggedIn])
	{
		TogglePlayerSpectating(playerid, true);
		static string[144];

		SetPlayerCameraPos(playerid,1611.095092,-977.369201,120.943870);
		SetPlayerCameraLookAt(playerid,1590.844604,-2051.629638,120.943870);
		InterpolateCameraPos(playerid,1611.095092,-977.369201,120.943870,1659.824584,-2007.608642,120.943870,50000,CAMERA_MOVE);

		if(IsUCPLoggedIn(playerid, AccountData[playerid][pUCP]))
		{
			format(string, sizeof(string), "[Anti-Double Login] UCP %s sudah ada di dalam server pada platform lain!", AccountData[playerid][pUCP]);
			SendClientMessage(playerid, X11_RED, string);
			return KickEx(playerid);
		}
		else
		{
			mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `player_ucp` WHERE `UCP` = '%e' LIMIT 1", AccountData[playerid][pUCP]);
			mysql_pquery(g_SQL, string, "CheckPlayerUCP", "id", playerid, g_MysqlRaceCheck[playerid]);
		}
	}
	return 1;
}

public OnPlayerRequestSpawn(playerid)
{
	if(!IsPlayerAdmin(playerid))
    {
       	ShowTDN(playerid, NOTIFICATION_ERROR, "Tombol ini telah dinonaktifkan!");
        return KickEx(playerid);
    }

	if(!AVC_PConnected[playerid])
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena tidak terdeteksi login. "YELLOW"[OPRS]");
		return KickEx(playerid);
	}
	return 1;
}

public OnPlayerSpawn(playerid)
{
	HideNativeHUD(playerid);
	if(IsPlayerNPC(playerid))
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena tidak terdeteksi login. "YELLOW"(NPC OPS)");
		return KickEx(playerid);
	}

	if(!AccountData[playerid][IsLoggedIn])
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena tidak terdeteksi login. "YELLOW"[OPS]");
		return KickEx(playerid);
	}

	if(CustomChar_HandleRegSpawn(playerid)) return 1;

	if(GetPlayerSkin(playerid) == 0)
	{
		AccountData[playerid][pSkin] = 1;
		SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena menggunakan skin CJ "YELLOW"[OPS].");
		return KickEx(playerid);
	}

	if(!AVC_PConnected[playerid])
	{
		return Kick(playerid);
	}

	if(AccountData[playerid][pInEvent])
	{
		Anticheat[playerid][acImmunity] = gettime() + 5;

		ResetPlayerWeapons(playerid);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 0))
			RemovePlayerAttachedObject(playerid, 0);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			RemovePlayerAttachedObject(playerid, 1);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 2))
			RemovePlayerAttachedObject(playerid, 2);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
			RemovePlayerAttachedObject(playerid, 3);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 4))
			RemovePlayerAttachedObject(playerid, 4);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 5))
			RemovePlayerAttachedObject(playerid, 5);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 6))
			RemovePlayerAttachedObject(playerid, 6);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 7))
			RemovePlayerAttachedObject(playerid, 7);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 8))
			RemovePlayerAttachedObject(playerid, 8);

		if(IsPlayerAttachedObjectSlotUsed(playerid, 9))
			RemovePlayerAttachedObject(playerid, 9);

		if(EventInfo[eventType] == 1)
		{
			//event tdm
			if(Iter_Contains(EvRedTeam, playerid))
			{
				SetPlayerVirtualWorld(playerid, playerid+1);
				SetPlayerInterior(playerid, EventInfo[arenaIntid]);

				TogglePlayerControllable(playerid, false);

				SetTimerEx("UnfreezeEvent", 5000, false, "i", playerid);
			}

			if(Iter_Contains(EvBlueTeam, playerid))
			{
				SetPlayerVirtualWorld(playerid, playerid+1);
				SetPlayerInterior(playerid, EventInfo[arenaIntid]);

				TogglePlayerControllable(playerid, false);

				SetTimerEx("UnfreezeEvent", 5000, false, "i", playerid);
			}
		}
		else if(EventInfo[eventType] == 3)
		{
			SetPlayerVirtualWorld(playerid, playerid+1);
			SetPlayerInterior(playerid, 0);

			SetTimerEx("UnfreezeEvent", 5000, false, "i", playerid);
		}
		else if(EventInfo[eventType] == 5)
		{
			SetTimerEx("LeaveEvent", 5000, false, "i", playerid);
		}
	}
	else
	{
		SetPlayerVirtualWorld(playerid, AccountData[playerid][pWorld]);
		SetPlayerInterior(playerid, AccountData[playerid][pInterior]);
		SetPlayerPos(playerid, AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2]);
		SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, false);
		SetPlayerSpawn(playerid);
		CustomChar_OnPlayerSpawn(playerid);
		LoadAnims(playerid);

		ShowAmmoTD(playerid);

		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 301);

		Anticheat[playerid][acImmunity] = gettime() + 5;
	}
	return 1;
}

SetPlayerSpawn(playerid)
{
	if(!AccountData[playerid][pSpawned])
	{
		SetPlayerColor(playerid, 0xFFFFFFFF);
		//PlayerTextDrawShow(playerid, RadioVoiceInfoTD[playerid]); //nanda

		SetPlayerTime(playerid, WorldTime, 0);
		SetPlayerWeather(playerid, WorldWeather);

		if(AccountData[playerid][pBankNumber] == 0)
		{
			new query[228], rand = RandomEx(111111, 999999);
			new rek = rand+AccountData[playerid][pID];
			mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_BankNumber` FROM `player_characters` WHERE `Char_BankNumber`='%d'", rek);
			mysql_pquery(g_SQL, query, "BankNewRek", "id", playerid, rek);
		}

		if(AccountData[playerid][pSSN] == 0)
		{
			new query[228], rand = RandomEx(111111111, 999999999);
			new ssn = rand+AccountData[playerid][pID];
			mysql_format(g_SQL, query, sizeof(query), "SELECT `Char_SSN` FROM `player_characters` WHERE `Char_SSN`='%d'", ssn);
			mysql_pquery(g_SQL, query, "CharNewSSN", "id", playerid, ssn);
		}
		AddJobIterator(playerid);
		
		AccountData[playerid][pSpawned] = true;
		SettingHudLoad(playerid);

		PlayerPlaySound(playerid, 1188, 0.0, 0.0, 0.0);
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
		StopAudioStreamForPlayer(playerid);


		SendClientMessage(playerid, X11_WHITE, "");
		SendClientMessage(playerid, X11_WHITE, "");
		SendClientMessage(playerid, X11_WHITE, "");


		SendClientMessageEx(playerid, X11_GREY, "(Server) "WHITE"Selamat datang "GOLD"%s.", AccountData[playerid][pName]);
		SendClientMessage(playerid, X11_GREY, "(Server) "WHITE"Jika anda punya pertanyaan gunakan "RED"/ask"WHITE", untuk keperluan lainnya anda dapat menggunakan "GOLD"/help");
		SendClientMessage(playerid, X11_GREY, "(Server) "WHITE"Selalu jadi warga teladan, pastikan kamu sudah baca "RED"#break-rules "WHITE"di Discord ya");
		SendClientMessage(playerid, X11_GREY, "(Server) "WHITE"Gabung komunitas: "GOLD"https://discord.gg/F94EunJ7SH");

		if(!AccountData[playerid][pTutorialPassed])
			SendClientMessage(playerid, X11_GREY, "(Server) "WHITE"Anda belum menyelesaikan tutorial server, gunakan Perintah "GOLD"'/tutorial' "WHITE"untuk memulainya!");

		AllGuiShow(playerid);
	}

	if(AccountData[playerid][pKnockdown] && OJailData[playerid][jailTime] < 1)
	{
		SetPlayerPos(playerid, AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2]);
		ApplyAnimation(playerid, "WUZI", "CS_DEAD_GUY", 4.1, false, false, false, true, 0, SYNC_ALL);
		
		AccountData[playerid][pKnockdown] = true;
		AccountData[playerid][pAccDeathTime] = gettime() + 480;

		new frmtsql[215];
		mysql_format(g_SQL, frmtsql, sizeof(frmtsql), "UPDATE `player_characters` SET `Char_Knockdown` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
		mysql_pquery(g_SQL, frmtsql);

		SetPlayerHealth(playerid, 100);
		
		HideSpeedoUI(playerid);
		
		ShowKnockTD(playerid, AccountData[playerid][pKnockdownTime]);
	}

	if(AccountData[playerid][pComma] && OJailData[playerid][jailTime] < 1)
	{
		AssignPlayerComma(playerid);
	}

	if(AccountData[playerid][pGender] != 0)
	{
		ResetPlayerMoney(playerid);
		GivePlayerMoney(playerid, AccountData[playerid][pMoney]);
		SetPlayerHealth(playerid, AccountData[playerid][pHealth]);
		SetPlayerScore(playerid, AccountData[playerid][pLevel]);
		TogglePlayerControllable(playerid, false);
		SetTimerEx("UnfreezeSpawn", 8500, false, "i", playerid);
	}
	return 1;
}

forward UnfreezeEvent(playerid);
public UnfreezeEvent(playerid)
{
	if(!IsPlayerConnected(playerid)) 
	{
		TogglePlayerControllable(playerid, true);
		return 0;
	}

	if(!AccountData[playerid][pInEvent] && !EventInfo[eventStarted])
	{
		ResetPlayerWeapons(playerid);

		SetPlayerVirtualWorld(playerid, AccountData[playerid][pWorld]);
		SetPlayerInterior(playerid, AccountData[playerid][pInterior]);
		SetPlayerPos(playerid, AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2]);
		SetPlayerFacingAngle(playerid, AccountData[playerid][pPos][3]);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, false);
		SetPlayerSpawn(playerid);
		CustomChar_OnPlayerSpawn(playerid);
		LoadAnims(playerid);

		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 1);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 1000);
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 301);

		Anticheat[playerid][acImmunity] = gettime() + 5;
		return 0;
	}

	if(EventInfo[eventType] == 1)
	{
		if(Iter_Contains(EvRedTeam, playerid))
		{
			SetPlayerHealth(playerid, EventInfo[redHealth]);
			Anticheat[playerid][acArmorTime] = gettime() + 11;
			SetPlayerArmour(playerid, EventInfo[redArmour]);

			GivePlayerWeapon(playerid, WEAPON:EventInfo[redWeapon][0], 700);
			GivePlayerWeapon(playerid, WEAPON:EventInfo[redWeapon][1], 700);
			GivePlayerWeapon(playerid, WEAPON:EventInfo[redWeapon][2], 700);
		}

		if(Iter_Contains(EvBlueTeam, playerid))
		{
			SetPlayerHealth(playerid, EventInfo[blueHealth]);
			Anticheat[playerid][acArmorTime] = gettime() + 11;
			SetPlayerArmour(playerid, EventInfo[blueArmour]);

			GivePlayerWeapon(playerid, WEAPON:EventInfo[blueWeapon][0], 700);
			GivePlayerWeapon(playerid, WEAPON:EventInfo[blueWeapon][1], 700);
			GivePlayerWeapon(playerid, WEAPON:EventInfo[blueWeapon][2], 700);
		}
	}
	else if(EventInfo[eventType] == 3)
	{
		if(Iter_Contains(EvZombieTeam, playerid))
		{
			SetPlayerColor(playerid, 0xFF0000FF);
			SetPlayerSkin(playerid, 162);
			SetPlayerHealth(playerid, 105.00);
			Anticheat[playerid][acArmorTime] = gettime() + 11;

			GivePlayerWeapon(playerid, WEAPON:9, 1);

			Anticheat[playerid][acImmunity] = gettime() + 5;
			SetPlayerTeam(playerid, 2);
			SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda adalah "RED"Zombie, "YELLOW"habisi semua manusia yang tersisa!");

			pZombieClass[playerid] = 0;
			new rand1 = random(101);
			switch(rand1)
			{
				case 80..100:
				{
					new rand2 = random(3);
					switch(rand2)
					{
						case 0: //badak
						{
							SetPlayerSkin(playerid, 5);
							Anticheat[playerid][acArmorTime] = gettime() + 11;
							SetPlayerArmour(playerid, 254.00);
							pZombieClass[playerid] = 1;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Badak, "YELLOW"darah sangat tebal!");
							GameTextForPlayer(playerid, "~r~Zombie Badak~n~~b~darah tebal!", 6555, 3);
						}
						case 1: //cungkring
						{
							SetPlayerSkin(playerid, 230);
							pZombieClass[playerid] = 2;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Cungkring, "YELLOW"lompat sangat tinggi!");
							GameTextForPlayer(playerid, "~r~Zombie Cungkring~n~~b~lompat tinggi!", 6555, 3);
						}
						case 2: //jihad
						{
							SetPlayerSkin(playerid, 264);
							pZombieClass[playerid] = 3;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Jihadis, "YELLOW"meledak ketika mati!");
							GameTextForPlayer(playerid, "~r~Zombie Jihadis~n~~b~meledak ketika mati!", 6555, 3);
						}
					}
				}
			}
		}

		if(Iter_Contains(EvHumanTeam, playerid))
		{
			Iter_Remove(EvHumanTeam, playerid);
            Iter_Add(EvZombieTeam, playerid);

			static string[144];
			foreach(new i : InEvent)
			{
				format(string, sizeof(string), "{009dc4}%s(%i) "YELLOW"telah terinfeksi dan berubah menjadi "RED"Zombie.", GetName(playerid), playerid);
				SendClientMessage(i, Y_WHITE, string);
			}

			SetPlayerColor(playerid, 0xFF0000FF);
			SetPlayerSkin(playerid, 162);
			SetPlayerHealth(playerid, 105.00);
			Anticheat[playerid][acArmorTime] = gettime() + 11;

			GivePlayerWeapon(playerid, WEAPON:9, 1);

			Anticheat[playerid][acImmunity] = gettime() + 5;
			SetPlayerTeam(playerid, 2);
			SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda telah terinfeksi dan menjadi "RED"Zombie!");

			pZombieClass[playerid] = 0;
			new rand1 = random(101);
			switch(rand1)
			{
				case 80..100:
				{
					new rand2 = random(3);
					switch(rand2)
					{
						case 0: //badak
						{
							SetPlayerSkin(playerid, 5);
							Anticheat[playerid][acArmorTime] = gettime() + 11;
							SetPlayerArmour(playerid, 254.00);
							pZombieClass[playerid] = 1;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Badak, "YELLOW"darah sangat tebal!");
							GameTextForPlayer(playerid, "~r~Zombie Badak~n~~b~darah tebal!", 6555, 3);
						}
						case 1: //cungkring
						{
							SetPlayerSkin(playerid, 230);
							pZombieClass[playerid] = 2;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Cungkring, "YELLOW"lompat sangat tinggi!");
							GameTextForPlayer(playerid, "~r~Zombie Cungkring~n~~b~lompat tinggi!", 6555, 3);
						}
						case 2: //jihad
						{
							SetPlayerSkin(playerid, 264);
							pZombieClass[playerid] = 3;

							SendClientMessage(playerid, X11_YELLOW, "[OOC Event] Anda sekarang menjadi "RED"Zombie Jihadis, "YELLOW"meledak ketika mati!");
							GameTextForPlayer(playerid, "~r~Zombie Jihadis~n~~b~meledak ketika mati!", 6555, 3);
						}
					}
				}
			}
		}
	}

	SetPlayerVirtualWorld(playerid, EventInfo[arenaVWID]);
	TogglePlayerControllable(playerid, true);
	return 1;
}

forward UnfreezeSpawn(playerid);
public UnfreezeSpawn(playerid)
{
	if(!IsPlayerConnected(playerid)) 
	{
		TogglePlayerControllable(playerid, true);
		return 0;
	}

	TogglePlayerControllable(playerid, true);

	if(AccountData[playerid][pArmor] > 0.0)
	{
		AccountData[playerid][pHasArmor] = true;
		SetPlayerArmour(playerid, AccountData[playerid][pArmor]);
		AccountData[playerid][pArmorEmpty] = false;
	}
	else
	{
		SetPlayerArmour(playerid, 0.0);
		AccountData[playerid][pHasArmor] = false;
		AccountData[playerid][pArmorEmpty] = true;
	}
	AttachPlayerToys(playerid);
	SetWeapons(playerid);
	
	SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
	TogglePlayerControllable(playerid, true);
	SetCameraBehindPlayer(playerid);

	if(AccountData[playerid][pIsUsingUniform])
	{
		SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
	}
	
	if(AccountData[playerid][pFaction] != FACTION_NONE)
	{
		AssignFactionStuff(playerid);
	}

	if(OJailData[playerid][jailed])
	{
		SendPlayerToJailAdmin(playerid);
	}

	if(AccountData[playerid][pArrested])
	{
		SendPlayerToFederal(playerid);
	}
	return 1;
}

forward AssignFactionStuff(playerid);
public AssignFactionStuff(playerid)
{	
	if(AccountData[playerid][pFaction] == FACTION_LSPD && AccountData[playerid][pOnDuty])
	{	
		if(AccountData[playerid][pIsUsingUniform])
		{
			SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
		}
	}

	if(AccountData[playerid][pFaction] == FACTION_LSFD && AccountData[playerid][pOnDuty])
	{
		if(AccountData[playerid][pIsUsingUniform])
		{
			SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
		}
	}

	if(AccountData[playerid][pFaction] == FACTION_SAGOV && AccountData[playerid][pOnDuty])
	{
		if(AccountData[playerid][pIsUsingUniform])
		{
			SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
		}
	}
	
	if(AccountData[playerid][pFaction] == FACTION_UBER && AccountData[playerid][pOnDuty])
	{
		if(AccountData[playerid][pIsUsingUniform])
		{
			SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
		}
	}
	if(AccountData[playerid][pFaction] == FACTION_LOUNGE && AccountData[playerid][pOnDuty])
	{
		if(AccountData[playerid][pIsUsingUniform])
		{
			SetPlayerSkin(playerid, AccountData[playerid][pUniform]);
		}
	}

	return 1;
}

stock Impl_OnPlayerDeath(playerid, killerid, reason)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);
	if(killerid != INVALID_PLAYER_ID)
	{
		if(!AccountData[killerid][IsLoggedIn] || !AccountData[killerid][pSpawned]) return Kick(killerid);

		ShowKillEffectTD(killerid);

		if(AccountData[killerid][pInEvent] && AccountData[playerid][pInEvent])
		{
			static string[144];
			if(EventInfo[eventType] == 1)
			{
				//event TDM
				if(Iter_Contains(EvRedTeam, killerid))
				{
					EventInfo[redTeamScore]++;
					
					foreach(new i : InEvent)
					{
						format(string, sizeof(string), ""RED"%s(%i) "YELLOW"killed {009dc4}%s(%i) "YELLOW"(%s), Red Team Score: "RED"%d.", GetName(killerid), killerid, GetName(playerid), playerid,ReturnWeaponName(_:GetPlayerWeapon(killerid)), EventInfo[redTeamScore]);
						SendClientMessage(i, Y_WHITE, string);
					}
				}

				else if(Iter_Contains(EvBlueTeam, killerid)) //sebaliknya
				{
					EventInfo[blueTeamScore]++;
					
					foreach(new i : InEvent)
					{
						format(string, sizeof(string), "{009dc4}%s(%i) "YELLOW"killed "RED"%s(%i) "YELLOW"(%s), Blue Team Score: {009dc4}%d.", GetName(killerid), killerid, GetName(playerid), playerid,ReturnWeaponName(_:GetPlayerWeapon(killerid)), EventInfo[blueTeamScore]);
						SendClientMessage(i, Y_WHITE, string);
					}
				}
			}

			//event zombie
			else if(EventInfo[eventType] == 3)
			{
				if(Iter_Contains(EvHumanTeam, killerid))
				{
					if(pZombieClass[playerid] == 3) //jihad zombie
					{
						new Float:POS[3];
						GetPlayerPos(playerid, POS[0], POS[1], POS[2]);
    					CreateExplosion(POS[0], POS[1], POS[2], 10, 3.0);
					}

					foreach(new i : InEvent)
					{
						format(string, sizeof(string), "{009dc4}%s(%i) "YELLOW"telah membunuh zombie "RED"%s(%i) "YELLOW"(%s).", GetName(killerid), killerid, GetName(playerid), playerid, ReturnWeaponName(_:GetPlayerWeapon(killerid)));
						SendClientMessage(i, Y_WHITE, string);
					}
				}
				else if(Iter_Contains(EvZombieTeam, killerid))
				{
					Iter_Remove(EvHumanTeam, playerid);
                    Iter_Add(EvZombieTeam, playerid);

					foreach(new i : InEvent)
					{
						format(string, sizeof(string), ""RED"%s(%i) "YELLOW"telah menginfeksi {009dc4}%s(%i).", GetName(killerid), killerid, GetName(playerid), playerid);
						SendClientMessage(i, Y_WHITE, string);
					}
				}
			}
		}
		else
		{
			if(AccountData[playerid][pSpawned])
			{
				switch(reason)
				{
					case 0..15:
					{
						DeathCause[playerid][Bruised] = true;
					}
					case 22..34:
					{
						DeathCause[playerid][Shoted] = true;
					}
					case 16, 18, 35..37, 39, 51:
					{
						DeathCause[playerid][Burns] = true;
					}
					case 53:
					{
						DeathCause[playerid][Drown] = true;
					}
					case 54:
					{
						DeathCause[playerid][Fallen] = true;
					}
				}
			}
		}
	}

	foreach(new ii : Player)
    {
        if(AccountData[ii][pAdmin] > 0)
        {
            SendDeathMessageToPlayer(ii, killerid, playerid, reason);
        }
    }

	SetPlayerHealth(playerid, 26);
	return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	return Impl_OnPlayerDeath(playerid, killerid, _:reason);
}

public OnPlayerText(playerid, text[])
{
	if(!AVC_PConnected[playerid])
	{
		SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena terdeteksi tidak login. "YELLOW"[OPT]");
		Kick(playerid);
        return 0;
	}

	if(!AccountData[playerid][pSpawned] || !AccountData[playerid][IsLoggedIn])
	{
		Kick(playerid);
		return 0;
	}

	if(strfind(text, "Project SobFoX", true) != -1)
	{
		Kick(playerid);
		return 0;
	}

	if (GetTickCount() - AC_ChatSpamTime[playerid] < 3555)
    {
		Kick(playerid);
		return 0;
	}

	AC_ChatSpamTime[playerid] = GetTickCount();

	return 0;
}

public OnPlayerEnterCheckpoint(playerid)
{
	if(AccountData[playerid][pCommunityService])
	{
		static string[144];
		if(AccountData[playerid][pTotalComServed] >= AccountData[playerid][pHowMuchComServing])
		{
			TogglePlayerControllable(playerid, false);

			PlayComServiceAnim(playerid, 19622, "BD_FIRE","wash_up", 4.1, false, false, false, false, false);

			DisablePlayerCheckpoint(playerid);
			
			format(string, sizeof(string), "SERVICE: "WHITE"Anda telah selesai menjalani "CYAN"Community Service "WHITE"untuk "YELLOW"%dx pembersihan taman.", AccountData[playerid][pTotalComServed]);
			SendClientMessage(playerid, X11_LIGHTBLUE, string);
			
			AccountData[playerid][pCommunityService] = false;
			AccountData[playerid][pTotalComServed] = -1;
			AccountData[playerid][pHowMuchComServing] = 0;

			AccountData[playerid][pGivenComServBy] = INVALID_PLAYER_ID;
			AccountData[playerid][pGiveComServTo] = INVALID_PLAYER_ID;

			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_ComServing`='%d' WHERE `pID`=%d", AccountData[playerid][pHowMuchComServing], AccountData[playerid][pID]);
			mysql_pquery(g_SQL, query);
			return 1;
		}
		TogglePlayerControllable(playerid, false);
		
		PlayComServiceAnim(playerid, 19622, "BD_FIRE","wash_up", 4.1, false, false, false, true, true);

		AccountData[playerid][pTotalComServed]++;
		new rand = random(sizeof(g_ComServicePoint));
		SetPlayerCheckpoint(playerid, g_ComServicePoint[rand][0], g_ComServicePoint[rand][1], g_ComServicePoint[rand][2], 1.5);

		format(string, sizeof(string), "SERVICE: "WHITE"Anda telah membersihkan taman sebanyak "YELLOW"%dx/%dx.", AccountData[playerid][pTotalComServed], AccountData[playerid][pHowMuchComServing]);
		SendClientMessage(playerid, X11_LIGHTBLUE, string);
	}
	return 1;
}

public OnPlayerLeaveCheckpoint(playerid)
{
	return 1;
}

public OnPlayerEnterRaceCheckpoint(playerid)
{
	return 1;
}

public OnPlayerLeaveRaceCheckpoint(playerid)
{
	return 1;
}

public OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
	return 1;
}

public OnPlayerLeaveDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
	return 1;
}

public OnPlayerEnterDynamicRaceCP(playerid, STREAMER_TAG_RACE_CP:checkpointid)
{
	if(checkpointid == SignalNembakCP[playerid] && IsPlayerInDynamicRaceCP(playerid, SignalNembakCP[playerid]))
	{
		if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
			SignalNembakCP[playerid] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;
	}
	if(checkpointid == AccountData[playerid][pGPSCP] && IsPlayerInDynamicRaceCP(playerid, AccountData[playerid][pGPSCP]))
	{
		if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
			AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;
	}
	else if(checkpointid == pTutorialRCP[playerid] && IsPlayerInDynamicRaceCP(playerid, pTutorialRCP[playerid]))
	{
		switch(pTutorialStep[playerid])
		{
			case 0:
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Balai Kota "YELLOW"tempat kamu dapat mengambil pekerjaan di dalamnya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu tidak perlu urus KTP karena KTP sudah ada otomatis ketika bikin char dengan durasi permanen.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat melihat informasi kapan waktu layanan pemerintah melalui discord atau in-game langsung.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Di dalam sana kamu dapat mengambil slip gaji yang telah kamu tumpuk selama berada di kota.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 1:
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Setiap player yang disconnect dari server lalu kembali login setelah batas last login expired.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Maka ia akan memilih tempat spawn kembali, salah satunya adalah "CYAN"Bandara.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika kamu memiliki property seperti rumah atau rusun kamu dapat memilih spawn di sana.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] kamu tidak boleh berbuat kerusuhan di area bandara/tempat spawn dalam bentuk apapun.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 2:
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"IKEA "YELLOW"tempat kamu dapat menjual item dari hasil pekerjaan.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ketika kamu selesai bekerja, maka kamu akan mendapatkan barang-barang hasil olahan.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Bawalah bahan tersebut ke dalam "CYAN"IKEA "YELLOW"untuk dijual dan dapatkan uang.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 3:
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Karakter kamu dapat merasakan stress, semakin tinggi bar stress (berwarna merah di pojok kiri bawah layar).");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu harus segera menurunkannya dengan cara melakukan olahraga di "CYAN"GYM.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Inilah salah satu "CYAN"GYM "YELLOW"yang ada di server Nexvorin, dekati alat dan tekan "RED"tombol 'ALT'.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 4: //garasi kota
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Setiap player harus memasukkan kendaraannya ke "CYAN"garkot (garasi kota) "YELLOW"apabila ingin keluar dari server.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kecuali kamu memiliki properti rumah yang memiliki garasi pribadi, jika tidak maka setiap kali");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] last exit telah expired, seluruh kendaraan di luar garkot akan masuk ke asuransi (berbayar).");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat melihat status keberadaan kendaraan dengan "RED"CMD '/myv'.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 5: //pembuatan sim
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika kamu ingin membuat SIM dan Plat kendaraan maka ini adalah tempat yang dimaksud.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat masuk ke dalam untuk mendapatkan beberapa layanan terkait kendaraan pribadi.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jangan sampai polisi mendapatimu berkendara tanpa plat dan tanpa SIM.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 6: //cardealer
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah tempat yang disebut dengan "CYAN"Cardealer/showroom.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika dirasa uangmu telah cukup, maka kamu dapat membelanjakannya dengan membeli kendaraan pribadi.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kendaraan pribadi dapat menyimpan "RED"senjata dan beberapa item, "YELLOW"serta kamu dapat menguncinya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Hanya kendaraan pribadi yang dapat kamu simpan ke dalam garkot (garasi kota).");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 7: //warung
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah salah satu "CYAN"Warung, "YELLOW"kamu dapat membeli beberapa barang di dalamnya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kami sarankan jika ingin membeli makanan, beli kepada faction restoran (dinarbuck/koki sunda) agar tidak rugi.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu juga dapat membeli alat-alat lainnya di tempat ini, hampir semua kebutuhan ada disini.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Setiap "CYAN"Warung "YELLOW"dapat dirampok baik sendirian ataupun bersama teman (pastikan ikuti rules).");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 8: //casino
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat bermain judi di "CYAN"Casino, "YELLOW"ini adalah bangunannya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Hanya karakter yang telah mencapai level 5 yang dapat akses untuk berjudi.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");
			
				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 9: //samsat
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah kantor "CYAN"SAMSAT.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika kamu memiliki keperluan dengan petugas SAMSAT, seperti contoh melepaskan kendaraan sitaan.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Pembuatan SIM dan dokumen lain yang dikeluarkan kepolisian biasanya juga di SAMSAT.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Maka tempat ini adalah tujuan kamu, pastikan kamu datang sesuai jam pelayanan (cek discord/tunggu pengumuman in-game).");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");
				
				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 10: //asuransi
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah tempat "CYAN"Asuransi, "YELLOW"kamu dapat mengambil kendaraanmu yang berada di dalamnya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Setiap kali player relog dalam keadaan last exit expired dan kendaraan di luar garkot maka akan dimasukkan paksa ke asuransi.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Gunakan "RED"CMD '/myv' "YELLOW"untuk melihat status dan keberadaan kendaraan anda.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");
				
				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 11: //bengkel
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat memperbaiki kendaraan dan modif di "CYAN"Bengkel, "YELLOW"ini adalah bangunannya.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika mereka membuka lowongan, kamu dapat melamarnya untuk menjadi salah satu karyawan.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 12: //carnival
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Carnaval, "YELLOW"kamu dapat mancing disini untuk melakukan hobi.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Tidak hanya memancing, kamu juga dapat berburu rusa di Nexvorin. Beli alat terlebih dahulu di "CYAN"Warung.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Cek lokasi lebih lanjut, seperti penjualan di "RED"HP -> GPS -> Lokasi Hobi.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 13: //mega mall
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah tempat "CYAN"Mega Mall, "YELLOW"banyak barang yang tidak dijual di warung ada disini.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Beberapa item hanya dapat dibeli oleh orang yang mencapai level 5.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 14: //gudang
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Gudang, "YELLOW"kamu dapat menyewa gudang untuk menyimpan barang lebih banyak.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Setiap kamu menyewa, terhitung untuk 30 hari kedepan, apabila expired barangmu tidak akan hilang.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Sewa kembali agar kamu dapat akses ke barang milikmu yang tersimpan.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 15: //rusun
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Rusun, "YELLOW"kamu dapat menyewa rusun sebagai tempat spawn dan menyimpan barang.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ukuran kapasitas rusun lebih tinggi daripada gudang, bahkan tidak hanya dapat menyimpan item saja.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Rusun akan reset serentak, sebelum menyewa cek terlebih dahulu kapan rusun akan reset agar tidak rugi.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 16: //modshop
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah tempat "CYAN"Modshop, "YELLOW"kamu dapat modifikasi custom kendaraan di sini.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Hanya dapat diakses oleh orang yang telah mencapai level 5.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 17: //kantor uber
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Kantor Uber, "YELLOW"mereka menawarkan jasa transportasi online di server ini.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat menggunakan layanan mereka melalui aplikasi HP.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Apabila mereka membuka lowongan, kamu juga dapat melamarnya untuk bekerja disini dan menjadi karyawan mereka.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 18: //rumah sakit
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Rumah Sakit, "YELLOW"faction yang bekerja di dalamnya adalah EMS/Paramedis.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat menjadi karyawan mereka dan melamar apabila mereka membuka lowongan pekerjaan.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Jika karaktermu pingsan mereka akan membawamu kemari untuk diberikan perawatan lanjutan.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 19: //kantor pewarta
			{
				pTutorialStep[playerid]++;
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Kantor Pewarta Berita, "YELLOW"faction yang bekerja di dalamnya adalah Pewarta Berita.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Mereka memberikan informasi dan berita apa saja terkait hal yang ada di dalam server.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat mendengarkan informasi atau berita dari mereka apabila mereka sedang "RED"on air broadcast.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu juga dapat menjadi salah satu karyawan mereka, apabila mereka membuka lowongan pekerjaan.");
				SendClientMessage(playerid, X11_YELLOW, "------ # Akhir Informasi ------");

				ResetAllRaceCP(playerid);
	
				pTutorialRCP[playerid] = CreateDynamicRaceCP(1, __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], __g_TutorialPos[pTutorialStep[playerid]][0], __g_TutorialPos[pTutorialStep[playerid]][1], __g_TutorialPos[pTutorialStep[playerid]][2], 3.5, 0, 0, playerid, 6000.00, -1, 0);
			}
			case 20: //penjara
			{
				pTutorialStep[playerid] = -1;
				ResetAllRaceCP(playerid);
	
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Ini adalah "CYAN"Penjara, "YELLOW"jika kamu dipenjarakan oleh polisi maka kamu akan diletakkan di tempat ini.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat membaca undang-undang di discord untuk mengetahui lebih lanjut tentang pasal dan hukuman.");
				SendClientMessage(playerid, X11_YELLOW, "[Tutorial] Kamu dapat menjadi polisi apabila mereka membuka lowongan, pastikan kamu sesuai dengan kriteria.");

				AccountData[playerid][pTutorialPassed] = true;
				SendClientMessage(playerid, X11_GREEN, "[Tutorial] Kamu telah selesai melaksanakan tutorial, selamat! Kamu diberi $1,500 sebagai hadiah.");
				GivePlayerMoneyEx(playerid, 1500);
				ShowItemBox(playerid, "Cash", "Received $1,500x", 1212, 5);
			}
		}
	}
	return 1;
}

public OnPlayerLeaveDynamicRaceCP(playerid, STREAMER_TAG_RACE_CP:checkpointid)
{
	return 1;
}

public OnPlayerEnterDynamicArea(playerid, STREAMER_TAG_AREA:areaid)
{
	if(areaid == AreaSantaiZone)
	{
		ShowAreaSantaiTD(playerid);
	}

	if(areaid == DisnakerDoorSensor)
	{
		if(!g_DisnakerDoorOpened)
		{
			g_DisnakerDoorOpened = true;
			MoveDynamicObject(DisnakerDoor[0], 1616.865966, -1269.938110, 16.479890, 0.6, -0.000007, -0.000000, -89.999977);
			MoveDynamicObject(DisnakerDoor[1], 1616.865966, -1275.880249, 16.479890, 0.6, 0.000007, 0.000000, 89.999977);
		}
	}

	if(areaid == PutriDeliDoorSensor)
	{
		if(!g_PutriDeliDoorOpened)
		{
			g_PutriDeliDoorOpened = true;
			MoveDynamicObject(PutriDeliDoor[0], 662.661315, -1863.011108, 5.489810, 0.6, 0.000000, 0.000000, 180.000000);
			MoveDynamicObject(PutriDeliDoor[1], 656.860473, -1863.011108, 5.490809, 0.6, 0.000000, 0.000000, 720.000000);
		}
	}
	
	if(areaid == SriMersingFDoorSensor)
	{
		if(!g_SriMersingFDoorOpened)
		{
			g_SriMersingFDoorOpened = true;
			MoveDynamicObject(SriMersingDoor[0], -313.817260, 1302.924804, 53.688583, 0.6, 0.000000, 0.000082, 0.000000);
			MoveDynamicObject(SriMersingDoor[1], -307.887115, 1302.944824, 53.688583, 0.6, 0.000000, -0.000082, 179.999496);
		}
	}

	if(areaid == SriMersingBDoorSensor)
	{
		if(!g_SriMersingBDoorOpened)
		{
			g_SriMersingBDoorOpened = true;
			MoveDynamicObject(SriMersingDoor[2], -308.702056, 1285.447509, 53.548583, 0.6, 0.000000, 0.000000, 0.000000);
			MoveDynamicObject(SriMersingDoor[3], -302.752136, 1285.466064, 53.548587, 0.6, 0.000000, 0.000000, 180.000000);
		}
	}

	if(areaid == RSLeftDoorSensor)
	{
		if(!g_RSLeftDoorOpened)
		{
			g_RSLeftDoorOpened = true;
			MoveDynamicObject(RSDoor[0], 1730.488159, -1133.150390, 23.107053, 0.6, 0.000000, 0.000060, 0.000000);
			MoveDynamicObject(RSDoor[1], 1735.489746, -1133.130371, 23.107053, 0.6, 0.000000, -0.000060, 179.999633);
		}
	}

	if(areaid == RSRightDoorSensor)
	{
		if(!g_RSRightDoorOpened)
		{
			g_RSRightDoorOpened = true;
			MoveDynamicObject(RSDoor[2], 1734.469726, -1133.150390, 23.107053, 0.6, 0.000000, 0.000067, 0.000000);
			MoveDynamicObject(RSDoor[3], 1739.460083, -1133.130371, 23.107053, 0.6, 0.000000, -0.000067, 179.999588);
		}
	}

	if(areaid == RSBackDoorSensor)
	{
		if(!g_RSBackDoorOpened)
		{
			g_RSBackDoorOpened = true;
			MoveDynamicObject(RSDoor[4], 1783.229492, -1096.661621, 23.107053, 0.6, 0.000000, 0.000029, 0.000000);
			MoveDynamicObject(RSDoor[5], 1788.711181, -1096.641601, 23.107053, 0.6, 0.000000, -0.000029, 179.999816);
		}
	}

	if(areaid == sBoxDoorSensor)
	{
		if(!g_sBoxDoorOpened)
		{
			g_sBoxDoorOpened = true;
			MoveDynamicObject(sBoxDoor[0], 442.841583, -1810.735839, 6.447765, 0.6, 0.000000, 0.000000, 90.000000);
			MoveDynamicObject(sBoxDoor[1], 442.841583, -1804.843383, 6.447765, 0.6, 0.000000, 0.000000, 270.000000);
		}
	}

	if(areaid == PenjahitDoorSensor)
	{
		if(!g_PenjahitDoorOpened)
		{
			g_PenjahitDoorOpened = true;
			MoveDynamicObject(PenjahitDoor[0], 2530.872314, 2024.442504, 10.170944, 0.6, 0.000082, 0.000000, 91.499748);
			MoveDynamicObject(PenjahitDoor[1], 2530.707275, 2030.390625, 10.170944, 0.6, -0.000082, 0.000000, -88.499748);
		}
	}

	if(areaid == RPSchoolZone)
	{
		SendClientMessage(playerid, X11_YELLOW, "OOC ZONE: Sekarang anda memasuki area "RED"Zona OOC, "YELLOW"seluruh kegiatan di dalam zona ini adalah OOC.");
		SendClientMessage(playerid, X11_YELLOW, "OOC ZONE: Dimohon untuk tertib dan tidak rusuh, hukuman bisa "RED"Jail / Ban!");
	}

	if(areaid == KonserMusicZone)
	{
		if(GM[KonserStarted])
		{
			PlayAudioStreamForPlayer(playerid, GM[KonserMusicLink]);
		}
	}

	if(areaid == PDCMusicZone)
	{
		if(!isnull(GM[PDBCDJLink]))
		{
			PlayAudioStreamForPlayer(playerid, GM[PDBCDJLink]);
		}
	}

	if(IsPlayerInAnyVehicle(playerid))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsStingerVehicle(GetPlayerVehicleID(playerid)))
		{
			foreach(new p : Player)
			{
				new vehicleid = GetPlayerVehicleID(playerid);
				if(IsValidDynamicObject(AccountData[p][PoliceSpikeObjid]))
				{
					if(IsValidDynamicArea(AccountData[p][PoliceSpikeArea]) && AccountData[p][PoliceSpikeArea] == areaid)
					{
						new panels, doors, lights, tires;
						Compat_GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

						if((!IsABike(vehicleid) && tires != 15) || (IsABike(vehicleid) && tires != 3))
						{
							if(IsABike(vehicleid)) tires = encode_tires_bike(1, 1);
							else tires = encode_tires(1, 1, 1, 1);
							UpdateVehicleDamageStatus(vehicleid, VEHICLE_PANEL_STATUS:panels, VEHICLE_DOOR_STATUS:doors, VEHICLE_LIGHT_STATUS:lights, VEHICLE_TYRE_STATUS:tires);
							return true;
						}
					}
				}
			}
		}
	}

	foreach(new i : Player)
    {
        if(areaid == BoomBoxInfo[i][BoomBoxArea])
        {
            PlayAudioStreamForPlayer(playerid, BoomBoxInfo[i][BoomBoxLink], BoomBoxInfo[i][BoomX], BoomBoxInfo[i][BoomY], BoomBoxInfo[i][BoomZ], 25.0, true);
        }
    }
	return 1;
}

public OnPlayerLeaveDynamicArea(playerid, STREAMER_TAG_AREA:areaid)
{
	if(areaid == AreaSantaiZone)
	{
		HideAreaSantaiTD(playerid);
	}

	if(areaid == DisnakerDoorSensor)
	{
		if(g_DisnakerDoorOpened)
		{
			g_DisnakerDoorOpened = false;
			MoveDynamicObject(DisnakerDoor[0], 1616.865966, -1271.409057, 16.479890, 0.6, -0.000007, -0.000000, -89.999977);
			MoveDynamicObject(DisnakerDoor[1], 1616.865966, -1274.409667, 16.479890, 0.6, 0.000007, 0.000000, 89.999977);
		}
	}
	if(areaid == PutriDeliDoorSensor)
	{
		if(g_PutriDeliDoorOpened)
		{
			g_PutriDeliDoorOpened = false;
			MoveDynamicObject(PutriDeliDoor[0], 661.260864, -1863.011108, 5.489810, 0.6, 0.000000, 0.000000, 180.000000);
			MoveDynamicObject(PutriDeliDoor[1], 658.260681, -1863.011108, 5.490809, 0.6, 0.000000, 0.000000, 720.000000);
		}
	}

	if(areaid == SriMersingFDoorSensor)
	{
		if(g_SriMersingFDoorOpened)
		{
			g_SriMersingFDoorOpened = false;
			MoveDynamicObject(SriMersingDoor[0], -312.357177, 1302.924804, 53.688583, 0.6, 0.000000, 0.000082, 0.000000);
			MoveDynamicObject(SriMersingDoor[1], -309.357238, 1302.944824, 53.688583, 0.6, 0.000000, -0.000082, 179.999496);
		}
	}

	if(areaid == SriMersingBDoorSensor)
	{
		if(g_SriMersingBDoorOpened)
		{
			g_SriMersingBDoorOpened = false;
			MoveDynamicObject(SriMersingDoor[2], -307.222137, 1285.447509, 53.548583, 0.6, 0.000000, 0.000000, 0.000000);
			MoveDynamicObject(SriMersingDoor[3], -304.222167, 1285.466064, 53.548587, 0.6, 0.000000, 0.000000, 180.000000);
		}
	}

	if(areaid == RSLeftDoorSensor)
	{
		if(g_RSLeftDoorOpened)
		{
			g_RSLeftDoorOpened = false;
			MoveDynamicObject(RSDoor[0], 1731.708740, -1133.150390, 23.107053, 0.6, 0.000000, 0.000060, 0.000000);
			MoveDynamicObject(RSDoor[1], 1734.708618, -1133.130371, 23.107053, 0.6, 0.000000, -0.000060, 179.999633);
		}
	}

	if(areaid == RSRightDoorSensor)
	{
		if(g_RSRightDoorOpened)
		{
			g_RSRightDoorOpened = false;
			MoveDynamicObject(RSDoor[2], 1735.219970, -1133.150390, 23.107053, 0.6, 0.000000, 0.000067, 0.000000);
			MoveDynamicObject(RSDoor[3], 1738.219848, -1133.130371, 23.107053, 0.6, 0.000000, -0.000067, 179.999588);
		}
	}

	if(areaid == RSBackDoorSensor)
	{
		if(g_RSBackDoorOpened)
		{
			g_RSBackDoorOpened = false;
			MoveDynamicObject(RSDoor[4], 1784.720703, -1096.661621, 23.107053, 0.6, 0.000000, 0.000029, 0.000000);
			MoveDynamicObject(RSDoor[5], 1787.720581, -1096.641601, 23.107053, 0.6, 0.000000, -0.000029, 179.999816);
		}
	}

	if(areaid == sBoxDoorSensor)
	{
		if(g_sBoxDoorOpened)
		{
			g_sBoxDoorOpened = false;
			MoveDynamicObject(sBoxDoor[0], 442.841583, -1809.264404, 6.447765, 0.6, 0.000000, 0.000000, 90.000000);
			MoveDynamicObject(sBoxDoor[1], 442.841583, -1806.294311, 6.447765, 0.6, 0.000000, 0.000000, 270.000000);
		}
	}

	if(areaid == PenjahitDoorSensor)
	{
		if(g_PenjahitDoorOpened)
		{
			g_PenjahitDoorOpened = false;
			MoveDynamicObject(PenjahitDoor[0], 2530.833740, 2025.922119, 10.170944, 0.6, 0.000082, 0.000000, 91.499748);
			MoveDynamicObject(PenjahitDoor[1], 2530.744873, 2028.920654, 10.170944, 0.6, -0.000082, 0.000000, -88.499748);
		}
	}

	if(areaid == KonserMusicZone)
	{
		StopAudioStreamForPlayer(playerid);
	}

	if(areaid == PDCMusicZone)
	{
		StopAudioStreamForPlayer(playerid);
	}
	return 1;
}

public OnPlayerUpdate(playerid)
{
	if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
	if(!AccountData[playerid][pInEvent])
    {
		pCurWeap[playerid] = GetPlayerWeaponEx(playerid);
		if(pCurWeap[playerid] != AttCheckCurWeapon[playerid])
		{
			static weaponid, ammo, objectslot, count, index;

			for (new i = 1; i < 10; i++)
			{
				Compat_GetPlayerWeaponData(playerid, i, weaponid, ammo);
				index = GetWeaponIndex(weaponid);
			
				if(weaponid && ammo && !GunEdit[playerid][index][Hidden] && IsWeaponWearable(weaponid) && EditingWeapon[playerid] != weaponid)
				{
					objectslot = GetWeaponObjectSlot(weaponid);

					if(_:GetPlayerWeapon(playerid) != weaponid)
					{
						RemovePlayerAttachedObject(playerid, objectslot);
						SetPlayerAttachedObject(playerid, objectslot, GetWeaponModel(weaponid), GunEdit[playerid][index][Bone], GunEdit[playerid][index][Position][0], GunEdit[playerid][index][Position][1], GunEdit[playerid][index][Position][2], GunEdit[playerid][index][Position][3], GunEdit[playerid][index][Position][4], GunEdit[playerid][index][Position][5], 1.0, 1.0, 1.0, WeaponTintColor(GunEdit[playerid][index][WeaponTint]), WeaponTintColor(GunEdit[playerid][index][WeaponTint]));
					}
					else if (IsPlayerAttachedObjectSlotUsed(playerid, objectslot))
					{
						RemovePlayerAttachedObject(playerid, objectslot);
						if(IsWeaponTintable(pCurWeap[playerid]) && AccountData[playerid][pVIP] >= 2)
							SetPlayerWeaponTint(playerid, pCurWeap[playerid], GetWeaponIndex(pCurWeap[playerid]));
					}
				}
			}
			for (new i = 4; i < 9; i++) if (IsPlayerAttachedObjectSlotUsed(playerid, i))
			{
				count = 0;

				for(new j = 22; j < 35; j++) if (PlayerHasWeapon(playerid, j) && GetWeaponObjectSlot(j) == i)
					count++;

				for(new l = 2; l < 10; l++) if (PlayerHasWeapon(playerid, l) && GetWeaponObjectSlot(l) == i)
					count++;
				
				if((PlayerHasWeapon(playerid, 41) || PlayerHasWeapon(playerid, 42)) && (GetWeaponObjectSlot(41) == i || GetWeaponObjectSlot(42) == i))
					count++;
					
				if(!count) RemovePlayerAttachedObject(playerid, i);
			}
			AttCheckCurWeapon[playerid] = pCurWeap[playerid];
		}
	}
	return 1;
}

forward ReturnPlayerWorld(playerid);
public ReturnPlayerWorld(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid, 0);
	return 1;
}

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

	EnteringVehID[playerid] = vehicleid;

	if(!ispassenger)
	{
		if(IsVehicleSeatOccupied(vehicleid, 0))
		{
			if(GetVehicleDriver(vehicleid) != playerid)
			{
				StopRunningAnimation(playerid);
				new Float:POS[3];
				GetPlayerPos(playerid, POS[0], POS[1], POS[2]);
				SetPlayerPos(playerid, POS[0], POS[1], POS[2] + 3.5);
				TogglePlayerControllable(playerid, false);
				SetPlayerVirtualWorld(playerid, 80);
				PlayerPlaySound(playerid, 1130, 0.0, 0.0, 0.0);
				GameTextForPlayer(playerid, "~r~Jangan CJ!", 9000, 3);
				SetTimerEx("ReturnPlayerWorld", 8500, false, "i", playerid);
			}
		}

		if(IsLSPDVehicle(vehicleid))
		{
			if(AccountData[playerid][pFaction] != FACTION_LSPD)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Kepolisian Nexvorin !");
			}
		}

		if(IsLSFDVehicle(vehicleid))
		{
			if(AccountData[playerid][pFaction] != FACTION_LSFD)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Paramedis Nexvorin !");
			}
		}

		if(IsSAGOVVehicle(vehicleid))
		{
			if(AccountData[playerid][pFaction] != FACTION_SAGOV)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Pemerintah Kota Nexvorin !");
			}
		}

		if(IsUberVehicle(vehicleid))
		{
			if(AccountData[playerid][pFaction] != FACTION_UBER)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Uber!");
			}
		}

		if(IsTexasVehicle(vehicleid))
		{
			if(AccountData[playerid][pFaction] != FACTION_LOUNGE)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Pedagang!");
			}
		}
	}
	else
	{
		if(IsABike(vehicleid) || GetVehicleModel(vehicleid) == 424)
		{
			if(VehicleCore[vehicleid][vCoreLocked])
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");
			}
		}

		foreach(new i : PvtVehicles) if(vehicleid == PlayerVehicle[i][pVehPhysic])
		{
			if(PlayerVehicle[i][pVehTireLocked])
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang dalam kondisi tirelocked!");
			}
		}
	}
	return 1;
}

forward OnInteriorChangeSpec(adminid, playerid);
public OnInteriorChangeSpec(adminid, playerid)
{
	if(!IsPlayerConnected(adminid)) return 0;
	if(!IsPlayerConnected(playerid)) return 0;
	
	SetPlayerInterior(adminid, GetPlayerInterior(playerid));
    SetPlayerVirtualWorld(adminid, GetPlayerVirtualWorld(playerid));
	TogglePlayerSpectating(adminid, true);
	PlayerSpectatePlayer(adminid, playerid);
	return 1;
}

public OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
	foreach(new i : Player) if(i != playerid)
	{
		if(AccountData[i][pSpawned] && AccountData[i][pSpec] != INVALID_PLAYER_ID)
		{
			if(AccountData[i][pSpec] == playerid)
			{
				if(IsPlayerInAnyVehicle(playerid))
				{
					PlayerSpectateVehicle(i, SavingVehID[playerid]);
				}
				else
				{
					SetTimerEx("OnInteriorChangeSpec", 4500, false, "ii", i, playerid);
				}
			}
		}
	}
    return 1;
}

public OnPlayerExitVehicle(playerid, vehicleid)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

	EnteringVehID[playerid] = INVALID_VEHICLE_ID;
	return 1;
}

stock Impl_OnPlayerStateChange(playerid, newstate, oldstate)
{
	if(newstate != _:PLAYER_STATE_NONE && newstate != _:PLAYER_STATE_SPECTATING)
	{
		if(!AVC_PConnected[playerid] && !CustomChar_IsRegStudio(playerid))
		{
			SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Fake Login. "YELLOW"[SCN]");
			return KickEx(playerid);
		}
	}

	if(newstate == _:PLAYER_STATE_DRIVER) //naik
	{
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			return KickEx(playerid);
		}

		if(AC_LastState[playerid] == newstate && AC_LastStateTime[playerid] != 0 && (GetTickCount() - AC_LastStateTime[playerid]) < 900)
		{
			SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}diduga Car Grabber.", GetName(playerid), playerid);
		}
		SavingVehID[playerid] = GetPlayerVehicleID(playerid);

		if(GetPlayerVehicleID(playerid) != EnteringVehID[playerid])
		{

		}
		else
		{
			ValidVehicleDriver[SavingVehID[playerid]] = playerid;
		}

		if(ValidVehicleDriver[SavingVehID[playerid]] != INVALID_PLAYER_ID)
		{
			if(GetVehicleDriver(SavingVehID[playerid]) != ValidVehicleDriver[SavingVehID[playerid]])
			{
				StopRunningAnimation(playerid);
				RemovePlayerFromVehicle(playerid);
				SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You were kicked from the server on suspicion Trolling Car Jacked!");
				return KickEx(playerid);
			}
		}
	
		if(DestroyDynamicMapIcon(AccountData[playerid][pSharedGPSIcon]))
			AccountData[playerid][pSharedGPSIcon] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

		if(AccountData[playerid][pKnockdown] && !AccountData[playerid][pDetained])
        {
			new Float:slx, Float:sly, Float:slz;
			GetPlayerPos(playerid, slx, sly, slz);
			SetPlayerPos(playerid, slx, sly, slz + 3.5);
			return 1;
        }

		foreach(new pv : PvtVehicles)
		{
			if(SavingVehID[playerid] == PlayerVehicle[pv][pVehPhysic])
			{
				if(IsABike(SavingVehID[playerid]) || GetVehicleModel(SavingVehID[playerid]) == 424)
				{
					if(VehicleCore[SavingVehID[playerid]][vCoreLocked])
					{
						new Float:slx, Float:sly, Float:slz;
						GetPlayerPos(playerid, slx, sly, slz);
						SetPlayerPos(playerid, slx, sly, slz + 3.5);
						ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");
						return 1;
					}
				}

				if(PlayerVehicle[pv][pVehTireLocked])
				{
					new Float:slx, Float:sly, Float:slz;
					GetPlayerPos(playerid, slx, sly, slz);
					SetPlayerPos(playerid, slx, sly, slz + 3.5);
					ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang dalam kondisi tirelocked!");
					return 1;
				}
			}
		}

		foreach(new i : Player) if(i != playerid)
		{
			if(AccountData[i][pSpawned] && AccountData[i][pSpec] != INVALID_PLAYER_ID)
			{
				if(AccountData[i][pSpec] == playerid)
				{
					PlayerSpectateVehicle(i, SavingVehID[playerid]);
				}
			}
		}

		if(ShowroomBuyType[playerid] == -1)
		{
			
			ShowSpeedoUI(playerid);
			ShowCompassUI(playerid);
		}

		if(IsAMowingSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pMowingSidejobDelay] > 0)
			{
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
				ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda masih memiliki delay %d menit.", AccountData[playerid][pMowingSidejobDelay]/60));
                RemovePlayerFromVehicle(playerid);
                SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
				return 1;
			}

            if(AccountData[playerid][pSideJob] != SIDEJOB_MOWING)
            {
                Dialog_Show(playerid, "SidejobMowing", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Sidejob Mowing", "Apakah anda ingin memulai tugas mowing?\nAnda akan menerima bayaran berdasarkan jumlah rumput yang anda potong.", "Yes", "No");
            }
		}

		if(IsASweeperSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pSweeperSidejobDelay] > 0)
			{
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
				ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda masih memiliki delay %d menit.", AccountData[playerid][pSweeperSidejobDelay]/60));
                RemovePlayerFromVehicle(playerid);
                SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
				return 1;
			}

			if(AccountData[playerid][pSideJob] != SIDEJOB_SWEEPER)
            {
                Dialog_Show(playerid, "SidejobSweeper", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Sidejob Sweeper", "Apakah anda ingin memulai tugas sweeper?\nAnda akan menerima bayaran setelah membersihkan jalanan.", "Yes", "No");
            }
		}

		if(IsAForkliftSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pForkliftSidejobDelay] > 0)
			{
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
				ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda masih memiliki delay %d menit.", AccountData[playerid][pForkliftSidejobDelay]/60));
                RemovePlayerFromVehicle(playerid);
                SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
				return 1;
			}

            if(AccountData[playerid][pSideJob] != SIDEJOB_FORKLIFT)
            {
                Dialog_Show(playerid, "SidejobForklift", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Sidejob Forklift", "Apakah anda ingin memulai tugas forklift?\nAnda akan menerima bayaran setelah membongkar muat 10 crates.", "Yes", "No");
            }
		}

		if(IsATrashCollectorSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pTrashCollectorDelay] > 0)
			{
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
				ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Anda masih memiliki delay %d menit.", AccountData[playerid][pTrashCollectorDelay]/60));
                RemovePlayerFromVehicle(playerid);
                SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
				return 1;
			}

			if(TrashCollectorPlayerVeh[playerid] == SavingVehID[playerid])
			{
				TrashCollectorLeavingTime[playerid] = 0;
				SetVehicleParamsForPlayer(TrashCollectorPlayerVeh[playerid], playerid, 0, 0);
				Streamer_Update(playerid, -1);
			}

            if(AccountData[playerid][pSideJob] != SIDEJOB_TRASHCOLLECTOR)
            {
                Dialog_Show(playerid, "SidejobTrashCollector", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Sidejob Trash Collector", "Apakah anda ingin memulai tugas trash collector?\nAnda akan menerima bayaran setelah mengangkut 25 trash.", "Yes", "No");
            }
		}

		if(SavingVehID[playerid] == g_CarstealCarPhysic[playerid])
		{
			if(g_CarstealCarPhysic[playerid] != INVALID_VEHICLE_ID)
			{
				if(!AccountData[playerid][pDuringCarsteal])
				{
					ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki akses atas kendaraan ini!");
					RemovePlayerFromVehicle(playerid);
					return 1;
				}

				if(g_CarstealCarDelivered[playerid])
				{
					ShowTDN(playerid, NOTIFICATION_ERROR, "Mohon lakukan pembongkaran spare part kendaraan secepatnya!");
					RemovePlayerFromVehicle(playerid);
					return 1;
				}

				new pltcstl[128];
				format(pltcstl, sizeof(pltcstl), ""RED"DICURI");
				SetVehicleNumberPlate(g_CarstealCarPhysic[playerid], pltcstl);
				ShowFivemNotify(playerid, "Nexvorin Roleplay~n~CAR STEAL", "Anda telah menemukan kendaraannya, kembalikan kepada gangster", "hud:radar_qmark", 25);

				ResetAllRaceCP(playerid);
				
				AccountData[playerid][pCarstealRCP] = CreateDynamicRaceCP(1, 930.0488,2079.8757,10.8203, 930.0488,2079.8757,10.8203, 3.5, 0, 0, playerid, 10000.00, -1, 0);
				
				if(!g_CarstealCarFound[playerid])
				{
					new Float:crstlX, Float:crstlY, Float:crstlZ;
					GetVehiclePos(g_CarstealCarPhysic[playerid], crstlX, crstlY, crstlZ);
					foreach(new i : LSPDDuty)
					{
						ShowFivemNotify(i, "Nexvorin Roleplay~n~CAR STEAL", sprintf("Pencurian kendaraan %s berlangsung di %s", GetVehicleModelName(GetVehicleModel(g_CarstealCarPhysic[playerid])), GetLocation(crstlX, crstlY, crstlZ)), "hud:radar_qmark", 25);
			
						if(DestroyDynamicMapIcon(AccountData[playerid][g_CarstealIcon][i]))
							AccountData[playerid][g_CarstealIcon][i] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

						AccountData[playerid][g_CarstealIcon][i] = CreateDynamicMapIcon(crstlX, crstlY, crstlZ, 0, Y_TOMATO, -1, -1, i, 10000.00, MAPICON_GLOBAL, -1, 0);
					}
				}
				g_CarstealCarFound[playerid] = true;
			}
		}

		if(IsAJobVehicle(SavingVehID[playerid]))
		{
			if(JobVehicle[playerid] != SavingVehID[playerid])
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Ini bukanlah kendaraan job anda!");
				return 1;
			}
		}

		if(IsLSPDVehicle(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pFaction] != FACTION_LSPD)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Kepolisian Nexvorin !");
				return 1;
			}
		}

		if(IsLSFDVehicle(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pFaction] != FACTION_LSFD)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Paramedis Nexvorin !");
				return 1;
			}
		}

		if(IsSAGOVVehicle(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pFaction] != FACTION_SAGOV)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Pemerintah Kota Nexvorin !");
				return 1;
			}
		}

		if(IsUberVehicle(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pFaction] != FACTION_UBER)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Uber!");
				return 1;
			}
		}

		if(IsTexasVehicle(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pFaction] != FACTION_LOUNGE)
			{
				new Float:slx, Float:sly, Float:slz;
				GetPlayerPos(playerid, slx, sly, slz);
				SetPlayerPos(playerid, slx, sly, slz + 3.5);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari Pedagang!");
				return 1;
			}
		}
		if(ShowroomBuyType[playerid] == -1)
		{
			if(IsEngineVehicle(SavingVehID[playerid]))
			{
				if(!GetEngineStatus(SavingVehID[playerid]) && !AccountData[playerid][pTurningEngine])
				{
					AccountData[playerid][pTurningEngine] = true;
					SendRPMeAboveHead(playerid, "Mencoba menghidupkan mesin kendaraannya.");
					SetTimerEx("EngineStatus", 2000, false, "id", playerid, SavingVehID[playerid]);
				}
			}
			AC_LastStateTime[playerid] = GetTickCount();
		}
	}

	if(newstate == _:PLAYER_STATE_WASTED && OJailData[playerid][jailTime] < 1)
    {
		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			return KickEx(playerid);
		}

		if(AccountData[playerid][pInEvent])
		{
			ResetPlayerWeapons(playerid);

			if(EventInfo[eventType] == 1)
			{
				if(Iter_Contains(EvRedTeam, playerid))
				{
					SetSpawnInfo(playerid, 1, EventInfo[redSkin], EventInfo[redSpawn][0], EventInfo[redSpawn][1], EventInfo[redSpawn][2], EventInfo[redSpawn][3], WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
				}

				if(Iter_Contains(EvBlueTeam, playerid))
				{
					SetSpawnInfo(playerid, 2, EventInfo[blueSkin], EventInfo[blueSpawn][0], EventInfo[blueSpawn][1], EventInfo[blueSpawn][2], EventInfo[blueSpawn][3], WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
				}
			}
			else if(EventInfo[eventType] == 3)
			{
				if(Iter_Contains(EvZombieTeam, playerid))
				{
					SetSpawnInfo(playerid, 2, 162, EventInfo[zombieSpawn][0], EventInfo[zombieSpawn][1], EventInfo[zombieSpawn][2], EventInfo[zombieSpawn][3], WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
				}

				if(Iter_Contains(EvHumanTeam, playerid))
				{
					SetSpawnInfo(playerid, 1, AccountData[playerid][pSkin], EventInfo[humanSpawn][0], EventInfo[humanSpawn][1], EventInfo[humanSpawn][2], EventInfo[humanSpawn][3], WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
				}
			}
			else if(EventInfo[eventType] == 5)
			{
				if(!AccountData[playerid][pIsUsingUniform])
					SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2], AccountData[playerid][pPos][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
				else
					SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pUniform], AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2], AccountData[playerid][pPos][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			}
		}
		else
		{
			GetPlayerArmour(playerid, AccountData[playerid][pArmor]);

			AccountData[playerid][pWorld] = GetPlayerVirtualWorld(playerid);
			AccountData[playerid][pInterior] = GetPlayerInterior(playerid);

			AccountData[playerid][pAccDeathTime] = gettime() + 480;
			AccountData[playerid][pKnockdown] = true;
			AccountData[playerid][pKnockdownTime] = 3600;

			static frmtsql[215];
			mysql_format(g_SQL, frmtsql, sizeof(frmtsql), "UPDATE `player_characters` SET `Char_Knockdown` = 1, `Char_KnockdownTime` = 1800 WHERE `pID` = %d", AccountData[playerid][pID]);
			mysql_pquery(g_SQL, frmtsql);

			GetPlayerPos(playerid, AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2]);
			
			if(!AccountData[playerid][pIsUsingUniform])
			{
				SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2], 0.0, WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
			}
			else
			{
				SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pUniform], AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2], 0.0, WEAPON:0, 0, WEAPON:false, 0, WEAPON:false, 0);
			}

			if(Iter_Count(LSFDDuty) < 2)
				SendClientMessage(playerid, -1, "Anda pingsan tetapi tidak ada MEDIS yang bertugas, gunakan "YELLOW"'/medic' "WHITE"untuk memanggil dokter lokal.");
		}

		if(SavingVehID[playerid] != INVALID_VEHICLE_ID)
		{
			ValidVehicleDriver[SavingVehID[playerid]] = INVALID_PLAYER_ID;
		}
	}

	if(newstate == _:PLAYER_STATE_PASSENGER) //naik penumpang
    {
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			return KickEx(playerid);
		}

		if(AC_LastState[playerid] == newstate && AC_LastStateTime[playerid] != 0 && (GetTickCount() - AC_LastStateTime[playerid]) < 900)
		{
			SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}diduga Car Grabber.", GetName(playerid), playerid);
		}
		SavingVehID[playerid] = GetPlayerVehicleID(playerid);
		
		foreach(new i : Player) if(i != playerid)
		{
			if(AccountData[i][pSpawned] && AccountData[i][pSpec] != INVALID_PLAYER_ID)
			{
				if(AccountData[i][pSpec] == playerid)
				{
					PlayerSpectateVehicle(i, SavingVehID[playerid]);
				}
			}
		}

		ShowRadarMapForPlayer(playerid);
		if(GetPlayerVehicleID(playerid) != EnteringVehID[playerid])
		{
			SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena diduga Vehicle Troll!");
			KickEx(playerid);
			return 1;
		}

		AC_LastStateTime[playerid] = GetTickCount();

		if(AccountData[playerid][pKnockdown] && !AccountData[playerid][pDetained])
        {
			RemovePlayerFromVehicle(playerid);
			return 1;
        }

		if(IsABike(SavingVehID[playerid]))
		{
			if(IsEngineVehicle(SavingVehID[playerid])) //motor mesin
			{
				new randhelmet = random(5);
				switch(randhelmet)
				{
					case 0:
					{
						SetPlayerAttachedObject(playerid,0,18978,2,0.06,0.02,0.00,0.0,89.0,89.0,1.10,0.89,1.00);
					}
					case 1:
					{
						SetPlayerAttachedObject(playerid,0,18977,2,0.06,0.02,0.00,0.0,89.0,89.0,1.10,0.89,1.00);
					}
					case 2:
					{
						SetPlayerAttachedObject(playerid,0,18979,2,0.06,0.02,0.00,0.0,89.0,89.0,1.10,0.89,1.00);
					}
					case 4:
					{
						SetPlayerAttachedObject(playerid,0,18645,2,0.06,0.02,0.00,0.0,89.0,89.0,1.10,0.89,1.00);
					}
					default:
					{
						SetPlayerAttachedObject(playerid,0,18978,2,0.06,0.02,0.00,0.0,89.0,89.0,1.10,0.89,1.00);
					}
				}
			}
			else //sepeda
			{
				SetPlayerAttachedObject(playerid,0,19102,2,0.15,0.00,0.00,0.0,0.0,0.0,1.14,1.10,1.11);
			}
		}
	}

	if(oldstate == _:PLAYER_STATE_PASSENGER && newstate == _:PLAYER_STATE_ONFOOT) //turun penumpang
	{
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			return KickEx(playerid);
		}

		if(AC_LastState[playerid] == newstate && AC_LastStateTime[playerid] != 0 && (GetTickCount() - AC_LastStateTime[playerid]) < 900)
		{
			SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}diduga Car Grabber.", GetName(playerid), playerid);
		}

		EnteringVehID[playerid] = INVALID_VEHICLE_ID;
		SavingVehID[playerid] = INVALID_VEHICLE_ID;

		foreach(new i : Player) if(i != playerid)
		{
			if(AccountData[i][pSpawned] && AccountData[i][pSpec] != INVALID_PLAYER_ID)
			{
				if(AccountData[i][pSpec] == playerid)
				{
					PlayerSpectatePlayer(i, playerid);
				}
			}
		}
		AC_LastStateTime[playerid] = GetTickCount();

		RemovePlayerAttachedObject(playerid, 0);

		if(pToys[playerid][0][toy_model] != 0)
		{
			SetPlayerAttachedObject(playerid,
			0,
			pToys[playerid][0][toy_model],
			pToys[playerid][0][toy_bone],
			pToys[playerid][0][toy_x],
			pToys[playerid][0][toy_y],
			pToys[playerid][0][toy_z],
			pToys[playerid][0][toy_rx],
			pToys[playerid][0][toy_ry],
			pToys[playerid][0][toy_rz],
			pToys[playerid][0][toy_sx],
			pToys[playerid][0][toy_sy],
			pToys[playerid][0][toy_sz],
			pToys[playerid][0][matcolor1][4],
			pToys[playerid][0][matcolor2][4]);
		}

		if(AccountData[playerid][pBuckledOn])
		{
			AccountData[playerid][pBuckledOn] = false;
			SendRPMeAboveHead(playerid, "Melepaskan sabuk pengamannya.");
		}
	}

	if(oldstate == _:PLAYER_STATE_DRIVER && newstate == _:PLAYER_STATE_ONFOOT) //turun
	{
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			return KickEx(playerid);
		}

		if(AC_LastState[playerid] == newstate && AC_LastStateTime[playerid] != 0 && (GetTickCount() - AC_LastStateTime[playerid]) < 900)
		{
			SendStaffMessage(Y_RED, "[AntiCheat] "YELLOW"%s(%i) {DBD7D2}diduga Car Grabber.", GetName(playerid), playerid);
		}

		foreach(new i : Player) if(i != playerid)
		{
			if(AccountData[i][pSpawned] && AccountData[i][pSpec] != INVALID_PLAYER_ID)
			{
				if(AccountData[i][pSpec] == playerid)
				{
					TogglePlayerSpectating(i, true);
					PlayerSpectatePlayer(i, playerid);
				}
			}
		}

		if(DestroyDynamicMapIcon(AccountData[playerid][pSharedGPSIcon]))
			AccountData[playerid][pSharedGPSIcon] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;

		if(AccountData[playerid][pInEvent])
		{
			ResetPlayerWeapons(playerid);

			if(Iter_Contains(EvBlueTeam, playerid))
				Iter_Remove(EvBlueTeam, playerid);
			
			if(Iter_Contains(EvRedTeam, playerid))
				Iter_Remove(EvRedTeam, playerid);

			if(Iter_Contains(EvHumanTeam, playerid))
				Iter_Remove(EvHumanTeam, playerid);
			
			if(Iter_Contains(EvZombieTeam, playerid))
				Iter_Remove(EvZombieTeam, playerid);
			
			if(Iter_Contains(InEvent, playerid))
				Iter_Remove(InEvent, playerid);

			LeaveEvent(playerid);

			SendClientMessage(playerid, -1, "[OOC Event] Anda dieleminasi dari event karena turun dari kendaraan.");

			if(EventInfo[eventType] == 2)
			{
				foreach(new i : InEvent)
				{
					SendClientMessageEx(i, X11_YELLOW, "[OOC Event] "RED"%s "YELLOW"telah tereleminasi karena turun dari kendaraan.", AccountData[playerid][pName]);
				}
			}
		}

		foreach(new pv : PvtVehicles)
		{
			if(PlayerVehicle[pv][pVehPhysic] == SavingVehID[playerid])
			{
				Vehicle_GetStatus(pv);
			}
		}

		if(IsAMowingSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pSideJob] == SIDEJOB_MOWING)
			{
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda turun dari kendaraan, tugas mowing telah dinyatakan gagal.");
				CancelMowingSideJob(playerid);
			}
		}

		if(IsASweeperSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pSideJob] == SIDEJOB_SWEEPER)
			{
				if(DestroyDynamicCP(SweeperCP[playerid]))
					SweeperCP[playerid] = STREAMER_TAG_CP: INVALID_STREAMER_ID;

				AccountData[playerid][pSideJob] = SIDEJOB_NONE;
				SweeperCPPath[playerid] = 0;
				SweeperRute[playerid] = -1;
				AccountData[playerid][pSweeperSidejobDelay] = 1800;

				SetTimerEx("RespawnPV", 1000, false, "d", SavingVehID[playerid]);
				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda turun dari kendaraan, tugas sweeper telah dinyatakan gagal.");
			}
		}

		if(IsAForkliftSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pSideJob] == SIDEJOB_FORKLIFT)
			{
				ForkliftUnloadedCrate[playerid] = 0;
				AccountData[playerid][pSideJob] = SIDEJOB_NONE;

				AccountData[playerid][pForkliftSidejobDelay] = 1800;

				SetTimerEx("RespawnPV", 1000, false, "d", SavingVehID[playerid]);

				if(DestroyDynamicCP(ForkliftCP[playerid]))
					ForkliftCP[playerid] = STREAMER_TAG_CP: INVALID_STREAMER_ID;

				if(DestroyDynamicCP(ForkliftReturnCP[playerid]))
					ForkliftReturnCP[playerid] = STREAMER_TAG_CP: INVALID_STREAMER_ID;

				if(DestroyDynamicCP(UnloadForkliftCP[playerid]))
					UnloadForkliftCP[playerid] = STREAMER_TAG_CP: INVALID_STREAMER_ID;

				if(DestroyDynamicObject(ForkliftCrateObj[playerid]))
					ForkliftCrateObj[playerid] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;

				TogglePlayerControllable(playerid, true);

				ShowTDN(playerid, NOTIFICATION_ERROR, "Anda turun dari kendaraan, tugas forklift telah dinyatakan gagal.");
			}
		}

		if(IsATrashCollectorSidejobVeh(SavingVehID[playerid]))
		{
			if(AccountData[playerid][pSideJob] == SIDEJOB_TRASHCOLLECTOR)
			{
				SetVehicleParamsForPlayer(TrashCollectorPlayerVeh[playerid], playerid, 1, 0);
				TrashCollectorLeavingTime[playerid] = 60;
			}
		}
		FooterHide(playerid);

		if(IsEngineVehicle(SavingVehID[playerid]) && GetEngineStatus(SavingVehID[playerid]))
		{
			SwitchVehicleLight(SavingVehID[playerid], false);
			SwitchVehicleEngine(SavingVehID[playerid], false);

			AccountData[playerid][pTurningEngine] = false;
			SendRPMeAboveHead(playerid, "Mematikan mesin kendaraannya.");
		}

		if(ShowroomBuyType[playerid] == -1)
		{
			HideSpeedoUI(playerid);
			
		}
		if(SavingVehID[playerid] != INVALID_VEHICLE_ID)
			ValidVehicleDriver[SavingVehID[playerid]] = INVALID_PLAYER_ID;

		EnteringVehID[playerid] = INVALID_VEHICLE_ID;
		SavingVehID[playerid] = INVALID_VEHICLE_ID;

		AC_LastStateTime[playerid] = GetTickCount();
		
		RemovePlayerAttachedObject(playerid, 0);

		if(pToys[playerid][0][toy_model] != 0)
		{
			SetPlayerAttachedObject(playerid,
			0,
			pToys[playerid][0][toy_model],
			pToys[playerid][0][toy_bone],
			pToys[playerid][0][toy_x],
			pToys[playerid][0][toy_y],
			pToys[playerid][0][toy_z],
			pToys[playerid][0][toy_rx],
			pToys[playerid][0][toy_ry],
			pToys[playerid][0][toy_rz],
			pToys[playerid][0][toy_sx],
			pToys[playerid][0][toy_sy],
			pToys[playerid][0][toy_sz],
			pToys[playerid][0][matcolor1][4],
			pToys[playerid][0][matcolor2][4]);
		}

		if(AccountData[playerid][pBuckledOn])
		{
			AccountData[playerid][pBuckledOn] = false;
			SendRPMeAboveHead(playerid, "Melepaskan sabuk pengamannya.");
		}
	}

	if(newstate == _:PLAYER_STATE_ONFOOT)
	{
		if(SavingVehID[playerid] != INVALID_VEHICLE_ID)
		{
			ValidVehicleDriver[SavingVehID[playerid]] = INVALID_PLAYER_ID;
		}
	}
	AC_LastState[playerid] = oldstate;
	return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	return Impl_OnPlayerStateChange(playerid, _:newstate, _:oldstate);
}

stock Impl_OnPlayerClickPlayer(playerid, clickedplayerid)
{
	if(AccountData[playerid][pSpawned])
	{
		if(AccountData[playerid][pAdmin] != 0)
		{
			if(AccountData[playerid][pAdminDuty])
			{
				ShowPlayerStats(playerid, clickedplayerid);
			}
		}
	}
	return 1;
}

public OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)
{
	return Impl_OnPlayerClickPlayer(playerid, clickedplayerid);
}


public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)
{
    if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned])
        return Kick(playerid);

    if(AccountData[playerid][pSpawned])
    {
        if(AccountData[playerid][pAdmin] != 0)
        {
            if(AccountData[playerid][pAdminDuty])
            {
                if(IsPlayerInAnyVehicle(playerid))
                {
                    SetVehiclePos(GetPlayerVehicleID(playerid), fX, fY, fZ);
                }
                else
                {
                    SetPlayerPos(playerid, fX, fY, fZ);
                }

                Anticheat[playerid][acImmunity] = gettime() + 5;
                return 1;
            }
        }

        if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_PASSENGER)
        {
            new driverid = GetVehicleDriver(GetPlayerVehicleID(playerid));

            if(driverid != INVALID_PLAYER_ID)
            {
                if(DestroyDynamicMapIcon(AccountData[driverid][pSharedGPSIcon]))
                {
                    AccountData[driverid][pSharedGPSIcon] = STREAMER_TAG_MAP_ICON: INVALID_STREAMER_ID;
                }

                AccountData[driverid][pHasSharedGPS] = true;

                AccountData[driverid][pSharedGPSIcon] = CreateDynamicMapIcon(
                    fX,
                    fY,
                    fZ,
                    0,
                    0xFF99A4FF,
                    -1,
                    -1,
                    driverid,
                    10000.00,
                    MAPICON_GLOBAL,
                    -1,
                    0
                );

                HudMapSetWaypoint(driverid, fX, fY, fZ);

                ShowTDN(driverid, NOTIFICATION_INFO, "Seseorang telah menandai lokasi di map anda.");

                return 1;
            }
        }

        HudMapSetWaypoint(playerid, fX, fY, fZ);
    }

    return 1;
}


OnPlayerUseItem(playerid, const name[])
{
	if(Inventory_GetItemID(playerid, name) == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki item tersebut!");

	new const itemnames[][32] = {
		"Elektronik Rusak",
		"Ayam",
		"Ayam Potong",
		"Ayam Kemas",
		"Minyak Bumi",
		"Minyak Saringan",
		"Minyak",
		"Ikan",
		"Batu",
		"Batu Cucian",
		"Tembaga",
		"Besi",
		"Emas",
		"Berlian",
		"Plastik",
		"Kentang",
		"Kubis",
		"Bawang",
		"Tomat",
		"Kentang Potong",
		"Kubis Potong",
		"Bawang Potong",
		"Tomat Potong",
		"Air",
		"Gula",
		"Micin",
		"Kertas",
		"Cangkul",
		"Cabai",
		"Tebu",
		"Padi",
		"Chili Sauce",
		"Rice",
		"Sampah Makanan",
		"Botol",
		"Linggis",
		"Kunci T",
		"Alat Hack",
		"Obeng",
		"Komponen",
		"Medkit",
		"Daun Ganja",
		"Efedrin",
		"Stimulan",
		"Sabu Kristal",
		"Hunt Ammo",
		"Daging",
		"Tanduk",
		"Kulit"
    };

	for(new x; x < sizeof(itemnames); x++)
	{
		if(!strcmp(name, itemnames[x]))
		{
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item ini tidak dapat digunakan!");
		}
	}

	if(!strcmp(name, "Ransel"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pOpenBackpackTimer[playerid] = true;

		SendRPMeAboveHead(playerid, "Mengambil ransel dan membukanya.");
	}

	else if(!strcmp(name, "Toolkit"))
	{
		new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
		if(vehid != INVALID_VEHICLE_ID)
		{
			Inventory_Remove(playerid, name);

			ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);

			ShowItemBox(playerid, "Toolkit", "Removed 1x", 19921, 5);

			AccountData[playerid][pActivityTime] = 1;
			PB_SetLabel(playerid, "MEMPERBAIKI");
			ShowProgressBar(playerid);

			SendRPMeAboveHead(playerid, "Memperbaiki kendaraannya dengan toolkit.");

			Inventory_Close(playerid);

			AccountData[playerid][pTempVehID] = vehid;
			pRepairingToolkitTimer[playerid] = true;
		}
	}

	else if(!strcmp(name, "BBQ Delicy"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan BBQ Delicy.");

		Inventory_Close(playerid);

		pOpenShotDeluxeTimer[playerid] = true;
	}

	else if(!strcmp(name, "Buckshot Special"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Buckshot Special.");

		Inventory_Close(playerid);

		pOpenBuckshotSpecialTimer[playerid] = true;
	}
	else if(!strcmp(name, "Frenchy Velty"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Frenchy Velty.");

		Inventory_Close(playerid);

		pOpenTelaGoodieTimer[playerid] = true;
	}
	else if(!strcmp(name, "Rice Combo"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Rice Combo.");

		Inventory_Close(playerid);

		pOpenAndalasPrideTimer[playerid] = true;
	}
	else if(!strcmp(name, "Minang Combo"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Minang Combo.");

		Inventory_Close(playerid);

		pOpenMinangComboTimer[playerid] = true;
	}
	else if(!strcmp(name, "Malaya Shine"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Malaya Shine.");

		Inventory_Close(playerid);

		pOpenMalayaShineTimer[playerid] = true;
	}
	else if(!strcmp(name, "Fresh Solar"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Fresh Solar.");

		Inventory_Close(playerid);

		pOpenFreshSolarTimer[playerid] = true;
	}
	else if(!strcmp(name, "Softex Flash"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Softex Flash.");

		Inventory_Close(playerid);

		pOpenSoftexFlashTimer[playerid] = true;
	}
	else if(!strcmp(name, "Purple Sweet"))
	{
		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMBUKA");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Membuka paket makanan Purple Sweet.");

		Inventory_Close(playerid);

		pOpenPurpleSweetTimer[playerid] = true;
	}

	else if(!strcmp(name, "Skateboard"))
	{
		if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");

		Inventory_Close(playerid);

		if(AccountData[playerid][pHoldingSkate])
		{
			ApplyAnimation(playerid,"ped","FALL_COLLAPSE",4.1,false,true,true,false,0,SYNC_ALL);
			AccountData[playerid][pHoldingSkate] = false;
			AccountData[playerid][pSkating] = false;
			RemovePlayerAttachedObject(playerid, 9);
		}
		else
		{
			AccountData[playerid][pHoldingSkate] = true;
			SetPlayerAttachedObject(playerid, 9, 19878, 6, -0.073999, 0.000000, 0.000000, -86.399948, 1.800001, 82.200019, 1.000000, 1.000000, 1.000000);
		}
	}

	else if(!strcmp(name, "Karung Goni"))
	{
		Inventory_Close(playerid);

		new frmxt[522], frmline[48], count = 0;

		foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 3.2)) 
		{
			if (i % 2 == 0) {
				format(frmline, sizeof(frmline), ""WHITE"Player ID - (%d)\n", i); strcat(frmxt, frmline, sizeof(frmxt));
			}
			else {
				format(frmline, sizeof(frmline), ""GRAY"Player ID - (%d)\n", i); strcat(frmxt, frmline, sizeof(frmxt));
			}
			if(count < (100)) NearestUser[playerid][count++] = i;
		}

		if(count == 0) 
		{
			PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
			return Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Karung Goni", "Tidak ada pemain terdekat!", "Tutup", "");
		}

		Dialog_Show(playerid, "Blindfold", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Karung Goni", frmxt, "Pilih", "Batal");
	}

	else if(!strcmp(name, "Senter"))
	{
		Inventory_Close(playerid);

		if(AccountData[playerid][pHoldFlashlight])
		{
			StopLoopingAnim(playerid);
			AccountData[playerid][pHoldFlashlight] = false;
			AccountData[playerid][pFlashlightOn] = false;
			RemovePlayerAttachedObject(playerid, 1);
			RemovePlayerAttachedObject(playerid, 9);

			if(pToys[playerid][1][toy_model] != 0)
			{
				SetPlayerAttachedObject(playerid,
				1,
				pToys[playerid][1][toy_model],
				pToys[playerid][1][toy_bone],
				pToys[playerid][1][toy_x],
				pToys[playerid][1][toy_y],
				pToys[playerid][1][toy_z],
				pToys[playerid][1][toy_rx],
				pToys[playerid][1][toy_ry],
				pToys[playerid][1][toy_rz],
				pToys[playerid][1][toy_sx],
				pToys[playerid][1][toy_sy],
				pToys[playerid][1][toy_sz],
				pToys[playerid][1][matcolor1][4],
				pToys[playerid][1][matcolor2][4]);
			}
		}
		else
		{
			AccountData[playerid][pHoldFlashlight] = true;
			AccountData[playerid][pFlashlightOn] = false;
			ApplyAnimation(playerid, "ped", "phone_talk", 2.00, true, true, true, true, 1, SYNC_ALL);
			SetPlayerAttachedObject(playerid, 9, 18641, 6, 0.096000, 0.006999, -0.054000, -26.000022, -21.500000, 0.000000, 1.000000, 1.000000, 1.000000);

			SendClientMessage(playerid, -1, "Gunakan "YELLOW"tombol 'ALT' "WHITE"untuk menyalakan/mematikan lampu flashlight.");
		}
	}

	else if(!strcmp(name, "Disposable Phone"))
	{
		if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");
		if(AccountData[playerid][pFamily] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Item ini hanya dapat digunakan oleh member family official!");
		
		Inventory_Close(playerid);

		Dialog_Show(playerid, "DisposPhoneCatalog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Order Gun & Equipment", 
        "Item\tPrice\n\
		Colt-45\t$3,000\n\
        "GRAY"Desert Eagle\t"GRAY"$7,000\n\
        Shotgun\t$6,000\n\
        "GRAY"Tec-9\t"GRAY"$7,000\n\
        Uzi\t$7,000", "Pilih", "Batal");
	}

	else if(!strcmp(name, "Pilox"))
	{
		if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");
		
		Inventory_Close(playerid);

		if(CountingPlayerTags(playerid) >= GetPlayerTagLimit(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai batas slot tagging maksimal!");
		
		Dialog_Show(playerid, "GraffitiAdd", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Add Graffiti", 
		"Mohon masukkan tulisan graffiti yang ingin dibuat:\n\
		(n) = text akan berada di bawah/baris baru.\n\
		(r) = warna text merah.\n\
		(b) = warna text hitam.\n\
		(y) = warna text kuning.\n\
		(bl) = warna text biru.\n\
		(g) = warna text hijau.\n\
		(o) = warna text orange.\n\
		(w) = warna text putih.", "Input", "Batal");
	}

	else if(!strcmp(name, "Bibit Cabai"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(!IsPlayerInDynamicArea(playerid, FarmingZone1) && !IsPlayerInDynamicArea(playerid, FarmingZone2) && !IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di area ladang!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		PlayerFarmerVars[playerid][pDuringPlantingSeed] = true;

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit cabai dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Cabai");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_CABAI;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(810, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 1.5, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Bibit Tebu"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(!IsPlayerInDynamicArea(playerid, FarmingZone1) && !IsPlayerInDynamicArea(playerid, FarmingZone2) && !IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di area ladang!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit tebu dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Tebu");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_TEBU;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(806, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 2.6, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Bibit Padi"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(!IsPlayerInDynamicArea(playerid, FarmingZone1) && !IsPlayerInDynamicArea(playerid, FarmingZone2) && !IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di area ladang!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit padi dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Padi");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_PADI;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(861, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 1.9, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Bibit Strawberry"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(IsPlayerInDynamicArea(playerid, FarmingZone1) || IsPlayerInDynamicArea(playerid, FarmingZone2) || IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bibit ini tidak dapat ditanam di ladang ini!");
		if(!IsPlayerInDynamicArea(playerid, FarmingFruitZone)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di ladang seharusnya!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		PlayerFarmerVars[playerid][pDuringPlantingSeed] = true;

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit strawberry dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Strawberry");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_STRAWBERRY;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(810, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 1.5, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Bibit Jeruk"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(IsPlayerInDynamicArea(playerid, FarmingZone1) || IsPlayerInDynamicArea(playerid, FarmingZone2) || IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bibit ini tidak dapat ditanam di ladang ini!");
		if(!IsPlayerInDynamicArea(playerid, FarmingFruitZone)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di ladang seharusnya!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		PlayerFarmerVars[playerid][pDuringPlantingSeed] = true;

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit jeruk dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Jeruk");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_JERUK;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(810, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 1.5, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Bibit Anggur"))
	{
		if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
		if(IsPlayerInDynamicArea(playerid, FarmingZone1) || IsPlayerInDynamicArea(playerid, FarmingZone2) || IsPlayerInDynamicArea(playerid, FarmingZone3)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bibit ini tidak dapat ditanam di ladang ini!");
		if(!IsPlayerInDynamicArea(playerid, FarmingFruitZone)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di ladang seharusnya!");
		if(IsPlayerNearFromPlant(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda terlalu dekat dengan tanaman lain!");
		if(!PlayerHasItem(playerid, "Cangkul")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Cangkul!");

		new id = Iter_Free(FarmPlants);
		if(id <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Total tanaman di ladang sudah mencapai batas maksimum server!");
		
		if(PlayerFarmerVars[playerid][pDuringPlantingSeed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sedang proses menanam suatu bibit, mohon tunggu beberapa saat jangan spam!");

		new brokenObeng = RandomEx(0, 100);
		switch(brokenObeng)
		{
			case 99:
			{
				Inventory_Remove(playerid, "Cangkul");
				return SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Sayang sekali, tidak sengaja anda merusak cangkul.");
			}
		}

		PlayerFarmerVars[playerid][pDuringPlantingSeed] = true;

		ApplyAnimation(playerid, "WUZI", "Wuzi_grnd_chk", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendRPMeAboveHead(playerid, "Menanam bibit anggur dengan bantuan kedua tangan.");

		Inventory_Close(playerid);

		Inventory_Remove(playerid, "Bibit Anggur");
		GetPlayerPos(playerid, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2]);
		FarmerPlant[id][Type] = FARMER_PLANT_ANGGUR;
		FarmerPlant[id][ReadyHarvest] = false;
		FarmerPlant[id][DuringHarvest] = false;
		FarmerPlant[id][Watered] = false;
		FarmerPlant[id][DeadTimer] = 1800;
		FarmerPlant[id][SpawnTimer] = 900;
		FarmerPlant[id][FarmerPlantObject] = CreateDynamicObject(810, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2] - 1.5, 0.0, 0.0, 0.0, 0, 0, -1, 50.00, 50.00, -1);
		FarmerPlant[id][FarmerPlantCP] = CreateDynamicCP(FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], 1.5, 0, 0, -1, 0.85, -1, 0);
		Iter_Add(FarmPlants, id);

		static query[555];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `farmplants` SET `id`=%d, `posX`='%.2f', `posY`='%.2f', `posZ`='%.2f', `plantType`=%d, `spawnTimer`=%d", id, FarmerPlant[id][Pos][0], FarmerPlant[id][Pos][1], FarmerPlant[id][Pos][2], FarmerPlant[id][Type], FarmerPlant[id][SpawnTimer]);
		mysql_pquery(g_SQL, query, "OnPlantCreated", "ii", playerid, id);
		SetTimerEx("CooldownFarmPlant", 5255, false, "i", playerid);
	}

	else if(!strcmp(name, "Gulai Ayam"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 7;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Gulai Ayam", "Removed 1x", 2355, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Gulai Ayam dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Chicken BBQ"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 1;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Chicken BBQ", "Removed 1x", 2355, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Chicken BBQ dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Nasi Padang"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 5;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Nasi Padang", "Removed 1x", 2219, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Nasi Padang dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Roti Jala"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 6;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Roti Jala", "Removed 1x", 2355, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Roti Jala dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Donut"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 2;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Donut", "Removed 1x", 2221, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Donat dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "French Fries"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 3;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "French Fries", "Removed 1x", 2769, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil French Fries dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Fried Rice"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 4;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Fried Rice", "Removed 1x", 2219, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Fried Rice dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Burger"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 8;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Burger", "Removed 1x", 2880, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Burger dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Teriyaki"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 9;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Teriyaki", "Removed 1x", 2355, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Teriyaki dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Fried Chicken"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 10;
		AccountData[playerid][pEatingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk makan dan ~r~'/stopeating' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Fried Chicken", "Removed 1x", 2355, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Fried Chicken dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Snack"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pHunger] += 5;

		PlayEatingAnim(playerid, 19883, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Snack", "Removed 1x", 19565, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 6);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MAKAN");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Snack dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}
	else if(!strcmp(name, "Cereal"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");
		
		Inventory_Remove(playerid, name);
		AccountData[playerid][pHunger] += 5;
		
		PlayEatingAnim(playerid, 19883, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Cereal", "Removed 1x", 19562, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 6);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MAKAN");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Cereal dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}
	else if(!strcmp(name, "Nasi Uduk"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pHunger] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda kenyang dan tidak membutuhkan makanan untuk saat ini!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pHunger] += 15;

		PlayEatingAnim(playerid, 2769, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Nasi Uduk", "Removed 1x", 2769, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 6);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MAKAN");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Nasi Uduk dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}
	else if(!strcmp(name, "Air Mineral"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		
		Inventory_Remove(playerid, name);
		AccountData[playerid][pThirst] += 15;
		
		PlayDrinkingAnim(playerid, 19570, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Air Mineral", "Removed 1x", 19570, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 6);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Air Mineral dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}

	else if(!strcmp(name, "Es Lilin"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return  ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 7;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Es Lilin", "Removed 1x", 19565, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Es Lilin dan mengonsumsinya.");

		Inventory_Close(playerid);
	}

	else if(!strcmp(name, "Coca-Cola"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return  ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 8;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Coca-Cola", "Removed 1x", 2647, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Coca-Cola dan mengonsumsinya.");

		Inventory_Close(playerid);
	}

	else if(!strcmp(name, "Rootbeer"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return  ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 9;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Rootbeer", "Removed 1x", 1546, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Rootbeer dan mengonsumsinya.");

		Inventory_Close(playerid);
	}

	else if(!strcmp(name, "Guinness"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return  ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 10;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Guinness", "Removed 1x", 1669, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Guinness dan mengonsumsinya.");

		Inventory_Close(playerid);
	}

	else if(!strcmp(name, "Coconut Water"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return  ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		if(Inventory_GetItemID(playerid, "Sampah Makanan") == -1 && Inventory_GetFreeID(playerid) == -1)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda penuh, kosongkan satu slot terlebih dahulu!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 1;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Coconut Water", "Removed 1x", 19564, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Coconut Water dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Brewed Coffee"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 2;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Brewed Coffee", "Removed 1x", 19835, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Brewed Coffee dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Jus Timun"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 5;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Jus Timun", "Removed 1x", 1546, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Jus Timun dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Sirup Selasih"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 6;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Sirup Selasih", "Removed 1x", 1544, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Sirup Selasih dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Red Velvet"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 3;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Red Velvet", "Removed 1x", 1546, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Red Velvet dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Vanilla Milkshake"))
	{
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);
		AccountData[playerid][pEatingIndexID] = 4;
		AccountData[playerid][pDrinkingStep] = 5;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk minum dan ~r~'/stopdrinking' ~l~untuk berhenti.");

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Vanilla Milkshake", "Removed 1x", 19569, 4);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		SendRPMeAboveHead(playerid, "Mengambil Vanilla Milkshake dan mengonsumsinya.");

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Cola"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		
		Inventory_Remove(playerid, name);
		AccountData[playerid][pThirst] += 5;

		PlayDrinkingAnim(playerid, 2647, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Cola", "Removed 1x", 2647, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Cola dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}
	else if(!strcmp(name, "Sprunk"))
	{
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");
		if(Inventory_Count(playerid, "Sampah Makanan") >= 10) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus membuang Sampah Makanan terlebih dahulu!");
		if(AccountData[playerid][pThirst] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda tidak haus untuk saat ini!");
		
		Inventory_Remove(playerid, name);
		AccountData[playerid][pThirst] += 5;

		PlayDrinkingAnim(playerid, 2601, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);

		Inventory_Add(playerid, "Sampah Makanan", 2840);
		ShowItemBox(playerid, "Sprunk", "Removed 1x", 2601, 5);
		ShowItemBox(playerid, "Sampah Makanan", "Received 1x", 2840, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM");
		ShowProgressBar(playerid);

		SendRPMeAboveHead(playerid, "Mengambil Sprunk dan mengonsumsinya.");

		Inventory_Close(playerid);

		AccountData[playerid][pEatingDrinking] = true;
		pEatingBarTimer[playerid] = true;
	}

	else if(!strcmp(name, "Jerigen"))
	{
		if(!AccountData[playerid][pHoldingFuelCan])
		{
			AccountData[playerid][pHoldingFuelCan] = true;
			SetPlayerAttachedObject(playerid, 9, 1650, 6, 0.135999, 0.038000, 0.049999, 0.000000, -100.100059, 0.000000, 1.000000, 1.000000, 1.000000);

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid != INVALID_VEHICLE_ID)
			{
				if(DestroyDynamic3DTextLabel(g_GasProgressLabel[playerid]))
					g_GasProgressLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;

				g_GasProgressLabel[playerid] = CreateDynamic3DTextLabel("Tekan "GREEN"ALT "WHITE"untuk mengisi bbm", Y_WHITE, 0.0, 0.0, 1.10, 5.0, INVALID_PLAYER_ID, vehid, 0, 0, 0, playerid, 5.0, -1, 0);
			}
		}
		else
		{
			AccountData[playerid][pHoldingFuelCan] = false;
			RemovePlayerAttachedObject(playerid, 9);

			if(DestroyDynamic3DTextLabel(g_GasProgressLabel[playerid]))
				g_GasProgressLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
		}

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Pil Detox"))
	{	
		if(AccountData[playerid][pDrugAddiction] <= 0.0) {
			Inventory_Close(playerid);
			return SEM(playerid, "Kamu tidak membutuhkan Detox Pill saat ini.");
		}

		ShowItemBox(playerid, "Pil Detox", "Removed 1x", 1578, 5);
		AccountData[playerid][pActivityTime] = 1;
		ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, true, false, false, false, 0, SYNC_ALL);
		PB_SetLabel(playerid, "MENGHISAP");
		ShowProgressBar(playerid);

		pUsePilDetox[playerid] = true;

		Inventory_Close(playerid);
	}
	else if(!strcmp(name, "Marijuana"))
	{
		if(AccountData[playerid][pDrugAddiction] >= 90.0) {
			Inventory_Close(playerid);
			return SEM(playerid, "Kamu tidak dapat mengkonsumsi lebih banyak drug lagi.");
		}

		if(AccountData[playerid][pArmor] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai maksimum 100 persen armor!");

		Inventory_Remove(playerid, name);

		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 6.67, false, false, false, false, 0, SYNC_ALL);

		ShowItemBox(playerid, "Marijuana", "Removed 1x", 1578, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MENGHISAP");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		AccountData[playerid][pDrugAddiction] += RandomFloat(1.0, 3.0);

		if(AccountData[playerid][pDrugAddiction] >= 100.0) {
			AccountData[playerid][pDrugAddiction] = 100.0;
		}

		pSmokingWeedTimer[playerid] = true;
	}

	else if(!strcmp(name, "Sinte"))
	{
		if(AccountData[playerid][pDrugAddiction] >= 90.0) {
			Inventory_Close(playerid);
			return SEM(playerid, "Kamu tidak dapat mengkonsumsi lebih banyak drug lagi.");
		}

		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);

		ShowItemBox(playerid, "Sinte", "Removed 1x", 3027, 5);

		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 4.1, false, false, false, false, 0, SYNC_ALL);

		Inventory_Close(playerid);

		AccountData[playerid][pDrugAddiction] += RandomFloat(1.0, 3.0);

		if(AccountData[playerid][pDrugAddiction] >= 100.0) {
			AccountData[playerid][pDrugAddiction] = 100.0;
		}
		
		AccountData[playerid][pUsingJoint] = true;
		AccountData[playerid][pIsSmoking] = true;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk menghisap dan ~r~'/stopsmoke' ~l~untuk berhenti.");
	}

	else if(!strcmp(name, "Sabu"))
	{
		if(AccountData[playerid][pDrugAddiction] >= 90.0) {
			Inventory_Close(playerid);
			return SEM(playerid, "Kamu tidak dapat mengkonsumsi lebih banyak drug lagi.");
		}

		if(AccountData[playerid][pArmor] >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai maksimum 100 persen armor!");
		
		Inventory_Remove(playerid, name);

		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 6.67, false, false, false, false, 0, SYNC_ALL);

		ShowItemBox(playerid, "Sabu", "Removed 1x", 1575, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "NYABU");
		ShowProgressBar(playerid);

		AccountData[playerid][pDrugAddiction] += RandomFloat(1.0, 3.0);

		if(AccountData[playerid][pDrugAddiction] >= 100.0) {
			AccountData[playerid][pDrugAddiction] = 100.0;
		}

		Inventory_Close(playerid);

		pUsingMethTimer[playerid] = true;
	}
	else if(!strcmp(name, "Heroin"))
	{
		if(AccountData[playerid][pDrugAddiction] >= 90.0) {
			Inventory_Close(playerid);
			return SEM(playerid, "Kamu tidak dapat mengkonsumsi lebih banyak drug lagi.");
		}

		new Float:pkevlar;
		GetPlayerArmour(playerid, pkevlar);
		if(pkevlar >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai maksimum 100 persen armor!");
		
		Inventory_Remove(playerid, name);

		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 6.67, false, false, false, false, 0, SYNC_ALL);

		ShowItemBox(playerid, "Heroin", "Removed 1x", 1575, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MENGHISAP");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		AccountData[playerid][pDrugAddiction] += RandomFloat(1.0, 3.0);

		if(AccountData[playerid][pDrugAddiction] >= 100.0) {
			AccountData[playerid][pDrugAddiction] = 100.0;
		}

		pUsingHeroinTimer[playerid] = true;
	}
	else if(!strcmp(name, "Anggur Merah"))
	{	
		Inventory_Remove(playerid, name);

		PlayDrinkingAnim(playerid, 1544, "VENDING", "VEND_Drink2_P", 3.0, true, true, true, true, 1);

		ShowItemBox(playerid, "Anggur Merah", "Removed 1x", 1544, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pDrinkingWhiskyTimer[playerid] = true;
	}
	else if(!strcmp(name, "Tuak"))
	{	
		Inventory_Remove(playerid, name);

		PlayDrinkingAnim(playerid, 1486, "VENDING", "VEND_Drink2_P", 3.0, true, true, true, true, 1);

		ShowItemBox(playerid, "Tuak", "Removed 1x", 1486, 5);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pDrinkingSojuTimer[playerid] = true;
	}

	else if(!strcmp(name, "Perban"))
	{
		new Float:HealthX;
		GetPlayerHealth(playerid, HealthX);
		if(HealthX >= 100.0)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai maksimum 100 persen health!");

		Inventory_Remove(playerid, name);

		ShowItemBox(playerid, "Perban", "Removed 1x", 11736, 5);

		ApplyAnimation(playerid, "COP_AMBIENT","Copbrowse_loop", 4.1, true, false, false, true, 0, SYNC_ALL);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MENUTUP LUKA");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pUsingPerbanTimer[playerid] = true;
	}

	else if(!strcmp(name, "Pil Stres"))
	{
		Inventory_Remove(playerid, name);

		ShowItemBox(playerid, "Pil Stres", "Removed 1x", 1241, 5);

		ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, true, false, false, false, 0, SYNC_ALL);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MINUM PIL");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pUsingPilStressTimer[playerid] = true;
	}

	else if(!strcmp(name, "Kevlar"))
	{
		new Float:pkevlar;
		GetPlayerArmour(playerid, pkevlar);
		if(pkevlar >= 100.00) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah mencapai maksimum 100 persen armor!");

		Inventory_Remove(playerid, name);

		ShowItemBox(playerid, "Kevlar", "Removed 1x", 19515, 5);

		ApplyAnimation(playerid, "COP_AMBIENT","Copbrowse_loop", 4.1, true, false, false, true, 0, SYNC_ALL);

		AccountData[playerid][pActivityTime] = 1;
		PB_SetLabel(playerid, "MEMAKAI KEVLAR");
		ShowProgressBar(playerid);

		Inventory_Close(playerid);

		pUsingKevlarTimer[playerid] = true;
	}

	else if(!strcmp(name, "Udud"))
	{
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		Inventory_Remove(playerid, name);

		SendRPMeAboveHead(playerid, "Mengudud.");

		ShowItemBox(playerid, "Udud", "Removed 1x", 19896, 5);

		ApplyAnimation(playerid, "SMOKING", "M_smk_in", 4.1, false, false, false, false, 0, SYNC_ALL);

		Inventory_Close(playerid);
		
		AccountData[playerid][pIsSmoking] = true;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk menghisap dan ~r~'/stopsmoke' ~l~untuk berhenti.");
	}

	else if(!strcmp(name, "Vape"))
	{
		if(AccountData[playerid][pIsSmoking]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang merokok. Selesaikanlah atau gunakan '/stopsmoke' untuk berhenti!");
		if(AccountData[playerid][pEatingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang makan. Selesaikanlah atau gunakan '/stopeating' untuk berhenti!");
		if(AccountData[playerid][pDrinkingStep] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda saat ini sedang minum. Selesaikanlah atau gunakan '/stopdrinking' untuk berhenti!");

		if(AccountData[playerid][pVIP] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan Donatur VIP Super Pinky!");

		SendRPMeAboveHead(playerid, "Mengambil vape lalu mengaturnya.");

		SetPlayerAttachedObject(playerid, 8, 19823, 6, 0.074999, 0.024000, -0.039999, 0.000000, 0.000000, 0.000000, 0.379000, 0.463000, 0.414000);
		ApplyAnimation(playerid, "SMOKING", "M_smk_tap", 4.1, false, false, false, false, 0, SYNC_ALL);

		Inventory_Close(playerid);
		
		pIsVaping[playerid] = true;
		AccountData[playerid][pIsSmoking] = true;
		ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan ~r~'ALT' ~l~untuk menghisap dan ~r~'/stopsmoke' ~l~untuk berhenti.");
	}

	else if(!strcmp(name, "Smartphone"))
	{
		if(!AVC_PConnected[playerid]) return Kick(playerid);
	
		if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
		if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
		if(OJailData[playerid][jailed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
		if(!PlayerHasItem(playerid, "Smartphone")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki smartphone!");
		
		Inventory_Close(playerid);
		
		if(PhoneState[playerid] != 0)
		{
			CutCallingLine(playerid);
			return 1;
		}
        Inventory_Close(playerid);
        PhoneShowUI(playerid);
        if(!IsPlayerInAnyVehicle(playerid)) {
            SetPlayerAttachedObject(playerid, 9, 18867, 6, 0.1070, 0.0230, 0.0920, -87.4999, -12.0999, 163.8000, 1.0000, 1.0000, 1.0000, 0xFFFFFFFF, 0xFFFFFFFF);
            ApplyAnimation(playerid, "CASINO", "CARDS_LOOP", 4.1, false, false, false, true, 0, SYNC_ALL);
        }
		return 1;
	}

	else if(!strcmp(name, "Changename Card"))
	{
		Inventory_Close(playerid);
		
		Dialog_Show(playerid, "ChangeName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Change Name", 
		"Mohon masukkan nama karakter anda di bawah ini (Kultur Server ini adalah Indonesia)\n\
		Nama anda bisa apa saja asalkan tidak mengandung kata kotor, singkatan, atau nama publik figur/terkenal\n\n\
		Contoh nama yang baik: Asep_Sutanto, Christina_Agnes, Iskak_Syueb, Fadil_Siregar:", "Set", "Batal");
	}
	else
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Item ini tidak dapat digunakan!");
	}
	return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	//ems dashboard
	if(clickedid == DashboardTD[11])
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");

		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[17])
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SP", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SP\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		
		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[13])
	{
		Dialog_Show(playerid, "CreateBPJS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SP", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat BPJS\n"GOLD"[playerid] [class (1-3)] [expired(hari)]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		
		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[14]) //uang
	{
		new rtx[158];
        format(rtx, sizeof(rtx), "Saldo EMS Kota Nexvorin saat ini ialah:\n\
        "DARKGREEN"$%s", FormatMoney(EMSMoneyVault));
        Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- EMS Balance", rtx, "Tutup", "");
		
		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[18]) //online
	{
		Show_FactionOnMember(playerid);

		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[19]) //injured
	{
		index_pagination[playerid] = 0;
    	ShowInjuredList(playerid);

		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}
	if(clickedid == DashboardTD[10]) //close
	{
		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
	}

	for(new i; i < 10; i++) 
	{
        if(clickedid == EmotesTD[i + 7])
		{
            new ePage = i + ((animPage[playerid]-1) * 10);
			if(ePage >= sizeof(g_AnimDetails)) return 1;
			
            ApplyAnimation(playerid, g_AnimDetails[ePage][e_AnimLib], g_AnimDetails[ePage][e_AnimName], g_AnimDetails[ePage][e_AnimDelta], bool:g_AnimDetails[ePage][e_AnimLoop], bool:g_AnimDetails[ePage][e_AnimLX], bool:g_AnimDetails[ePage][e_AnimLY], bool:g_AnimDetails[ePage][e_AnimFreeze], g_AnimDetails[ePage][e_AnimTime]);
        }
    }

	//job center
	if(clickedid == JobCenterTD[28])
	{
		HideJobCenterTD(playerid);
	}
	else if(clickedid == JobCenterTD[7]) //farmer
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_FARMER;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[4]) //miner
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_MINER;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[13]) //butcher
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_BUTCHER;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[10]) //oilman
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_OILMAN;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[16]) //kayu
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_LUMBERJACK;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[19]) //peternak
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_MILKER;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[22]) //penjahit
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_TAILOR;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memilih pekerjaan sebagai ~p~%s.", GetJobName(playerid)));
	}
	else if(clickedid == JobCenterTD[26]) //pengangguran
	{
		HideJobCenterTD(playerid);
		AccountData[playerid][pJob] = JOB_NONE;
		RefreshMapJob(playerid);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil memutuskan untuk menjadi ~p~%s.", GetJobName(playerid)));
	}
	//animation list
	else if(clickedid == EmotesTD[21])
	{
        if(animPage[playerid] * 10 < sizeof(g_AnimDetails)) 
		{
            animPage[playerid]++;
            SyncAnimPage(playerid);
            for (new i; i < 10; i++)
			{
                new index = (animPage[playerid] * 10) + i - 10;
                if (index < 0 || index >= sizeof(g_AnimDetails)) continue;
                PlayerTextDrawSetString(playerid, EmotesPTD[playerid][i], g_AnimDetails[index][e_AnimationName]);
            }
        }
    }
    else if(clickedid == EmotesTD[22])
	{
        if(animPage[playerid] > 1) 
		{
            animPage[playerid]--;
            SyncAnimPage(playerid);
            for (new i; i < 10; i++) 
			{
                new index = (animPage[playerid] * 10) + i - 10;
                if (index < 0 || index >= sizeof(g_AnimDetails)) continue;
                PlayerTextDrawSetString(playerid, EmotesPTD[playerid][i], g_AnimDetails[index][e_AnimationName]);
				PlayerTextDrawShow(playerid, EmotesPTD[playerid][i]);
            }
        }
    }
    else if(clickedid == EmotesTD[23]) 
	{
        for(new x; x < 24; x++)
        {
            TextDrawHideForPlayer(playerid, EmotesTD[x]);
        }
		for(new x; x < 11; x++)
        {
            PlayerTextDrawHide(playerid, EmotesPTD[playerid][x]);
        }
        animPage[playerid] = 1;
        CancelSelectTextDraw(playerid);
    }

	return 1;
}

RadialHandleAction(playerid, browserid, action)
{
	if(browserid != RADIAL_CEF_BROWSER) return 1;

	if(action == RADIAL_ACT_KENDARAAN)
	{
		PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
		return 1;
	}
	if(action == RADIAL_ACT_VEH_BACK)
	{
		PlayerPlaySound(playerid, 21001, 0.0, 0.0, 0.0);
		return 1;
	}

	if(action == RADIAL_ACT_CLOSE)
	{
		PlayerPlaySound(playerid, 21001, 0.0, 0.0, 0.0);
		CloseRadialUIInstant(playerid);
		AllGuiShow(playerid);
		return 1;
	}

	HideRadialUI(playerid);

	switch(action)
	{
		case RADIAL_ACT_HP:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
			if(!AVC_PConnected[playerid]) return Kick(playerid);

			if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
			if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
			if(OJailData[playerid][jailed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
			if(!PlayerHasItem(playerid, "Smartphone")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki smartphone!");

			if(PhoneState[playerid] != 0)
			{
				CutCallingLine(playerid);
				return 1;
			}
	        PhoneShowUI(playerid);
	        if(!IsPlayerInAnyVehicle(playerid)) {
	            SetPlayerAttachedObject(playerid, 9, 18867, 6, 0.1070, 0.0230, 0.0920, -87.4999, -12.0999, 163.8000, 1.0000, 1.0000, 1.0000, 0xFFFFFFFF, 0xFFFFFFFF);
	            ApplyAnimation(playerid, "CASINO", "CARDS_LOOP", 4.1, false, false, false, true, 0, SYNC_ALL);
	        }
			SendRPMeAboveHead(playerid, "Membuka smartphone miliknya.");
		}
		case RADIAL_ACT_INVENTORY:
		{
			if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
			if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

			AccountData[playerid][pSelectItem] = -1;
			AccountData[playerid][pItemQuantity] = 0;

			PlayerPlaySound(playerid, 1039, 0.0, 0.0, 0.0);
			Inventory_Show(playerid, 1);
		}
		case RADIAL_ACT_FASHION:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			if(IsPlayerInAnyVehicle(playerid)) return SEM(playerid, "Anda harus turun dari kendaraan!");
			if(!AccountData[playerid][IsLoggedIn]) return SEM(playerid, "Anda belum login / spawn!");
			if(AccountData[playerid][pKnockdown]) return SEM(playerid, "You cannot do that at the moment!");
			RadialDialogShow(playerid, "DIALOG_FASHION", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Edit Fashion", "Hat/Helmet\n"GRAY"Kacamata\nAksesoris\n"GRAY"Tas/Koper", "Pilih", "Batal");
		}
		case RADIAL_ACT_DOKUMEN:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			RadialDialogShow(playerid, "MyDocuments", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Dokumen", 
			"Lihat Kartu Tanda Anggota (KTA)\n"GRAY"Perlihatkan Kartu Tanda Anggota (KTA)\n\
		Lihat Kartu BPJS\n"GRAY"Perlihatkan Kartu BPJS\n\
		Lihat Surat Keterangan Sehat (SKS)\n"GRAY"Perlihatkan Surat Keterangan Sehat (SKS)\n\
		Lihat Surat Keterangan Catatan Kepolisian (SKCK)\n"GRAY"Perlihatkan Surat Keterangan Catatan Kepolisian (SKCK)\n\
		Lihat Surat Keterangan Warga Baru (SKWB)\n"GRAY"Perlihatkan Surat Keterangan Warga Baru (SKWB)\n\
		Lihat Surat Psikologi (SP)\n"GRAY"Perlihatkan Surat Psikologi (SP)", "Pilih", "Batal");
		}
		case RADIAL_ACT_INVOICE:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			new xjjs[600], count;
			format(xjjs, sizeof(xjjs), "#\tNama Tagihan\tPemberi\tNominal Tagihan\n");
			for(new id; id < MAX_INVOICES; ++id)
			{
				if(InvoiceData[playerid][id][invoiceExists] && InvoiceData[playerid][id][invoiceOwner] == AccountData[playerid][pID]) 
				{
					format(xjjs, sizeof(xjjs), "%s"WHITE"%d\t"WHITE"%s\t"YELLOW"%s\t"RED"%s\n", xjjs, id + 1, InvoiceData[playerid][id][invoiceName], InvoiceData[playerid][id][invoiceIssuerName], FormatMoney(InvoiceData[playerid][id][invoiceCost]));
					if(count < (MAX_INVOICES)) ListedInvoices[playerid][count++] = id;
				}
			}

			if(count == 0)
			{
				RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Unpaid Invoice", 
				"Anda tidak memiliki tagihan/invoice apapun.", "Tutup", "");
			}
			else
			{
				if(!IsPlayerInAnyVehicle(playerid))
				{
					SetPlayerAttachedObject(playerid, 9, 19786, 5, 0.182999, 0.048999, -0.112999, -66.699935, -23.799949, -116.699996, 0.130999, 0.136000, 0.142000, 0, 0);
	    			ApplyAnimation(playerid, "INT_SHOP","shop_loop", 4.1, true, false, false, true, 0, SYNC_ALL);
				}
				RadialDialogShow(playerid, "InvoicePay", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Unpaid Invoice", 
				xjjs, "Bayar", "Batal");
			}
		}
		case RADIAL_ACT_KTP:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

	        RadialDialogShow(playerid, "DialogCard", DIALOG_STYLE_TABLIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Card", 
			"Lihat KTP\n"GRAY"Tunjukan KTP\nLihat License\n"GRAY"Tunjuk License", "Select", "Close");
		}
		case RADIAL_ACT_VEH_KUNCI:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	    	if(IsPlayerStunned(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
			if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
			if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			static string[84];
			foreach(new pv : PvtVehicles)
			{
				if(PlayerVehicle[pv][pVehPhysic] == vehid)
				{
					if(PlayerVehicle[pv][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan milik anda!");
					if(PlayerVehicle[pv][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang dalam kondisi tirelocked!");

					switch(VehicleCore[vehid][vCoreLocked])
					{
						case false:
						{
							VehicleCore[vehid][vCoreLocked] = true;
							SwitchVehicleDoors(vehid, true);
							format(string, sizeof(string), "~y~%s~n~~r~Terkunci", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
							GameTextForPlayer(playerid, string, 2000, 4);

							if(!GetLightStatus(vehid))
							{
								VehicleCore[vehid][vIsRemoted] = true;
								VehicleCore[vehid][vRemotedCount] = 0;
								VehicleCore[vehid][vRemotedType] = 1;
							}
						}
						case true:
						{
							VehicleCore[vehid][vCoreLocked] = false;
							SwitchVehicleDoors(vehid, false);
							format(string, sizeof(string), "~y~%s~n~~g~Terbuka", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
							GameTextForPlayer(playerid, string, 2000, 4);

							if(!GetLightStatus(vehid))
							{
								VehicleCore[vehid][vIsRemoted] = true;
								VehicleCore[vehid][vRemotedCount] = 0;
								VehicleCore[vehid][vRemotedType] = 2;
							}
						}
					}
					PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
					ApplyAnimation(playerid, "WEAPONS", "SHP_Ar_Ret_S", 4.1, false,true,true,false,0,SYNC_ALL);
					return 1;
				}
			}

			if(vehid != JobVehicle[playerid] && vehid != FactionHeliVeh[playerid] && vehid != PlayerFactionVehicle[playerid][AccountData[playerid][pFaction]]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan milik anda!");

			switch(VehicleCore[vehid][vCoreLocked])
			{
				case false:
				{
					VehicleCore[vehid][vCoreLocked] = true;
					SwitchVehicleDoors(vehid, true);
					format(string, sizeof(string), "~y~%s~n~~r~Terkunci", GetVehicleModelName(GetVehicleModel(vehid)));
					GameTextForPlayer(playerid, string, 2000, 4);

					if(!GetLightStatus(vehid))
					{
						VehicleCore[vehid][vIsRemoted] = true;
						VehicleCore[vehid][vRemotedCount] = 0;
						VehicleCore[vehid][vRemotedType] = 1;
					}
				}
				case true:
				{
					VehicleCore[vehid][vCoreLocked] = false;
					SwitchVehicleDoors(vehid, false);
					format(string, sizeof(string), "~y~%s~n~~g~Terbuka", GetVehicleModelName(GetVehicleModel(vehid)));
					GameTextForPlayer(playerid, string, 2000, 4);

					if(!GetLightStatus(vehid))
					{
						VehicleCore[vehid][vIsRemoted] = true;
						VehicleCore[vehid][vRemotedCount] = 0;
						VehicleCore[vehid][vRemotedType] = 2;
					}
				}
			}
			PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
			ApplyAnimation(playerid, "WEAPONS", "SHP_Ar_Ret_S", 4.1, false,true,true,false,0,SYNC_ALL);
		}
		case RADIAL_ACT_VEH_LAMPU:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di kursi pengemudi!");

			new vehid = GetPlayerVehicleID(playerid);
			if(!IsEngineVehicle(vehid))
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki mesin!");

			switch(GetLightStatus(vehid))
			{
				case false:
				{
					foreach(new carid : PvtVehicles)
					{
						if(vehid == PlayerVehicle[carid][pVehPhysic])
						{
							if(PlayerVehicle[carid][pVehNeon] != 0)
							{
								SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], true, PlayerVehicle[carid][pVehNeon], 0);
							}
							else
							{
								SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], false, PlayerVehicle[carid][pVehNeon], 0);
							}
						}
					}
					SwitchVehicleLight(vehid, true);
				}
				case true:
				{
					foreach(new carid : PvtVehicles)
					{
						if(vehid == PlayerVehicle[carid][pVehPhysic])
						{
							SetVehicleNeonLights(PlayerVehicle[carid][pVehPhysic], false, PlayerVehicle[carid][pVehNeon], 0);
						}
					}
					SwitchVehicleLight(vehid, false);
				}
			}
		}
		case RADIAL_ACT_VEH_BAGASI:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

			new vehid = GetNearestVehicleToPlayer(playerid, 6.66, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan trunk kendaraan anda!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kenaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			SwitchVehicleBoot(vehid, true);

			foreach(new carid : PvtVehicles)
			{
				if(vehid == PlayerVehicle[carid][pVehPhysic])
				{
					if(PlayerVehicle[carid][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang dalam kondisi tirelocked!");
					AccountData[playerid][pTempVehIterID] = carid;
					AccountData[playerid][pMenuShowed] = true;
					RadialDialogShow(playerid, "VehicleStorage", DIALOG_STYLE_LIST, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[carid][pVehModelID]), PlayerVehicle[carid][pVehPlate]), "Simpan Barang\nAmbil Barang", "Pilih", "Batal");
				}
			}
		}
		case RADIAL_ACT_VEH_TRUNK:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			RadialDialogShow(playerid, "VehicleTrunk", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Trunk", 
			"Akses Senjata\n"GRAY"Buka Trunk Kendaraan\nMasuk ke Trunk Kendaraan\n"GRAY"Masukkan Orang ke Trunk Kendaraan\nKeluarkan dari Trunk Kendaraan", "Pilih", "Batal");
		}
		case RADIAL_ACT_VEH_HOOD:
		{
			PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);

			AllGuiShow(playerid);

			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearHood(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak cukup dekat dengan hood kendaraan anda!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memilki hood!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			switch (GetHoodStatus(vehid))
			{
				case false:
				{
					SwitchVehicleBonnet(vehid, true);
				}
				case true:
				{
					SwitchVehicleBonnet(vehid, false);
				}
			}
		}
	}
	return 1;
}

public OnRadialClose(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_CLOSE);
}

public OnRadialHP(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_HP);
}

public OnRadialInventory(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_INVENTORY);
}

public OnRadialKendaraan(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_KENDARAAN);
}

public OnRadialFashion(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_FASHION);
}

public OnRadialKTP(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_KTP);
}

public OnRadialDokumen(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_DOKUMEN);
}

public OnRadialInvoice(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_INVOICE);
}

public OnRadialVehBack(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_BACK);
}

public OnRadialVehKunci(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_KUNCI);
}

public OnRadialVehLampu(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_LAMPU);
}

public OnRadialVehBagasi(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_BAGASI);
}

public OnRadialVehTrunk(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_TRUNK);
}

public OnRadialVehHood(playerid, browserid)
{
	return RadialHandleAction(playerid, browserid, RADIAL_ACT_VEH_HOOD);
}

InvGiveSelectedItem(playerid)
{
	if(AccountData[playerid][pSelectItem] < 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item untuk diberikan!");
	if(AccountData[playerid][pItemQuantity] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Mohon masukkan jumlah yang ingin diberikan!");
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
	
	new frmxt[522], frmline[48], count = 0;

	foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 3.2)) 
	{
		if (i % 2 == 0) {
			format(frmline, sizeof(frmline), ""WHITE"Player ID - (%d)\n", i); strcat(frmxt, frmline, sizeof(frmxt));
		}
		else {
			format(frmline, sizeof(frmline), ""GRAY"Player ID - (%d)\n", i); strcat(frmxt, frmline, sizeof(frmxt));
		}
		if(count < (100)) NearestUser[playerid][count++] = i;
	}

	if(count == 0) 
	{
		PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
		return Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Give Item", "Tidak ada pemain terdekat!", "Tutup", "");
	}

	Dialog_Show(playerid, "InventoryGive", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Give Item", frmxt, "Pilih", "Batal");
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	return 1;
}

public InvDropSelectedItem(playerid)
{
	if(AccountData[playerid][pSelectItem] < 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item untuk dibuang!");
	if(AccountData[playerid][pItemQuantity] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Mohon masukkan jumlah item yang ingin dibuang!");
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

	new string[32];
	strunpack(string, InventoryData[playerid][AccountData[playerid][pSelectItem]][invItem]);
	if(Inventory_Count(playerid, string) < AccountData[playerid][pItemQuantity]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

	if(!strcmp(string, "Changename Card")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat membuang Changename Card!");

	new gid = Garbage_Nearest(playerid);
	if(gid == -1)
	{
		if(!strcmp(string, "Sampah Makanan", false)) 
			if(gid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat membuang Sampah Makanan sembarangan!");

		static rumuspendapatan;
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2801.6724,-2547.5388,13.9350))
		{
			if(!strcmp(string, "Daging", false))
			{
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewDagingPrice;
				
				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 2806, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Tanduk", false))
			{
				rumuspendapatan = AccountData[playerid][pItemQuantity] * OldTandukPrice;
				
				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19314, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Kulit", false))
			{
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewKulitPrice;
				
				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 1828, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, -381.9745,-1438.8531,25.7266))
		{
			if(!strcmp(string, "Cabai", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * ChiliSalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 2253, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Tebu", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * SugarSalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 855, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Padi", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * RiceSalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 2247, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Strawberry", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * StrawberrySalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19577, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Jeruk", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * JerukSalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19574, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			else if(!strcmp(string, "Anggur", false))
			{
				if(AccountData[playerid][pJob] != JOB_FARMER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang petani!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * AnggurSalary;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19576, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2730.1418,-2344.6802,13.6328))
		{
			if(!strcmp(string, "Tembaga", false))
			{
				if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang penambang!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewTembagaPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 11748, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2700.1089,-2344.0027,13.6328))
		{
			if(!strcmp(string, "Besi", false))
			{
				if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang penambang!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewBesiPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19809, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2670.6033,-2343.5896,13.6328))
		{
			if(!strcmp(string, "Emas", false))
			{
				if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang penambang!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewEmasPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);
				
				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19941, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2611.6851,-2365.8826,13.6157))
		{
			if(!strcmp(string, "Berlian", false))
			{
				if(AccountData[playerid][pJob] != JOB_MINER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang penambang!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewBerlianPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19874, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2402.4326,-1502.1382,23.8349))
		{
			if(!strcmp(string, "Ayam Kemas", false))
			{
				if(AccountData[playerid][pJob] != JOB_BUTCHER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang tukang ayam!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewAyamKemasPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 2768, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, -1688.4254,-17.4925,3.5547))
		{
			if(!strcmp(string, "Papan", false))
			{
				if(AccountData[playerid][pJob] != JOB_LUMBERJACK) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang tukang kayu!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewKayuKemasPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19433, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, 2527.0134,-2134.8589,13.5469))
		{
			if(!strcmp(string, "Minyak", false))
			{
				if(AccountData[playerid][pJob] != JOB_OILMAN) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang tukang minyak!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewGasPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19621, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, -2491.6301,2363.1802,10.2727))
		{
			if(!strcmp(string, "Pakaian", false))
			{
				if(AccountData[playerid][pJob] != JOB_TAILOR) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang penjahit!");
				
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewPakaianPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 2399, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, -19.2178,1175.9481,19.5634))
		{
			if(!strcmp(string, "Susu Fermentasi", false))
			{
				if(AccountData[playerid][pJob] != JOB_MILKER) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan seorang peternak!");
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewSapiPrice;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 19569, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		if(IsPlayerInRangeOfPoint(playerid, 3.5, -2057.6643,-2464.8784,31.1797))
		{
			if(!strcmp(string, "Ikan", false))
			{
				rumuspendapatan = AccountData[playerid][pItemQuantity] * NewIkan;

				GivePlayerMoneyEx(playerid, rumuspendapatan);

				ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), 1604, 4);
				ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(rumuspendapatan)), 1212, 5);

				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
				Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);
				Inventory_Close(playerid);

				PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
				return 1;
			}
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Item tersebut tidak dapat dijual disini!");
		}
		else
		{
			DropPlayerItem(playerid, AccountData[playerid][pSelectItem], AccountData[playerid][pItemQuantity]);
		}
	}
	else
	{
		ShowItemBox(playerid, string, sprintf("Removed %dx", AccountData[playerid][pItemQuantity]), InventoryData[playerid][AccountData[playerid][pSelectItem]][invModel], 5);
		ApplyAnimation(playerid, "GRENADE", "WEAPON_THROWU", 4.0, false, false, false, false, 0, SYNC_ALL); //dekat

		Inventory_Remove(playerid, string, AccountData[playerid][pItemQuantity]);

		if(!strcmp(string, "Hunt Ammo"))
		{
			if(IsPlayerHunting[playerid])
			{
				ResetWeapon(playerid, 34);
				if(PlayerHasItem(playerid, "Hunt Ammo"))
				{
					GivePlayerWeaponEx(playerid, 34, Inventory_Count(playerid, "Hunt Ammo"), WEAPON_TYPE_PLAYER);
				}
			}
		}

		Inventory_Close(playerid);
	}
	if(AccountData[playerid][pHoldingFuelCan])
	{
		AccountData[playerid][pHoldingFuelCan] = false;
		RemovePlayerAttachedObject(playerid, 9);
		
		if(DestroyDynamic3DTextLabel(g_GasProgressLabel[playerid]))
			g_GasProgressLabel[playerid] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
	}
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	return 1;
}

public OnDynamicPlayerTextdrawClicked(playerid, PlayerText:playertextid)
{
	//mselection
	new curpage = GetPVarInt(playerid, "mS_list_page");

	//relation
	if(playertextid == RelationTD[playerid][21]) 
	{
		if(AccountData[playerid][pStatus] == 0)
			return ShowTDN(playerid, NOTIFICATION_ERROR, "You're not in any relationship");

		new targetid = IsPlayerNearPartner(playerid);

		if(targetid != INVALID_PLAYER_ID && IsPlayerConnected(targetid))
		{
			if(targetid != playerid && IsPlayerInRangeOfPoint(playerid, 5.0, AccountData[targetid][pPos][0], AccountData[targetid][pPos][1], AccountData[targetid][pPos][2]))
			{    
				new nametarget[MAX_PLAYER_NAME], name[MAX_PLAYER_NAME];
				GetPlayerName(targetid, nametarget, sizeof(nametarget));
				GetPlayerName(playerid, name, sizeof(name));
				SendClientMessageEx(Y_SERVER, playerid, "(Divorce) "WHITE"You have "RED" cut off "WHITE" your relationship with "YELLOW"%s!", nametarget);
				SendClientMessageEx(Y_SERVER, targetid, "(Divorce) "WHITE"%s has "RED" broken off "WHITE" ties with your "YELLOW"!", name);

				AccountData[playerid][pStatus] = 0;
				AccountData[targetid][pStatus] = 0;

				AccountData[playerid][pPartnerID] = 0;
				AccountData[targetid][pPartnerID] = 0;

				AccountData[playerid][pPartnerDate] = 0;
				AccountData[targetid][pPartnerDate] = 0;

				format(AccountData[playerid][pPartnerName], 64, "Single");
				format(AccountData[targetid][pPartnerName], 64, "Single");
				UpdateAccountData(playerid);
			}
			else ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu tidak di dekat partner mu!");
		}
		else
		{
			mysql_tquery(g_SQL, sprintf("UPDATE `player_characters` SET `Char_Status` = '0', `Char_PartnerID` = '0', `Char_PartnerName` = 'Single', `Char_PartnerDate` = '0' WHERE pID = %d", AccountData[playerid][pPartnerID]));

			AccountData[playerid][pStatus] = 0;
			AccountData[playerid][pPartnerID] = 0;
			AccountData[playerid][pPartnerDate] = 0;
			AccountData[targetid][pPartnerDate] = 0;
			format(AccountData[playerid][pPartnerName], 64, "Single");
			UpdateAccountData(playerid);

			SIM(playerid, ""WHITE"Pasangan Kamu tidak online tetapi Kamu memutuskan untuk putus, sekarang Kamu lajang!");
		}   

		HideRelationTD(playerid);

		
		AllGuiShow(playerid);
		
		CancelSelectTextDraw(playerid);                                
	}
	if(playertextid == RelationTD[playerid][27]) 
	{
		HideRelationTD(playerid);

		
		AllGuiShow(playerid);
		
		CancelSelectTextDraw(playerid);
	}
	if(playertextid == gCancelButtonTextDrawId[playerid]) 
	{
		new listID = mS_GetPlayerCurrentListID(playerid);
		if(listID == mS_CUSTOM_LISTID)
		{
			new extraid = GetPVarInt(playerid, "mS_custom_extraid");
			HideModelSelectionMenu(playerid);
			CallLocalFunction("OnPlayerModelSelectionEx", "dddd", playerid, 0, extraid, -1);
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		}
		else
		{
			HideModelSelectionMenu(playerid);
			CallLocalFunction("OnPlayerModelSelection", "dddd", playerid, 0, listID, -1);
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		}
		return 1;
	}

	if(playertextid == gNextButtonTextDrawId[playerid]) {
		new listID = mS_GetPlayerCurrentListID(playerid);
		if(listID == mS_CUSTOM_LISTID)
		{
			if(curpage < (mS_GetNumberOfPagesEx(playerid) - 1)) {
				SetPVarInt(playerid, "mS_list_page", curpage + 1);
				mS_ShowPlayerMPs(playerid);
				mS_UpdatePageTextDraw(playerid);
				PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
			} else {
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
			}
		}
		else
		{
			if(curpage < (mS_GetNumberOfPages(listID) - 1)) {
				SetPVarInt(playerid, "mS_list_page", curpage + 1);
				mS_ShowPlayerMPs(playerid);
				mS_UpdatePageTextDraw(playerid);
				PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
			} else {
				PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
			}
		}
		return 1;
	}

	if(playertextid == gPrevButtonTextDrawId[playerid]) {
		if(curpage > 0) {
			SetPVarInt(playerid, "mS_list_page", curpage - 1);
			mS_ShowPlayerMPs(playerid);
			mS_UpdatePageTextDraw(playerid);
			PlayerPlaySound(playerid, 1084, 0.0, 0.0, 0.0);
		} else {
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		}
		return 1;
	}

	new x=0;
	while(x != mS_SELECTION_ITEMS) 
	{
		if(playertextid == gSelectionItems[playerid][x]) 
		{
			new listID = mS_GetPlayerCurrentListID(playerid);
			if(listID == mS_CUSTOM_LISTID)
			{
				PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
				new item_id = gSelectionItemsTag[playerid][x];
				new extraid = GetPVarInt(playerid, "mS_custom_extraid");
				HideModelSelectionMenu(playerid);
				CallLocalFunction("OnPlayerModelSelectionEx", "dddd", playerid, 1, extraid, item_id);
				return 1;
			}
			else
			{
				PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
				new item_id = gSelectionItemsTag[playerid][x];
				HideModelSelectionMenu(playerid);
				CallLocalFunction("OnPlayerModelSelection", "dddd", playerid, 1, listID, item_id);
				return 1;
			}
		}
		x++;
	}
	if(playertextid == PlayerText: INVALID_PLAYER_TEXT_DRAW) 
	{
		new listitem = ListedItem[playerid];
		if(listitem >= 0 && listitem < MAX_INVOICES && ListedInvoices[playerid][listitem] != -1)
		{
			HideInvoiceTD(playerid);

			
			AllGuiShow(playerid);

			StopLoopingAnim(playerid);
			RemovePlayerAttachedObject(playerid, 9);
			SetPVarInt(playerid, "InvoiceType", INVOICE_PAY_NONE);
			ListedInvoices[playerid][listitem] = -1;
			ListedItem[playerid] = -1;
		}
	}
	//invoice
	if(playertextid == InvoiceTD[playerid][34]) 
	{
		new listitem = ListedItem[playerid];
		if(listitem < 0 || listitem >= MAX_INVOICES || ListedInvoices[playerid][listitem] == -1) return 1;

		new strgbg[158];

		new Float:forfaction = InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost] * 0.90;
		new Float:fortaxpemer = InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost] - forfaction;

		if(GetPVarInt(playerid, "InvoiceType") == INVOICE_PAY_NONE)
		{
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus memilih pembayaran terlebih dahulu!");
		}

		if(GetPVarInt(playerid, "InvoiceType") == INVOICE_PAY_BANK)
		{
			if(AccountData[playerid][pBankMoney] < InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost]) 
			{
				StopLoopingAnim(playerid);
				RemovePlayerAttachedObject(playerid, 9);
				return ShowTDN(playerid, NOTIFICATION_WARNING, "Saldo bank anda tidak cukup untuk membayar invoice!");
			}
		}
		else if(GetPVarInt(playerid, "InvoiceType") == INVOICE_PAY_CASH)
		{
			if(AccountData[playerid][pMoney] < InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost]) 
			{
				StopLoopingAnim(playerid);
				RemovePlayerAttachedObject(playerid, 9);
				return ShowTDN(playerid, NOTIFICATION_WARNING, "Cash anda tidak cukup untuk membayar invoice!");
			}
		}

		foreach(new i : Player) if(i != playerid)
		{
			if(AccountData[i][pID] == InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceIssuerDB])
			{
				if(AccountData[i][pFaction] == FACTION_UBER)
				{
					AccountData[i][pBankMoney] += floatround(forfaction);
				}
				ShowTDN(i, NOTIFICATION_WARNING, "Seseorang telah membayar invoice yang anda berikan.");
			}
		}
		
		if(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceFactID] != FACTION_NONE)
		{
			switch(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceFactID])
			{
				case FACTION_LSPD:
				{
					PolisiMoneyVault += floatround(forfaction);
					PemerMoneyVault += floatround(fortaxpemer);
					mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `stuffs` SET `polisimoneyvault`=%d, `pemermoneyvault`=%d WHERE `id`=0", PolisiMoneyVault, PemerMoneyVault);
					mysql_pquery(g_SQL, strgbg);
				}
				case FACTION_LSFD:
				{
					EMSMoneyVault += floatround(forfaction);
					PemerMoneyVault += floatround(fortaxpemer);
					mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `stuffs` SET `emsmoneyvault`=%d, `pemermoneyvault`=%d WHERE `id`=0", EMSMoneyVault, PemerMoneyVault);
					mysql_pquery(g_SQL, strgbg);
				}
				case FACTION_SAGOV:
				{
					PemerMoneyVault += InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost];
					mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `stuffs` SET `pemermoneyvault`=%d WHERE `id`=0", PemerMoneyVault);
					mysql_pquery(g_SQL, strgbg);
				}
				case FACTION_UBER:
				{
					PemerMoneyVault += floatround(fortaxpemer);
					mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `stuffs` SET `ubermoneyvault`=%d, `pemermoneyvault`=%d WHERE `id`=0", UberMoneyVault, PemerMoneyVault);
					mysql_pquery(g_SQL, strgbg);
				}
				case FACTION_LOUNGE:
				{
					TexasChickenMoneyVault += floatround(forfaction);
					PemerMoneyVault += floatround(fortaxpemer);
					mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `stuffs` SET `texaschickenmoneyvault`=%d, `pemermoneyvault`=%d WHERE `id`=0", TexasChickenMoneyVault, PemerMoneyVault);
					mysql_pquery(g_SQL, strgbg);
				}
			}
		}
		else if(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceWsID] != -1)
		{
			new wsid = InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceWsID];
			WorkshopData[wsid][wsMoney] += InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost];
			Workshop_Save(wsid);
		}

        new loanMarker = strfind(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceName], "Cicilan Kendaraan #", true);
        if(loanMarker == 0)
        {
            new idText[12], vehicleDBID;
            strmid(idText, InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceName], 19, 33, sizeof idText);
            vehicleDBID = strval(idText);
            foreach(new loanVeh : PvtVehicles)
            {
                if(PlayerVehicle[loanVeh][pVehID] == vehicleDBID && PlayerVehicle[loanVeh][pVehOwnerID] == AccountData[playerid][pID])
                {
                    new paidAmount = InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost];
                    PlayerVehicle[loanVeh][pVehLoanRemaining] -= paidAmount;
                    if(PlayerVehicle[loanVeh][pVehLoanRemaining] < 0) PlayerVehicle[loanVeh][pVehLoanRemaining] = 0;
                    if(PlayerVehicle[loanVeh][pVehLoanInstallments] > 0) PlayerVehicle[loanVeh][pVehLoanInstallments]--;
                    if(PlayerVehicle[loanVeh][pVehLoanRemaining] == 0 || PlayerVehicle[loanVeh][pVehLoanInstallments] == 0)
                    {
                        PlayerVehicle[loanVeh][pVehLoanRemaining] = 0;
                        PlayerVehicle[loanVeh][pVehLoanInstallments] = 0;
                        PlayerVehicle[loanVeh][pVehLoanNextPayment] = 0;
                        PlayerVehicle[loanVeh][pVehLoanPayment] = 0;
                        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Selamat! Cicilan kendaraan anda telah lunas.");
                    }
                    new loanSave[256];
                    mysql_format(g_SQL, loanSave, sizeof loanSave,
                        "UPDATE `player_vehicles` SET `PVeh_LoanRemaining`=%d, `PVeh_LoanInstallments`=%d, `PVeh_LoanNextPayment`=%d, `PVeh_LoanPayment`=%d WHERE `id`=%d",
                        PlayerVehicle[loanVeh][pVehLoanRemaining], PlayerVehicle[loanVeh][pVehLoanInstallments],
                        PlayerVehicle[loanVeh][pVehLoanNextPayment], PlayerVehicle[loanVeh][pVehLoanPayment], vehicleDBID);
                    mysql_pquery(g_SQL, loanSave);
                    break;
                }
            }
        }

		if(GetPVarInt(playerid, "InvoiceType") == INVOICE_PAY_BANK)
		{
			AccountData[playerid][pBankMoney] -= InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost];
		}
		else if(GetPVarInt(playerid, "InvoiceType") == INVOICE_PAY_CASH)
		{
			GivePlayerMoneyEx(playerid, -InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost]);
		}

		mysql_format(g_SQL, strgbg, sizeof(strgbg), "UPDATE `player_characters` SET `Char_BankMoney`=%d WHERE `pID`=%d", AccountData[playerid][pBankMoney], AccountData[playerid][pID]);
		mysql_pquery(g_SQL, strgbg);

		mysql_format(g_SQL, strgbg, sizeof(strgbg), "DELETE FROM `invoices` WHERE `ID` = %d", InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceID]);
		mysql_pquery(g_SQL, strgbg);

		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membayar tagihan invoice.");

		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceExists] = false;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceOwner] = 0;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceName][0] = EOS;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost] = 0;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceIssuerDB] = 0;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceIssuerName][0] = EOS;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceFactID] = FACTION_NONE;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceWsID] = -1;
		InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceID] = 0;

		StopLoopingAnim(playerid);
		RemovePlayerAttachedObject(playerid, 9);
		SetPVarInt(playerid, "InvoiceType", INVOICE_PAY_NONE);
		ListedInvoices[playerid][listitem] = -1;
		ListedItem[playerid] = -1;

		HideInvoiceTD(playerid);

		
		AllGuiShow(playerid);

		CancelSelectTextDraw(playerid);
	}
	if(playertextid == InvoiceTD[playerid][28]) 
	{
		PlayerTextDrawColour(playerid, InvoiceTD[playerid][28], X11_BLACK);
		PlayerTextDrawColour(playerid, InvoiceTD[playerid][31], -1);
		PlayerTextDrawShow(playerid, InvoiceTD[playerid][31]);
		PlayerTextDrawShow(playerid, InvoiceTD[playerid][28]);

		SetPVarInt(playerid, "InvoiceType", INVOICE_PAY_BANK);
	}
	if(playertextid == InvoiceTD[playerid][31]) 
	{
		PlayerTextDrawColour(playerid, InvoiceTD[playerid][31], X11_BLACK);
		PlayerTextDrawColour(playerid, InvoiceTD[playerid][28], -1);
		PlayerTextDrawShow(playerid, InvoiceTD[playerid][31]);
		PlayerTextDrawShow(playerid, InvoiceTD[playerid][28]);

		SetPVarInt(playerid, "InvoiceType", INVOICE_PAY_CASH);
	}
	//gacha
	if(playertextid == GachaTextDraw[playerid][13]) 
	{
        if(Inventory_Count(playerid, "Coin") < 10)  
		{
            ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu tidak memiliki coin");
            HideGachaTD(playerid);
            CancelSelectTextDraw(playerid);
            return 1;
        }
        
        StartGachaRoll(playerid);
    }
	if(playertextid == pJobMixTD[playerid][5])
	{
		Dialog_Show(playerid, "SetSemenValue", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Batching Plant", "Mohon masukkan jumlah agregat yang akan ditetapkan:", "Set", "Batal");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	}
	else if(playertextid == pJobMixTD[playerid][6])
	{
		Dialog_Show(playerid, "SetPasirValue", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Batching Plant", "Mohon masukkan jumlah agregat yang akan ditetapkan:", "Set", "Batal");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	}
	else if(playertextid == pJobMixTD[playerid][7])
	{
		Dialog_Show(playerid, "SetKrikilAValue", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Batching Plant", "Mohon masukkan jumlah agregat yang akan ditetapkan:", "Set", "Batal");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	}
	else if(playertextid == pJobMixTD[playerid][8])
	{
		Dialog_Show(playerid, "SetKrikilBValue", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Batching Plant", "Mohon masukkan jumlah agregat yang akan ditetapkan:", "Set", "Batal");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	}
	else if(playertextid == pJobMixTD[playerid][9])
	{
		Dialog_Show(playerid, "SetAirValue", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Batching Plant", "Mohon masukkan jumlah agregat yang akan ditetapkan:", "Set", "Batal");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	}
	return 0;
}

public OnObjectMoved(objectid)
{
	return 1;
}

public OnDynamicObjectMoved(STREAMER_TAG_OBJECT:objectid)
{
	return 1;
}

public OnPlayerEditDynamicObject(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
	return 1;
}

stock Impl_OnPlayerEditAttachedObject(playerid, response, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ, Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

	new weaponid = EditingWeapon[playerid];
    if(weaponid)
    {
        if(response == 1)
        {
            new enum_index = GetWeaponIndex(weaponid), weaponname[18], string[1254];
 
            GetWeaponName(WEAPON:weaponid, weaponname, sizeof(weaponname));
           
            GunEdit[playerid][enum_index][Position][0] = fOffsetX;
            GunEdit[playerid][enum_index][Position][1] = fOffsetY;
            GunEdit[playerid][enum_index][Position][2] = fOffsetZ;
            GunEdit[playerid][enum_index][Position][3] = fRotX;
            GunEdit[playerid][enum_index][Position][4] = fRotY;
            GunEdit[playerid][enum_index][Position][5] = fRotZ;
 
            RemovePlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid));
            SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), GunEdit[playerid][enum_index][Bone], fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, 1.0, 1.0, 1.0, WeaponTintColor(GunEdit[playerid][enum_index][WeaponTint]), WeaponTintColor(GunEdit[playerid][enum_index][WeaponTint]));

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah posisi senjata tersebut!");
           
			mysql_format(g_SQL, string, sizeof(string), "UPDATE `gunpos` SET `PosX_0` = '%.3f', `PosY_0` = '%.3f', `PosZ_0` = '%.3f', `RotX_0` = '%.3f', `RotY_0` = '%.3f', `RotZ_0` = '%.3f', `Bone_0` = %d, `Hidden_0` = %d, `Tint_0` = %d, `PosX_1` = '%.3f', `PosY_1` = '%.3f', `PosZ_1` = '%.3f', `RotX_1` = '%.3f', `RotY_1` = '%.3f', `RotZ_1` = '%.3f', `Bone_1` = %d, `Hidden_1` = %d, `Tint_1` = %d, \
			`PosX_2` = '%.3f', `PosY_2` = '%.3f', `PosZ_2` = '%.3f', `RotX_2` = '%.3f', `RotY_2` = '%.3f', `RotZ_2` = '%.3f', `Bone_2` = %d, `Hidden_2` = %d, `Tint_2` = %d, `PosX_3` = '%.3f', `PosY_3` = '%.3f', `PosZ_3` = '%.3f', `RotX_3` = '%.3f', `RotY_3` = '%.3f', `RotZ_3` = '%.3f', `Bone_3` = %d, `Hidden_3` = %d, `Tint_3` = %d, \
			`PosX_4` = '%.3f', `PosY_4` = '%.3f', `PosZ_4` = '%.3f', `RotX_4` = '%.3f', `RotY_4` = '%.3f', `RotZ_4` = '%.3f', `Bone_4` = %d, `Hidden_4` = %d, `Tint_4` = %d WHERE `Owner` = %d", GunEdit[playerid][0][Position][0], GunEdit[playerid][0][Position][1], GunEdit[playerid][0][Position][2], GunEdit[playerid][0][Position][3], GunEdit[playerid][0][Position][4], GunEdit[playerid][0][Position][5], GunEdit[playerid][0][Bone], GunEdit[playerid][0][Hidden], GunEdit[playerid][0][WeaponTint],
			GunEdit[playerid][1][Position][0], GunEdit[playerid][1][Position][1], GunEdit[playerid][1][Position][2], GunEdit[playerid][1][Position][3], GunEdit[playerid][1][Position][4], GunEdit[playerid][1][Position][5], GunEdit[playerid][1][Bone], GunEdit[playerid][1][Hidden], GunEdit[playerid][1][WeaponTint],
			GunEdit[playerid][2][Position][0], GunEdit[playerid][2][Position][1], GunEdit[playerid][2][Position][2], GunEdit[playerid][2][Position][3], GunEdit[playerid][2][Position][4], GunEdit[playerid][2][Position][5], GunEdit[playerid][2][Bone], GunEdit[playerid][2][Hidden], GunEdit[playerid][2][WeaponTint],
			GunEdit[playerid][3][Position][0], GunEdit[playerid][3][Position][1], GunEdit[playerid][3][Position][2], GunEdit[playerid][3][Position][3], GunEdit[playerid][3][Position][4], GunEdit[playerid][3][Position][5], GunEdit[playerid][3][Bone], GunEdit[playerid][3][Hidden], GunEdit[playerid][3][WeaponTint],
			GunEdit[playerid][4][Position][0], GunEdit[playerid][4][Position][1], GunEdit[playerid][4][Position][2], GunEdit[playerid][4][Position][3], GunEdit[playerid][4][Position][4], GunEdit[playerid][4][Position][5], GunEdit[playerid][4][Bone], GunEdit[playerid][4][Hidden], GunEdit[playerid][4][WeaponTint], AccountData[playerid][pID]);
			mysql_pquery(g_SQL, string);
        }
		else if(response == 0)
		{
			new enum_index = GetWeaponIndex(weaponid);
			SetPlayerAttachedObject(playerid, GetWeaponObjectSlot(weaponid), GetWeaponModel(weaponid), GunEdit[playerid][enum_index][Bone], fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, 1.0, 1.0, 1.0, WeaponTintColor(GunEdit[playerid][enum_index][WeaponTint]), WeaponTintColor(GunEdit[playerid][enum_index][WeaponTint]));
		}
        EditingWeapon[playerid] = 0;
		return 1;
    }
	else
	{
		if(response)
		{
			if(AccountData[playerid][pToySelected] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih fashion untuk diubah!");

			if(fOffsetX > 1.0 && fOffsetX > -1.0)
			{
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Koordinat tidak valid!");
			}
			
			if(fOffsetY > 1.0 && fOffsetY > -1.0)
			{
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Koordinat tidak valid!");
			}
			
			if(fOffsetZ > 1.0 && fOffsetZ > -1.0)
			{
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Koordinat tidak valid!");
			}

			if(fScaleX > 2.0 && fScaleX > -2.0)
			{
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid scale!");
			}

			if(fScaleY > 2.0 && fScaleY > -2.0){
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid scale!");
			}

			if(fScaleZ > 2.0 && fScaleZ > -2.0){
				SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid scale!");
			}

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah posisi fashion tersebut.");

			pToys[playerid][AccountData[playerid][pToySelected]][toy_x] = fOffsetX;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_y] = fOffsetY;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_z] = fOffsetZ;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_rx] = fRotX;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_ry] = fRotY;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_rz] = fRotZ;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_sx] = fScaleX;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_sy] = fScaleY;
			pToys[playerid][AccountData[playerid][pToySelected]][toy_sz] = fScaleZ;
			
			SetPVarInt(playerid, "UpdatedToy", 1);
			SavePlayerFashionToMysql(playerid);

			RemovePlayerAttachedObject(playerid, AccountData[playerid][pToySelected]);
			SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				fOffsetX,
				fOffsetY,
				fOffsetZ,
				fRotX,
				fRotY,
				fRotZ,
				fScaleX,
				fScaleY,
				fScaleZ,
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
		}
		else
		{
			if(AccountData[playerid][pToySelected] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item untuk diedit!");
			
			ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan perubahan fashion.");

			SetPlayerAttachedObject(playerid,
				AccountData[playerid][pToySelected],
				modelid,
				boneid,
				pToys[playerid][AccountData[playerid][pToySelected]][toy_x],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_y],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_z],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_ry],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_rz],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sx],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sy],
				pToys[playerid][AccountData[playerid][pToySelected]][toy_sz],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor1][4],
				pToys[playerid][AccountData[playerid][pToySelected]][matcolor2][4]);
		}
		TogglePlayerControllable(playerid, true);
	}
	return 1;
}

public OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid, Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ, Float:fRotX, Float:fRotY, Float:fRotZ,Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
	return Impl_OnPlayerEditAttachedObject(playerid, _:response, modelid, boneid, fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, fScaleX, fScaleY, fScaleZ);
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	NewbieOnKeyState(playerid, newkeys);
	if(newkeys & KEY_SPRINT && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && AccountData[playerid][pHoldingSkate])
	{
		if(!AccountData[playerid][pSkating])
		{
			AccountData[playerid][pSkating] = true;
			ApplyAnimation(playerid,"SKATE","skate_sprint",0.67,true,true,true,true,1,SYNC_ALL);
			SetPlayerAttachedObject(playerid, 9, 19878, 9, 0.152000, 0.046000, -0.023999, 14.200016, -89.100028, -98.299942, 1.000000, 1.000000, 1.000000);
		}
		else
		{
			AccountData[playerid][pSkating] = false;
			ApplyAnimation(playerid,"ped","FALL_COLLAPSE",4.1,false,true,true,false,0,SYNC_ALL);
			SetPlayerAttachedObject(playerid, 9, 19878, 6, -0.073999, 0.000000, 0.000000, -86.399948, 1.800001, 82.200019, 1.000000, 1.000000, 1.000000);
		}
	}

	if(newkeys & KEY_CTRL_BACK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(AccountData[playerid][pActivityTime] > 0)
        {
			if(pTakingKanabisTimer[playerid] && AccountData[playerid][pInCannabis] > -1)
			{
				pTakingKanabisTimer[playerid] = false;
				KanabisData[AccountData[playerid][pInCannabis]][kanabisTaken] = false;

				AccountData[playerid][pInCannabis] = -1;

				HideProgressBar(playerid);

				ClearAnimations(playerid, SYNC_ALL);
				StopLoopingAnim(playerid);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
				TogglePlayerControllable(playerid, true);

				AccountData[playerid][pActivityTime] = 0;
			}
			if(pProcessKanabisTimer[playerid])
			{
				pProcessKanabisTimer[playerid] = false;

				HideProgressBar(playerid);

				ClearAnimations(playerid, SYNC_ALL);
				StopLoopingAnim(playerid);
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
				TogglePlayerControllable(playerid, true);

				AccountData[playerid][pActivityTime] = 0;
			}
			if(AccountData[playerid][pJob] == JOB_FARMER)
			{
				if(CheckFarmerTimer(playerid))
				{
					pTakingPlantTimer[playerid] = false;
					pProcessChiliTimer[playerid] = false;
					pProcessRiceTimer[playerid] = false;
					pPorcessSugarTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_LUMBERJACK)
			{
				if(CheckLumberjackTimer(playerid))
				{
					pTakeWoodTimer[playerid] = false;
					pCutWoodTimer[playerid] = false;
					pGetBoardTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;

					AccountData[playerid][pCountingValue] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_MINER)
			{
				if(CheckMinerTimer(playerid))
				{
					pTakingStoneTimer[playerid] = false;
					pWashingStoneTimer[playerid] = false;
					pSmeltingStoneTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);

					if(IsPlayerAttachedObjectSlotUsed(playerid, 9)) 
                		RemovePlayerAttachedObject(playerid, 9);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_BUTCHER)
			{
				if(CheckButcherTimer(playerid))
				{
					pTakingChickTimer[playerid] = false;
					pCutingChickTimer[playerid] = false;
					pPackingChickTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_OILMAN)
			{
				if(CheckOilmanTimer(playerid))
				{
					pTakingOilTimer[playerid] = false;
					pRefiningOilTimer[playerid] = false;
					pMixingOilTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			} 
			else if(AccountData[playerid][pJob] == JOB_FISHERMAN)
			{
				if(CheckFishermanTimer(playerid))
				{
					pTakingFishTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);
					TogglePlayerControllable(playerid, true);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_MILKER)
			{
				if(CheckMilkerTimer(playerid))
				{
					pTakingSusuTimer[playerid] = false;
					pProcessSusuTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			}
			else if(AccountData[playerid][pJob] == JOB_TAILOR)
			{
				if(CheckTailorTimer(playerid))
				{
					pTakingWoolTimer[playerid] = false;
					pMakingFabricTimer[playerid] = false;
					pClothingTimer[playerid] = false;

					AccountData[playerid][pActivityTime] = 0;
					HideProgressBar(playerid);

					ClearAnimations(playerid, SYNC_ALL);
					StopLoopingAnim(playerid);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
					TogglePlayerControllable(playerid, true);
				}
			}
		}
    }
	else if(newkeys & KEY_WALK)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		{
			if(AccountData[playerid][pIsSmoking])
			{
				if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

				if(pIsVaping[playerid])
				{
					if(AccountData[playerid][pIsSmokeBlowing]) return 1;

					AccountData[playerid][pIsSmokeBlowing] = true;
					AccountData[playerid][pSmokedTimes]++;
					SetTimerEx("StartSmoking", 2100, false, "i", playerid);
					ApplyAnimation(playerid, "SMOKING", "M_smk_drag", 4.1, false, false, false, false, 0, SYNC_ALL);
				}
				else
				{
					if(AccountData[playerid][pIsSmokeBlowing]) return 1;

					AccountData[playerid][pIsSmokeBlowing] = true;
					AccountData[playerid][pSmokedTimes]++;
					SetTimerEx("StartSmoking", 3500, false, "i", playerid);
					ApplyAnimation(playerid, "GANGS", "smkcig_prtl", 4.1, false, true, true, true, 1, SYNC_ALL);
				}
			}
		}

		if(AccountData[playerid][pEatingStep] > 0)
		{
			if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

			AccountData[playerid][pEatingStep]--;

			switch(AccountData[playerid][pEatingIndexID])
			{
				case 1: //kemangi
				{
					AccountData[playerid][pHunger] += 20;
					PlayEatingAnim(playerid, 2355, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 2:
				{
					AccountData[playerid][pHunger] += 20;
					PlayEatingAnim(playerid, 19579, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 3:
				{
					AccountData[playerid][pHunger] += 10;
					PlayEatingAnim(playerid, 2769, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 4: //sate
				{
					AccountData[playerid][pHunger] += 10;
					PlayEatingAnim(playerid, 2219, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 5: //beef truffle
				{
					AccountData[playerid][pHunger] += 20;
					PlayEatingAnim(playerid, 2219, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 6: //chicken garlic
				{
					AccountData[playerid][pHunger] += 10;
					PlayEatingAnim(playerid, 2355, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 7: //ayam gulai
				{
					AccountData[playerid][pHunger] += 15;
					PlayEatingAnim(playerid, 2355, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 8: //burger
				{
					AccountData[playerid][pHunger] += 25;
					PlayEatingAnim(playerid, 2703, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 9: //teriyaki
				{
					AccountData[playerid][pHunger] += 15;
					PlayEatingAnim(playerid, 2355, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
				case 10: //fried chicken
				{
					AccountData[playerid][pHunger] += 20;
					PlayEatingAnim(playerid, 2355, "FOOD", "EAT_Burger", 3.0, false, true, true, true, 1);
				}
			}
			AccountData[playerid][pEatingDrinking] = true;
			AccountData[playerid][pActivityTime] = 1;
			PB_SetLabel(playerid, "MAKAN");
			ShowProgressBar(playerid);
			pEatingBarTimer[playerid] = true;

			if(AccountData[playerid][pEatingStep] <= 0)
			{
				AccountData[playerid][pEatingIndexID] = 0;
				AccountData[playerid][pEatingStep] = 0;
				ShowTDN(playerid, NOTIFICATION_WARNING, "Anda telah selesai mengonsumsi makanan dan menghabiskannya.");
			}
		}

		if(AccountData[playerid][pDrinkingStep] > 0)
		{
			if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

			AccountData[playerid][pDrinkingStep]--;

			switch(AccountData[playerid][pEatingIndexID])
			{
				case 1: //sunda kelapa
				{
					AccountData[playerid][pThirst] += 20;
					PlayDrinkingAnim(playerid, 19564, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 2:
				{
					AccountData[playerid][pThirst] += 20;
					PlayDrinkingAnim(playerid, 19835, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 3:
				{
					AccountData[playerid][pThirst] += 10;
					PlayDrinkingAnim(playerid, 1546, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 4: //es cendol
				{
					AccountData[playerid][pThirst] += 10;
					PlayDrinkingAnim(playerid, 19569, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 5: //lemon tea
				{
					AccountData[playerid][pThirst] += 20;
					PlayDrinkingAnim(playerid, 1546, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 6:
				{
					AccountData[playerid][pThirst] += 10;
					PlayDrinkingAnim(playerid, 19563, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 7: //es lilin
				{
					AccountData[playerid][pThirst] += 15;
					PlayDrinkingAnim(playerid, 19565, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 8: //coca-cola
				{
					AccountData[playerid][pThirst] += 25;
					PlayDrinkingAnim(playerid, 2647, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 9: //rootbeer
				{
					AccountData[playerid][pThirst] += 15;
					PlayDrinkingAnim(playerid, 1546, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
				case 10: //guinness
				{
					AccountData[playerid][pThirst] += 20;
					PlayDrinkingAnim(playerid, 1669, "VENDING", "VEND_Drink2_P", 3.0, false, true, true, true, 1);
				}
			}

			AccountData[playerid][pEatingDrinking] = true;
			AccountData[playerid][pActivityTime] = 1;
			PB_SetLabel(playerid, "MINUM");
			ShowProgressBar(playerid);
			pEatingBarTimer[playerid] = true;

			if(AccountData[playerid][pDrinkingStep] <= 0)
			{
				AccountData[playerid][pEatingIndexID] = 0;
				AccountData[playerid][pDrinkingStep] = 0;
				ShowTDN(playerid, NOTIFICATION_WARNING, "Anda telah selesai minum dan menghabiskannya.");
			}
		}
	}
	else if(newkeys & KEY_NO && !AccountData[playerid][pKnockdown])
	{
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return 1;
		if(AccountData[playerid][pInEvent]) return 1;
		if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat akses radial menu saat ini!");

		ShowRadialUI(playerid);
    }
	return 1;
}

public OnDialogPerformed(playerid, const dialog[], response, success) 
{
    return 1;
}

public OnVehicleHealthChange(vehicleid, Float:newhealth, Float:oldhealth)
{
	if(newhealth < 350.0)
    {
        SetValidVehicleHealth(vehicleid, 350.0);
        SwitchVehicleEngine(vehicleid, false);
    }
	return 1;
}

public OnVehicleSpawn(vehicleid)
{
	if(!Iter_Contains(Vehicle, vehicleid)) return 0;

	new impstr[158];
	foreach(new i : Player)
	{
		if(vehicleid == JobVehicle[i])
		{
			DestroyVehicle(JobVehicle[i]);
		}
		
		if(vehicleid == TrailerVehicle[i])
		{
			DestroyVehicle(TrailerVehicle[i]);
		}

		if(vehicleid == FactionHeliVeh[i])
		{
			DestroyVehicle(FactionHeliVeh[i]);
		}

		if(vehicleid == ShowroomVeh[i])
		{
			DestroyVehicle(ShowroomVeh[i]);
		}

		if(AccountData[i][pFaction] != FACTION_NONE)
		{
			if(vehicleid == PlayerFactionVehicle[i][AccountData[i][pFaction]])
			{
				if(VehicleCore[PlayerFactionVehicle[i][AccountData[i][pFaction]]][vIsDeath])
				{
					if(IsValidVehicle(PlayerFactionVehicle[i][AccountData[i][pFaction]]))
						DestroyVehicle(PlayerFactionVehicle[i][AccountData[i][pFaction]]);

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
		}
			
		if(vehicleid == EventVehicle[i])
		{
			DestroyVehicle(EventVehicle[i]);
		}

		if((pInSpecMode[i] == 2 || pInSpecMode[i] == 3) && SavingVehID[i] == vehicleid)
		{
			GetVehicleBoot(vehicleid, AccountData[i][pPos][0], AccountData[i][pPos][1], AccountData[i][pPos][2]);

			AccountData[i][pInterior] = GetVehicleInterior(vehicleid);
			AccountData[i][pWorld] = GetVehicleVirtualWorld(vehicleid);
			
			if(!AccountData[i][pIsUsingUniform])
				SetSpawnInfo(i, NO_TEAM, AccountData[i][pSkin], AccountData[i][pPos][0], AccountData[i][pPos][1], AccountData[i][pPos][2], 180.0, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			else
				SetSpawnInfo(i, NO_TEAM, AccountData[i][pUniform], AccountData[i][pPos][0], AccountData[i][pPos][1], AccountData[i][pPos][2], 180, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);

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
			if(vehicleid == g_CarstealCarPhysic[i])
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
		if(vehicleid == PlayerVehicle[vid][pVehPhysic])
		{
			if(!PlayerVehicle[vid][pVehInsuranced])
			{
				SetVehiclePos(PlayerVehicle[vid][pVehPhysic], PlayerVehicle[vid][pVehPos][0], PlayerVehicle[vid][pVehPos][1], PlayerVehicle[vid][pVehPos][2]);
				SetVehicleZAngle(vehicleid, PlayerVehicle[vid][pVehPos][3]);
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

					if(Iter_Contains(Vehicle, PlayerVehicle[vid][pVehPhysic]))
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
					if(Iter_Contains(Vehicle, PlayerVehicle[vid][pVehPhysic]))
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
		if(vehicleid == GM[adminV][i])
		{
			DestroyVehicle(GM[adminV][i]);
		}
	}
	if(Vehicle_RadarToggle[vehicleid] == true)
	{
		Vehicle_RadarToggle[vehicleid] = false;
	}
	return 1;
}

stock Impl_OnPlayerWeaponShot(playerid, weaponid, hittype)
{
	if(playerid != INVALID_PLAYER_ID)
	{
		if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

		if(GetPlayerSkin(playerid) == 0)
		{
			AccountData[playerid][pSkin] = 1;
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			KickEx(playerid);
			return 0;
		}

		if(!AVC_PConnected[playerid])
		{
			Kick(playerid);
			return 0;
		}
		
		new string[144];
		if(!AccountData[playerid][pInEvent])
		{
			if(IsProhibitedWeapon(weaponid))
			{
				Kick(playerid);
				return 0;
			}

			if(weaponid >= 1 && weaponid <= 45)
			{
				if(weaponid != 40 && GunData[playerid][g_aWeaponSlots[weaponid]][WeaponType] == WEAPON_TYPE_NONE)
				{
					format(string, sizeof(string), "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena diduga Weapon Hack. "YELLOW"[WS] [%s]", ReturnWeaponName(weaponid));
					SendClientMessage(playerid, Y_RED, string);
					SetWeapons(playerid);
					KickEx(playerid);
					return 0;
				}
			}
		}
		else
		{
			if(Iter_Contains(EvRedTeam, playerid))
			{
				if(weaponid != 0 && weaponid != EventInfo[redWeapon][0] && weaponid != EventInfo[redWeapon][1] && weaponid != EventInfo[redWeapon][2])
				{
					format(string, sizeof(string), "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena diduga Weapon Hack "YELLOW"[WS] [%s].", ReturnWeaponName(weaponid));
					SendClientMessage(playerid, Y_RED, string);
					SetWeapons(playerid);
					KickEx(playerid);
					return 0;
				}
			}
			else if(Iter_Contains(EvBlueTeam, playerid))
			{
				if(weaponid != 0 && weaponid != EventInfo[blueWeapon][0] && weaponid != EventInfo[blueWeapon][1] && weaponid != EventInfo[blueWeapon][2])
				{
					format(string, sizeof(string), "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena diduga Weapon Hack "YELLOW"[WS] [%s].", ReturnWeaponName(weaponid));
					SendClientMessage(playerid, Y_RED, string);
					SetWeapons(playerid);
					KickEx(playerid);
					return 0;
				}
			}
		}
	}

	switch(weaponid){ case 0..18, 39..54: return 1;} //invalid weapons

	if(weaponid == GetWeapon(playerid) && (weaponid >= 22 && weaponid <= 38) && !AccountData[playerid][pInEvent])
    {
		new slot = g_aWeaponSlots[weaponid];
		if(GunData[playerid][slot][WeaponAmmo]) {
			
			GunData[playerid][slot][WeaponAmmo]--;
			SetAmmoHud(playerid, GunData[playerid][slot][WeaponAmmo]);

			if(GunData[playerid][slot][WeaponAmmo] <= 0) {
				GunData[playerid][slot][WeaponAmmo] = 0;
				SetPlayerArmedWeapon(playerid, WEAPON:0);
				SIM(playerid, ""WHITE"Peluru pada senjata "RED"(%s) "WHITE"sudah habis.", ReturnWeaponName(weaponid));	
			}
		}	
	}

	if((weaponid = GetPlayerWeaponEx(playerid)) != 0 && GunData[playerid][g_aWeaponSlots[weaponid]][WeaponAmmo] <= 0 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && !AccountData[playerid][pInEvent]) 
	{
		TogglePlayerControllable(playerid, false);
		SetPlayerArmedWeapon(playerid, WEAPON:0);
		TogglePlayerControllable(playerid, true);
		SetCameraBehindPlayer(playerid);
	}

	if(IsPlayerHunting[playerid] && weaponid == 34)
    {
		if(Inventory_Count(playerid, "Hunt Ammo") > 0) Inventory_Remove(playerid, "Hunt Ammo");
    }

	if(hittype == _:BULLET_HIT_TYPE_PLAYER) //Taser system;
	{
		if(weaponid == 9)
		{
			return 0;
		}

		if(IsPlayerHunting[playerid] && weaponid == 34)
        {
            return 0;
        }

		if(!AccountData[playerid][pInEvent] && (AccountData[playerid][pFaction] != FACTION_LSPD || AccountData[playerid][pFaction] != FACTION_SAGOV))
		{
			SignalNembakPOS[0] = 0.0;
			SignalNembakPOS[1] = 0.0;
			SignalNembakPOS[2] = 0.0;

			static Float:shotX, Float:shotY, Float:shotZ, string[144];
			GetPlayerPos(playerid, shotX, shotY, shotZ);

			SignalNembakPOS[0] = shotX;
			SignalNembakPOS[1] = shotY;
			SignalNembakPOS[2] = shotZ;

			format(string, sizeof(string), "RADIO: "WHITE"Terjadi penembakan di daerah %s!", GetLocation(shotX, shotY, shotZ));
			if(gettime() > DelayShotNotif[playerid])
			{
				foreach(new i : LSPDDuty)
				{
					SendClientMessage(i, 0xFFD39BFF, string);
					DelayShotNotif[playerid] = gettime() + 10;
				}
			}
		}
	}	
	else if(hittype == _:BULLET_HIT_TYPE_VEHICLE)
	{
		if(weaponid == 9)
		{
			return 0;
		}
		
		if(IsPlayerHunting[playerid] && weaponid == 34)
        {
            return 0;
        }
	}
	return 1;
}

public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	return Impl_OnPlayerWeaponShot(playerid, _:weaponid, _:hittype);
}

public OnPlayerShootDynamicObject(playerid, weaponid, STREAMER_TAG_OBJECT:objectid, Float:x, Float:y, Float:z)
{
    return 1;
}

stock Impl_OnPlayerTakeDamage(playerid, issuerid, Float:amount, weaponid, bodypart)
{
	if(weaponid == 37 && issuerid == INVALID_PLAYER_ID)
	{
		new Float:phealthx;
		GetPlayerHealth(playerid, phealthx);
		SetPlayerHealthEx(playerid, phealthx+amount);
	}

	if(IsFirearmWeapon(weaponid))
	{
		if(issuerid != INVALID_PLAYER_ID)
		{
			if(!AccountData[playerid][pInEvent] && !AccountData[issuerid][pInEvent])
			{
				new Float:realdamage, Float:armour, Float:healthx;
				GetPlayerArmour(playerid, armour);
				GetPlayerHealth(playerid, healthx);

				if(AccountData[playerid][pHasArmor] && armour > 0.0)
				{
					if(AccountData[playerid][pFaction] != FACTION_LSPD)
					{
						if(bodypart == 4 || bodypart == 5 || bodypart == 6 || bodypart == 7 || bodypart == 8)
						{
							realdamage = amount - (amount * 0.25);
							
							SetPlayerArmour(playerid, armour);
							SetPlayerHealthEx(playerid, healthx - realdamage);
						}

						if(bodypart == 9) //kepala
						{
							realdamage = amount + (amount * 0.15);

							SetPlayerArmour(playerid, armour);
							SetPlayerHealthEx(playerid, healthx - realdamage);
						}
					}
				}
				else
				{
					if(bodypart == 9) //kepala
					{
						realdamage = amount + (amount * 0.15);
						SetPlayerHealthEx(playerid, healthx - realdamage);
					}

					if(bodypart == 4 || bodypart == 5 || bodypart == 6 || bodypart == 7 || bodypart == 8)
					{
						realdamage = amount - (amount * 0.25);
						SetPlayerHealthEx(playerid, healthx - realdamage);
					}
				}

				if(AccountData[playerid][pBodyPart][bodypart - 3] > 0.0) {
					AccountData[playerid][pBodyPart][bodypart - 3] -= realdamage;
					if(AccountData[playerid][pBodyPart][bodypart - 3] < 0.0) {
						AccountData[playerid][pBodyPart][bodypart - 3] = 0.0;
					}
				}

			}
		}
	}
	if(!AccountData[playerid][pInEvent])
	{
		if(issuerid != INVALID_PLAYER_ID)
		{
			if(IsPlayerInDynamicArea(playerid, AirportGreenZone) || AccountData[playerid][pInDoor] == 41 || AccountData[playerid][pInDoor] == 44)
			{
				AntiGZRetard[issuerid]++;
				ShowTDN(issuerid, NOTIFICATION_ERROR, "Anda akan ditendang dari server jika membuat kerusuhan di lokasi ini!");

				Dialog_Show(issuerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Anti Retard", ""RED"PERINGATAN KERAS!\n\n"YELLOW"Anda dilarang rusuh di area ini atau akan segera ditendang dari server!", "Tutup", "");
				if(AntiGZRetard[issuerid] == 3)
				{
					SendClientMessage(issuerid, Y_RED, "[AntiCheat] {DBD7D2}Anda telah ditendang dari server karena rusuh di area ini!");
					KickEx(issuerid);
				}
			}

			if(GetPlayerSkin(issuerid) == 0)
			{
				AccountData[issuerid][pSkin] = 1;
				SetPlayerSkin(issuerid, AccountData[playerid][pSkin]);
				return KickEx(issuerid);
			}
		}
	}
	return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
	return Impl_OnPlayerTakeDamage(playerid, issuerid, amount, _:weaponid, bodypart);
}

stock Impl_OnPlayerGiveDamage(playerid, damagedid, weaponid)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

	if(!AccountData[playerid][pInEvent])
	{
		if(weaponid >= 1 && weaponid <= 45)
		{
			if(weaponid != 40 && GunData[playerid][g_aWeaponSlots[weaponid]][WeaponType] == WEAPON_TYPE_NONE)
			{
				SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(weaponid));
				SetWeapons(playerid);
				KickEx(playerid);
				return 1;
			}

			if(!AccountData[playerid][pTaser] && !AccountData[playerid][pUseBeanbag])
			{
				if(weaponid != 40 && GunData[playerid][g_aWeaponSlots[weaponid]][WeaponID] != weaponid)
				{
					SendClientMessageEx(playerid, Y_RED, "[AntiCheat] {DBD7D2}Anda ditendang dari server karena diduga Weapon Hack "YELLOW"[%s].", ReturnWeaponName(weaponid));
					SetWeapons(playerid);
					KickEx(playerid);
					return 1;
				}
			}
		}
	}

	if((AccountData[playerid][pFaction] == FACTION_LSPD || AccountData[playerid][pFaction] == FACTION_SAGOV) && AccountData[playerid][pTaser] && weaponid == 23)
	{
		if(!IsPlayerStunned(damagedid))
			Tazer_OnPlayerGiveDamage(playerid, damagedid, weaponid);
	}

	if(AccountData[playerid][pFaction] == FACTION_LSPD && AccountData[playerid][pUseBeanbag] && weaponid == 25)
	{
		if(!IsPlayerStunned(damagedid))
			Beanbag_OnPlayerGiveDamage(playerid, damagedid, weaponid);
	}

	if(AccountData[playerid][pFaction] == FACTION_LSPD && AccountData[playerid][pTackleEnable])
	{
		if(!IsPlayerStunned(damagedid))
			Tackle_OnPlayerGiveDamage(playerid, damagedid, weaponid);
	}
	return 1;
}

public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
	return Impl_OnPlayerGiveDamage(playerid, damagedid, _:weaponid);
}

public OnVehicleMod(playerid, vehicleid, componentid)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

    printf("Vehicle %d was modded by ID %d with the componentid %d", vehicleid, playerid, componentid);
	switch(componentid)
    {
        case 1008..1010: if(IsPlayerInInvalidNosVehicle(playerid)) RemoveVehicleComponent(vehicleid, componentid);
    }
    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), componentid)) RemoveVehicleComponent(vehicleid, componentid);
    if(GetPlayerInterior(playerid) == 0)
    {
        SendClientMessage(playerid, Y_RED, "[AntiCheat] {DBD7D2}You have been kicked from the server due to suspected Vehicle Tuning Hack!");
		KickEx(playerid);
        return 0;
    }
    return 1;
}

public OnRconLoginAttempt(ip[], password[], success)
{
    if(!success)
    {
        printf("[RCON LOGIN] %s GAGAL LOGIN RCON MENGGUNAKAN PASSWORD %s", ip, password);
        new pip[16];
        foreach(new i : Player)
		{
            GetPlayerIp(i, pip, sizeof(pip));
            if(!strcmp(ip, pip, true))
            {
				RconAttempt[i]++;
				SendAdm(i, "Stop attempting to log in with RCON, or you will be banned shortly! [%d/3]", RconAttempt[i]);

				if(RconAttempt[i] >= 3)
				{
					SendAdm(i, "You have been kicked from the server for failed RCON attempts!");
                	BlockIpAddress(ip, 60000);
					KickEx(i);
				}
            }
        }
    }
    return 1;
}

public OnVehicleSirenStateChange(playerid, vehicleid, newstate)
{
	if(!AccountData[playerid][IsLoggedIn] || !AccountData[playerid][pSpawned]) return Kick(playerid);

	if(IsLSPDVehicle(vehicleid) || IsLSFDVehicle(vehicleid))
    {
		if(newstate == 1)
		{
			for(new x; x < 5; x++)
			{
				if(DestroyDynamicObject(FactionVehSiren[vehicleid][x]))
					FactionVehSiren[vehicleid][x] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
			}
			
			if(GetVehicleModel(vehicleid) == 426) //premier
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.440, -0.060, 0.880, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][1] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][1], vehicleid, 0.639, -1.750, 0.360, 0.000, 0.000, 0.000);
			}
			else if(GetVehicleModel(vehicleid) == 560) //sultan
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.360, 0.010, 0.870, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][1] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][1], vehicleid, 0.550, -1.330, 0.479, 0.000, 0.000, 0.000);
			}
			else if(GetVehicleModel(vehicleid) == 415) //cheetah
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646, 0, 0, 0, 0, 0, 0, -1, -1, -1, 200.00, 200.00, -1);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.230, -0.190, 0.659, 0.000, 0.000, 0.000);
			}
			else if(GetVehicleModel(vehicleid) == 541) //bullet
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.330, -0.240, 0.680, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][1] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][1], vehicleid, 0.000, 1.989, -0.390, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][2] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][2], vehicleid, -0.420, -2.269, 0.120, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][3] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][3], vehicleid, 0.409, -2.249, 0.120, 0.000, 180.000, 0.000);
				FactionVehSiren[vehicleid][4] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][4], vehicleid, 0.000, -1.801, 0.030, 0.000, 0.000, 180.000);
			}
			else if(GetVehicleModel(vehicleid) == 411) //infernus
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.360, -0.060, 0.760, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][1] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][1], vehicleid, 0.000, 2.591, -0.380, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][2] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][2], vehicleid, 0.000, -2.200, -0.160, 0.000, 0.000, 180.000);
				FactionVehSiren[vehicleid][3] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][3], vehicleid, -0.530, -2.480, -0.070, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][4] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][4], vehicleid, 0.529, -2.480, -0.070, 0.000, 180.000, 0.000);
			}
			else if(GetVehicleModel(vehicleid) == 451) //turismo
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(18646,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, -0.270, -0.360, 0.620, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][1] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][1], vehicleid, 0.000, 2.220, -0.470, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][2] = CreateDynamicObject(19419,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][2], vehicleid, 0.000, -2.110, -0.320, 0.000, 0.000, 180.000);
				FactionVehSiren[vehicleid][3] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][3], vehicleid, -0.610, -2.520, -0.200, 0.000, 0.000, 0.000);
				FactionVehSiren[vehicleid][4] = CreateDynamicObject(19797,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
				AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][4], vehicleid, 0.620, -2.520, -0.200, 0.000, 180.000, 0.000);
			}
			else if(GetVehicleModel(vehicleid) == 416) //ambulance
			{
				FactionVehSiren[vehicleid][0] = CreateDynamicObject(11701,0.0,0.0,-1000.0,0.0,0.0,0.0,0,0,-1,200.0,200.0);
    			AttachDynamicObjectToVehicle(FactionVehSiren[vehicleid][0], vehicleid, 0.000, 0.890, 1.230, 0.000, 0.000, 0.000);
			}
		}
		else
		{
			for(new x; x < 5; x++)
			{
				if(DestroyDynamicObject(FactionVehSiren[vehicleid][x]))
					FactionVehSiren[vehicleid][x] = STREAMER_TAG_OBJECT: INVALID_STREAMER_ID;
			}
		}
	}
	return 1;
}

public OnPlayerStreamIn(playerid, forplayerid)
{
	return 1;
}

public OnPlayerStreamOut(playerid, forplayerid)
{
	return 1;
}

public OnVehicleStreamIn(vehicleid, forplayerid)
{
	return 1;
}

public OnVehicleStreamOut(vehicleid, forplayerid)
{
	return 1;
}

YCMD:pl(playerid, params[], help)
{
    new sounds;

    if(sscanf(params, "d", sounds))
    {
        SUM(playerid, "/pl [sound id]");
        return 1;
    }

    PlayerPlaySound(playerid, sounds, 0.0, 0.0, 0.0);
    return 1;
}

//hotkeys
forward FS_OpenInventory(playerid);
public FS_OpenInventory(playerid)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
	if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(pShortcutResultShown[playerid]) return 1;

	AccountData[playerid][pSelectItem] = -1;
	AccountData[playerid][pItemQuantity] = 0;

	HideRadialUI(playerid);
	
    AllGuiHide(playerid);

	PlayerPlaySound(playerid, 1039, 0.0, 0.0, 0.0);
	Inventory_Show(playerid, 1);

	pShortcutResultShown[playerid] = true;
	return 1;
}

forward FS_ChangeVoiceRadius(playerid);
public FS_ChangeVoiceRadius(playerid)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	switch(pVoiceDistanceStatus[playerid])
	{
		case 0:
		{
			pVoiceDistanceStatus[playerid] = 1;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 14.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~b~NORMAL");
		}
		case 1:
		{
			pVoiceDistanceStatus[playerid] = 2;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 6.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~y~BISIK");
		}
		case 2:
		{
			pVoiceDistanceStatus[playerid] = 0;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 40.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~r~TERIAK");
		}
	}

	HudPushVitals(playerid);
	return 1;
}

forward FS_OpenRadio(playerid);
public FS_OpenRadio(playerid)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(!PlayerVoiceData[playerid][pHasRadio]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki radio!");
    if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
    if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya untuk suut ini!");
	if(pShortcutResultShown[playerid]) return 1;
	
    new strls[128];
    format(strls, sizeof(strls), "%d", PlayerVoiceData[playerid][pRadioFreq]);
    PlayerTextDrawSetString(playerid, RadioVoiceFreqTD[playerid], strls);
    ShowRadioVoiceTD(playerid);

    if(!IsPlayerInAnyVehicle(playerid))
	{
        ApplyAnimation(playerid, "ped","Jetpack_Idle", 4.1, false, false, false, true, 0, SYNC_ALL);
	    SetPlayerAttachedObject(playerid, 9, 19942, 5, 0.043000, 0.022999, -0.006000, -112.000022, -34.900020, -8.500002, 1.000000, 1.000000, 1.000000);
    }

	pShortcutResultShown[playerid] = true;
	return 1;
}

forward FS_ResetAnimation(playerid);
public FS_ResetAnimation(playerid)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
    if(IsPlayerStunned(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(OJailData[playerid][jailed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pInEvent]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(!gPlayerUsingLoopingAnim[playerid]) return 1;
	
	gPlayerUsingLoopingAnim[playerid] = false;
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
	RemovePlayerAttachedObject(playerid, 9);
	StopRunningAnimation(playerid);
	return 1;
}

forward FS_UseItemOnSlot(playerid, slots);
public FS_UseItemOnSlot(playerid, slots)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");
	if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
    if(IsPlayerStunned(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(pShortcutResultShown[playerid]) return 1;
	if(!Inv_ValidPlayerSlot(slots)) return 1;
	if(!InventoryData[playerid][slots][invExists]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada item di dalam slot!");
	
	HideRadialUI(playerid);
	new itemName[INV_NAME_LEN];
	strcopy(itemName, InventoryData[playerid][slots][invItem]);
	OnPlayerUseItem(playerid, itemName);
	return 1;
}

forward FS_VehicleLockStatus(playerid);
public FS_VehicleLockStatus(playerid)
{
	if(!AccountData[playerid][pSpawned]) return 1;
	if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
    if(IsPlayerStunned(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pCuffed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(pShortcutResultShown[playerid]) return 1;

	HideRadialUI(playerid);

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new vehid = GetPlayerVehicleID(playerid);
		if(vehid == INVALID_VEHICLE_ID) return 1;
		
		foreach(new pv : PvtVehicles)
		{
			if(PlayerVehicle[pv][pVehPhysic] == vehid)
			{
				if(PlayerVehicle[pv][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan milik anda!");
				if(PlayerVehicle[pv][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini adlam kondisi tirelocked!");

				static string[84];
				switch(VehicleCore[vehid][vCoreLocked])
				{
					case false:
					{
						VehicleCore[vehid][vCoreLocked] = true;
						SwitchVehicleDoors(vehid, true);
						format(string, sizeof(string), "~y~%s~n~~r~Terkunci", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
						GameTextForPlayer(playerid, string, 2000, 4);

						if(!GetLightStatus(vehid))
						{
							VehicleCore[vehid][vIsRemoted] = true;
							VehicleCore[vehid][vRemotedCount] = 0;
							VehicleCore[vehid][vRemotedType] = 1;
						}
					}
					case true:
					{
						VehicleCore[vehid][vCoreLocked] = false;
						SwitchVehicleDoors(vehid, false);
						format(string, sizeof(string), "~y~%s~n~~g~Terbuka", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
						GameTextForPlayer(playerid, string, 2000, 4);

						if(!GetLightStatus(vehid))
						{
							VehicleCore[vehid][vIsRemoted] = true;
							VehicleCore[vehid][vRemotedCount] = 0;
							VehicleCore[vehid][vRemotedType] = 2;
						}
					}
				}
				PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
				ApplyAnimation(playerid, "WEAPONS", "SHP_Ar_Ret_S", 4.1, false,true,true,false,0,SYNC_ALL);
			}
		}
	}
	else
	{
		new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
		if(vehid == INVALID_VEHICLE_ID) return 1;
		
		static string[84];
		foreach(new pv : PvtVehicles)
		{
			if(PlayerVehicle[pv][pVehPhysic] == vehid)
			{
				if(PlayerVehicle[pv][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini bukan milik anda!");
				if(PlayerVehicle[pv][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini adlam kondisi tirelocked!");

				switch(VehicleCore[vehid][vCoreLocked])
				{
					case false:
					{
						VehicleCore[vehid][vCoreLocked] = true;
						SwitchVehicleDoors(vehid, true);
						format(string, sizeof(string), "~y~%s~n~~r~Terkunci", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
						GameTextForPlayer(playerid, string, 2000, 4);

						if(!GetLightStatus(vehid))
						{
							VehicleCore[vehid][vIsRemoted] = true;
							VehicleCore[vehid][vRemotedCount] = 0;
							VehicleCore[vehid][vRemotedType] = 1;
						}
					}
					case true:
					{
						VehicleCore[vehid][vCoreLocked] = false;
						SwitchVehicleDoors(vehid, false);
						format(string, sizeof(string), "~y~%s~n~~g~Terbuka", GetVehicleModelName(GetVehicleModel(PlayerVehicle[pv][pVehPhysic])));
						GameTextForPlayer(playerid, string, 2000, 4);


						if(!GetLightStatus(vehid))
						{
							VehicleCore[vehid][vIsRemoted] = true;
							VehicleCore[vehid][vRemotedCount] = 0;
							VehicleCore[vehid][vRemotedType] = 2;
						}
					}
				}
				PlayerPlayNearbySound(playerid, SOUND_LOCK_CAR_DOOR);
				ApplyAnimation(playerid, "WEAPONS", "SHP_Ar_Ret_S", 4.1, false,true,true,false,0,SYNC_ALL);
			}
		}
	}
	return 1;
}