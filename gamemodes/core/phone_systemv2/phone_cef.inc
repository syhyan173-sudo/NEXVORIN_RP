
#include "core/cef/cef_api"

#define MAX_CONTACTS		100
#define CEF_RESOURCE_PHONE	"ui_phone"
#define CEF_URL_PHONE		"http://cef/ui_phone/index.html"

#define PHONE_TEXT_CELLS	8
#define PHONE_TEXT_MAX		(PHONE_TEXT_CELLS * 4 + 1)
#define PHONE_TYPE_TEXT		1,1,1,1,1,1,1,1
#define PHONE_TYPE_INT		1
#define PHONE_ARG_INT(%0)	1, %0
#define PHONE_EMIT_TEXT(%0)	1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]

#define PHONE_RING_SECONDS	30
#define PHONE_AIRDROP_RANGE	5.0
#define PHONE_HISTORY_LIMIT	150
#define PHONE_LOG_LIMIT		30
#define PHONE_TRANSFER_FEE	0.04
#define PHONE_JOB_LIMIT		40

#define PHONE_VALET_FEE		200
#define PHONE_VALET_COOLDOWN	60000	// ms
#define PHONE_VEH_REMOTE_RANGE	30.0

#define PHONE_UBER_ORDER_TIME	300
#define PHONE_UBER_FREE_FARE	250
#define PHONE_UBER_PART_LEN	32
#define PHONE_UBER_REVIEW_PARTS	4
#define PHONE_UBER_COMMENT_MAX	(PHONE_UBER_PART_LEN * PHONE_UBER_REVIEW_PARTS)
#define PHONE_UBER_REVIEW_MAX	5
#define PHONE_ADVERT_DELAY	600
#define PHONE_ADVERT_PARTS	5
#define PHONE_ADVERT_PART_LEN	32

enum contactData
{
	contactID,
	contactExists,
	contactName[32],
	contactNumber[64],
	contactOwnerID,
	contactUnread,
	contactBlocked
};
new ContactData[MAX_PLAYERS][MAX_CONTACTS][contactData];
new PhoneValetReady[MAX_PLAYERS];
new RateDriverAcc[MAX_PLAYERS];
new RateDriverName[MAX_PLAYERS][MAX_PLAYER_NAME + 1];
new RateBuf[MAX_PLAYERS][PHONE_UBER_REVIEW_PARTS][PHONE_TEXT_MAX];

new const PhoneUberDest[][32] = { "Nexvorin Tower", "Pasar Baru", "Stasiun Kota Lama", "Taman Kota Selatan" };
new const PhoneUberFare[] = { 250, 150, 200, 180 };

new PhoneAdParts[MAX_PLAYERS][PHONE_ADVERT_PARTS][PHONE_TEXT_MAX];

new PhoneState[MAX_PLAYERS],
	PhonePartner[MAX_PLAYERS],
	bool:PhoneIsCaller[MAX_PLAYERS],
	PhoneCallStarted[MAX_PLAYERS],
	PhoneAnsweredAt[MAX_PLAYERS],
	PhoneRingTimer[MAX_PLAYERS],
	PhoneCallFrom[MAX_PLAYERS][24],
	PhoneCallTo[MAX_PLAYERS][24];

new bool:PhoneCefReady[MAX_PLAYERS],
	bool:PhoneCefOpen[MAX_PLAYERS];

forward OnPhoneReady(playerid, browserid);
forward OnPhoneClose(playerid, browserid);
forward OnPhoneVisibility(playerid, browserid, visible);
forward OnPhoneAppOpened(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneAppClosed(playerid, browserid);
forward OnPhoneSendMessage(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, b0, b1, b2, b3, b4, b5, b6, b7);
forward OnPhoneCall(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneEndCall(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneAnswer(playerid, browserid, accept);
forward OnPhoneTransfer(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7, amount);
forward OnPhoneAirdrop(playerid, browserid, targetid);
forward OnPhoneJob(playerid, browserid, idx);
forward OnPhoneGpsSync(playerid, browserid);
forward OnPhoneGpsMark(playerid, browserid, id);
forward OnPhoneGpsUnmark(playerid, browserid);
forward OnPhoneGpsClick(playerid, browserid, x, y);
forward OnPhoneContactSave(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, m0, m1, m2, m3, m4, m5, m6, m7);
forward OnPhoneContactDelete(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7);
forward OnPhoneShareContact(playerid, browserid, on);
forward OnPhoneAirplane(playerid, browserid, on);
forward OnPhoneVehLock(playerid, browserid, slot);
forward OnPhoneVehTrack(playerid, browserid, slot);
forward OnPhoneVehValet(playerid, browserid, slot);
forward OnPhoneUberSync(playerid, browserid);
forward OnPhoneUberOrder(playerid, browserid, idx);
forward OnPhoneUberCancel(playerid, browserid);
forward OnPhoneUberAccept(playerid, browserid, custid);
forward OnPhoneUberComplete(playerid, browserid);
forward OnPhoneUberOrderFree(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward PhoneUberCreateTables();
forward PhoneUberLoadDriver(custid, driverid);
forward PhoneUberAskRate(custid);
forward OnUberDriverStats(custid, dacc, dname[]);
forward OnUberReviewsLoaded(custid, dacc);
forward OnPhoneRatePart(playerid, browserid, idx, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneRateSubmit(playerid, browserid, stars);
forward OnPhoneRateSkip(playerid, browserid);
forward OnPhoneWaChatDelete(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneWaRead(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7);
forward PhonePresenceEmit(viewerid, const number[]);
forward PhonePresenceBroadcast(const number[]);
forward OnPresenceSeen(viewerid, const number[]);
forward OnPresenceSaved(const mine[]);
forward OnWaSendersNotify(playerid, const mine[]);
forward PhoneWaLoadMeta(playerid);
forward OnPhoneWaHiddenLoaded(playerid);
forward OnPhoneWaStateLoaded(playerid);
forward OnPhoneWaUnreadLoaded(playerid);
forward OnPhoneAdPart(playerid, browserid, idx, t0, t1, t2, t3, t4, t5, t6, t7);
forward OnPhoneAdSubmit(playerid, browserid);
forward OnPhoneAdSync(playerid, browserid);
forward LoadPlayerContact(playerid);
forward OnContactAdd(playerid, id);
forward OnPhoneRingTimeout(callerid, calleeid);
forward OnPhoneHistoryLoaded(playerid);
forward OnPhoneBankHistoryLoaded(playerid);
forward OnPhoneCallLogLoaded(playerid);
forward PhoneOnCefInitialize(playerid, success);
forward PhoneOnBrowserCreated(playerid);
forward PhoneShowUI(playerid);
forward PhoneHideUI(playerid);
forward CreatePhoneUI();
forward PhoneWaCreateTables();


stock PhonePackText(const text[], cells[PHONE_TEXT_CELLS])
{
	new len = strlen(text), index = 0;

	for(new cell = 0; cell < PHONE_TEXT_CELLS; cell++)
	{
		new value = 0;

		for(new byte = 0; byte < 4; byte++)
		{
			new character = 0;

			if(index < len)
			{
				character = text[index];

				if(character < 32 || character > 126)
					character = '?';
			}

			value |= (character << (byte * 8));
			index++;
		}

		cells[cell] = value;
	}
	return 1;
}

stock PhoneTextFromCells(dest[], size, c0, c1, c2, c3, c4, c5, c6, c7)
{
	new cells[PHONE_TEXT_CELLS], p = 0, ended = 0;

	cells[0] = c0; cells[1] = c1; cells[2] = c2; cells[3] = c3;
	cells[4] = c4; cells[5] = c5; cells[6] = c6; cells[7] = c7;

	for(new i = 0; i < PHONE_TEXT_CELLS; i++)
	{
		for(new b = 0; b < 4; b++)
		{
			new ch = (cells[i] >> (b * 8)) & 0xFF;

			if(ch == 0) ended = 1;

			if(!ended && p < size - 1)
			{
				dest[p] = ch;
				p++;
			}
		}
	}

	dest[p] = EOS;
	return p;
}

stock PhoneDigitsOnly(text[])
{
	new p = 0;

	for(new i = 0; text[i] != EOS; i++)
	{
		if(text[i] >= '0' && text[i] <= '9')
		{
			text[p] = text[i];
			p++;
		}
	}

	text[p] = EOS;
	return p;
}

stock PhoneStripColours(text[])
{
	new p = 0, bool:inTag = false;

	for(new i = 0; text[i] != EOS; i++)
	{
		if(text[i] == '{')
		{
			inTag = true;
			continue;
		}
		if(inTag)
		{
			if(text[i] == '}') inTag = false;
			continue;
		}
		text[p] = text[i];
		p++;
	}

	text[p] = EOS;
	return p;
}

stock PhoneSetText(playerid, const eventname[], const text[])
{
	new cells[PHONE_TEXT_CELLS];

	PhonePackText(text, cells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, eventname, PHONE_EMIT_TEXT(cells));
	return 1;
}

stock PhoneNotify(playerid, const msg[])
{
	if(PhoneCefReady[playerid])
		return PhoneSetText(playerid, "phone:notify", msg);

	ShowTDN(playerid, NOTIFICATION_INFO, msg);
	return 1;
}

stock PhoneNameForNumber(playerid, const number[], name[], size)
{
	for(new i = 0; i < MAX_CONTACTS; i++)
	{
		if(!ContactData[playerid][i][contactExists]) continue;

		if(!strcmp(ContactData[playerid][i][contactNumber], number, false))
		{
			format(name, size, "%s", ContactData[playerid][i][contactName]);
			return 1;
		}
	}

	format(name, size, "%s", number);
	return 0;
}


stock PhoneSyncBank(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:setBank", PHONE_ARG_INT(AccountData[playerid][pBankMoney]));
	return 1;
}

stock PhoneSyncTime(playerid)
{
	new hour, minute, second;

	gettime(hour, minute, second);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:setTime", PHONE_ARG_INT(hour), PHONE_ARG_INT(minute));
	return 1;
}

stock PhoneSyncIdentity(playerid)
{
	PhoneSetText(playerid, "phone:setPlayerName", AccountData[playerid][pName]);
	PhoneSetText(playerid, "phone:setPlayerNumber", PlayerPhoneData[playerid][phoneNumber]);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:setShareContact", PHONE_ARG_INT(AccountData[playerid][pShareContact]));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:setAirplane", PHONE_ARG_INT(AccountData[playerid][phoneAirplaneMode]));
	return 1;
}

stock PhoneSyncContacts(playerid)
{
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:contactClear");

	for(new i = 0; i < MAX_CONTACTS; i++)
	{
		if(!ContactData[playerid][i][contactExists]) continue;

		new nameCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];

		PhonePackText(ContactData[playerid][i][contactName], nameCells);
		PhonePackText(ContactData[playerid][i][contactNumber], numCells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:contactAdd",
			PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(numCells));

		PhonePresenceEmit(playerid, ContactData[playerid][i][contactNumber]);
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:contactCommit");
	return 1;
}

stock PhoneSyncJobs(playerid)
{
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:jobClear");

	for(new i = 0; i < sizeof(_g_GPS_Job) && i < PHONE_JOB_LIMIT; i++)
	{
		new title[PHONE_TEXT_MAX], desc[PHONE_TEXT_MAX], titleCells[PHONE_TEXT_CELLS], descCells[PHONE_TEXT_CELLS];

		format(title, sizeof(title), "%s", _g_GPS_Job[i][JobName]);
		format(desc, sizeof(desc), "%s", _g_GPS_Job[i][Name]);
		PhoneStripColours(title);
		PhoneStripColours(desc);

		PhonePackText(title, titleCells);
		PhonePackText(desc, descCells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:jobAdd",
			PHONE_ARG_INT(i), PHONE_EMIT_TEXT(titleCells), PHONE_EMIT_TEXT(descCells));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:jobCommit");
	return 1;
}


stock bool:PhoneVehOwned(playerid, slot)
{
	if(slot < 0 || slot >= MAX_PLAYER_VEHICLE) return false;
	if(AccountData[playerid][pID] <= 0) return false;
	return PlayerVehicle[slot][pVehOwnerID] == AccountData[playerid][pID];
}

stock PhoneVehGetPos(slot, &Float:x, &Float:y, &Float:z)
{
	new vid = PlayerVehicle[slot][pVehPhysic];
	if(vid != INVALID_VEHICLE_ID) return GetVehiclePos(vid, x, y, z);

	x = PlayerVehicle[slot][pVehPos][0];
	y = PlayerVehicle[slot][pVehPos][1];
	z = PlayerVehicle[slot][pVehPos][2];
	return 1;
}

stock PhoneSyncVehicles(playerid)
{
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:vehClear");

	for(new i = 0; i < MAX_PLAYER_VEHICLE; i++)
	{
		if(!PhoneVehOwned(playerid, i)) continue;

		new nameStr[PHONE_TEXT_MAX], plateStr[PHONE_TEXT_MAX];
		new nameCells[PHONE_TEXT_CELLS], plateCells[PHONE_TEXT_CELLS];
		new vid = PlayerVehicle[i][pVehPhysic];
		new spawned = (vid != INVALID_VEHICLE_ID) ? 1 : 0;
		new locked = 0, fuel = 0;

		if(spawned)
		{
			locked = VehicleCore[vid][vCoreLocked] ? 1 : 0;
			fuel = floatround(float(VehicleCore[vid][vCoreFuel]));
		}
		else
		{
			locked = PlayerVehicle[i][pVehLocked] ? 1 : 0;
			fuel = PlayerVehicle[i][pVehFuel];
		}
		if(fuel < 0) fuel = 0;
		if(fuel > 100) fuel = 100;

		format(nameStr, sizeof(nameStr), "%s", GetVehicleModelName(PlayerVehicle[i][pVehModelID]));
		format(plateStr, sizeof(plateStr), "%s", PlayerVehicle[i][pVehPlate]);
		PhoneStripColours(nameStr);
		PhoneStripColours(plateStr);
		PhonePackText(nameStr, nameCells);
		PhonePackText(plateStr, plateCells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:vehAdd",
			PHONE_ARG_INT(i), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(plateCells),
			PHONE_ARG_INT(locked), PHONE_ARG_INT(fuel), PHONE_ARG_INT(spawned));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:vehCommit");
	return 1;
}

stock PhoneVehToggleLock(playerid, slot)
{
	if(!PhoneVehOwned(playerid, slot)) return PhoneNotify(playerid, "Kendaraan tidak ditemukan.");

	new vid = PlayerVehicle[slot][pVehPhysic];
	new bool:newLock;

	if(vid == INVALID_VEHICLE_ID)
	{
		newLock = !PlayerVehicle[slot][pVehLocked];
		PlayerVehicle[slot][pVehLocked] = newLock;
	}
	else
	{
		new Float:vx, Float:vy, Float:vz;
		GetVehiclePos(vid, vx, vy, vz);
		if(!IsPlayerInVehicle(playerid, vid) && GetPlayerDistanceFromPoint(playerid, vx, vy, vz) > PHONE_VEH_REMOTE_RANGE)
			return PhoneNotify(playerid, "Anda terlalu jauh dari kendaraan.");

		newLock = !VehicleCore[vid][vCoreLocked];
		VehicleCore[vid][vCoreLocked] = newLock;
		PlayerVehicle[slot][pVehLocked] = newLock;
		SwitchVehicleDoors(vid, newLock);
	}

	PhoneSyncVehicles(playerid);
	return PhoneNotify(playerid, newLock ? "Kendaraan dikunci." : "Kendaraan dibuka.");
}

stock PhoneVehTrack(playerid, slot)
{
	if(!PhoneVehOwned(playerid, slot)) return PhoneNotify(playerid, "Kendaraan tidak ditemukan.");

	new Float:x, Float:y, Float:z;
	PhoneVehGetPos(slot, x, y, z);
	if(x == 0.0 && y == 0.0) return PhoneNotify(playerid, "Lokasi kendaraan belum diketahui.");

	AccountData[playerid][pUsingGPS] = true;
	if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
		AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

	AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, x, y, z, x, y, z, 3.5, -1, -1, playerid, 10000.00, -1, 0);

	new msg[128];
	format(msg, sizeof(msg), "Lokasi kendaraan ditandai di GPS (%s).", GetLocation(x, y, z));
	return PhoneNotify(playerid, msg);
}

stock PhoneVehValet(playerid, slot)
{
	if(!PhoneVehOwned(playerid, slot)) return PhoneNotify(playerid, "Kendaraan tidak ditemukan.");
	if(IsPlayerInAnyVehicle(playerid)) return PhoneNotify(playerid, "Keluar dari kendaraan dulu untuk memanggil valet.");
	if(GetTickCount() < PhoneValetReady[playerid]) return PhoneNotify(playerid, "Valet sedang sibuk, coba lagi sebentar.");

	new vid = PlayerVehicle[slot][pVehPhysic];
	if(vid == INVALID_VEHICLE_ID) return PhoneNotify(playerid, "Kendaraan ada di garasi, valet tidak bisa mengantarnya.");

	foreach(new i : Player)
	{
		if(IsPlayerInVehicle(i, vid)) return PhoneNotify(playerid, "Kendaraan sedang dikendarai.");
	}

	if(AccountData[playerid][pBankMoney] < PHONE_VALET_FEE)
		return PhoneNotify(playerid, "Saldo bank tidak cukup untuk biaya valet.");

	new Float:px, Float:py, Float:pz, Float:pa;
	GetPlayerPos(playerid, px, py, pz);
	GetPlayerFacingAngle(playerid, pa);

	new Float:nx = px + 3.0 * floatsin(-pa, degrees);
	new Float:ny = py + 3.0 * floatcos(-pa, degrees);
	new Float:nz = pz + 1.0;

	SetVehiclePos(vid, nx, ny, nz);
	SetVehicleZAngle(vid, pa);

	PlayerVehicle[slot][pVehPos][0] = nx;
	PlayerVehicle[slot][pVehPos][1] = ny;
	PlayerVehicle[slot][pVehPos][2] = nz;
	PlayerVehicle[slot][pVehPos][3] = pa;

	AccountData[playerid][pBankMoney] -= PHONE_VALET_FEE;
	PhoneSyncBank(playerid);

	PhoneValetReady[playerid] = GetTickCount() + PHONE_VALET_COOLDOWN;
	PhoneSyncVehicles(playerid);
	return PhoneNotify(playerid, "Valet mengantarkan kendaraan ke lokasi Anda.");
}


stock PhoneUberClear(playerid)
{
	UberAppTemp[playerid][NeedUber] = false;
	UberAppTemp[playerid][NeedUberTimer] = 0;
	UberAppTemp[playerid][CostTemp] = 0;
	UberAppTemp[playerid][DestTemp][0] = EOS;
	return 1;
}

stock PhoneUberNotifyApp(playerid, const title[], const body[])
{
	if(!PhoneCefReady[playerid]) return 0;

	new appCells[PHONE_TEXT_CELLS], titleCells[PHONE_TEXT_CELLS], bodyCells[PHONE_TEXT_CELLS];
	PhonePackText("Trans", appCells);
	PhonePackText(title, titleCells);
	PhonePackText(body, bodyCells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:notifyApp",
		PHONE_EMIT_TEXT(appCells), PHONE_EMIT_TEXT(titleCells), PHONE_EMIT_TEXT(bodyCells));
	return 1;
}

stock PhoneEmitUberOrder(playerid, custid, bool:active)
{
	new nameStr[PHONE_TEXT_MAX], numStr[PHONE_TEXT_MAX], locStr[PHONE_TEXT_MAX], destStr[PHONE_TEXT_MAX];
	new nameCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS], locCells[PHONE_TEXT_CELLS], destCells[PHONE_TEXT_CELLS];

	format(nameStr, sizeof(nameStr), "%s", AccountData[custid][pName]);
	format(numStr, sizeof(numStr), "%s", PlayerPhoneData[custid][phoneNumber]);
	format(locStr, sizeof(locStr), "%s", GetLocation(UberAppTemp[custid][PosTemp][0], UberAppTemp[custid][PosTemp][1], UberAppTemp[custid][PosTemp][2]));
	format(destStr, sizeof(destStr), "%s", UberAppTemp[custid][DestTemp]);
	PhoneStripColours(nameStr);
	PhoneStripColours(locStr);
	PhoneStripColours(destStr);
	PhonePackText(nameStr, nameCells);
	PhonePackText(numStr, numCells);
	PhonePackText(locStr, locCells);
	PhonePackText(destStr, destCells);

	if(active)
	{
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberActive",
			PHONE_ARG_INT(custid), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(numCells),
			PHONE_EMIT_TEXT(locCells), PHONE_EMIT_TEXT(destCells), PHONE_ARG_INT(UberAppTemp[custid][CostTemp]));
	}
	else
	{
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberOrderAdd",
			PHONE_ARG_INT(custid), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(numCells),
			PHONE_EMIT_TEXT(locCells), PHONE_EMIT_TEXT(destCells), PHONE_ARG_INT(UberAppTemp[custid][CostTemp]));
	}
	return 1;
}

stock PhoneSyncUberDriver(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;

	new bool:isDriver = (AccountData[playerid][pFaction] == FACTION_UBER && AccountData[playerid][pOnDuty]);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberRole", PHONE_ARG_INT(isDriver ? 1 : 0));

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberOrderClear");
	if(isDriver)
	{
		foreach(new c : Player)
		{
			if(!UberAppTemp[c][NeedUber]) continue;
			if(UberAppTemp[c][ServiceAcceptedBy] != INVALID_PLAYER_ID) continue;
			if(gettime() > UberAppTemp[c][NeedUberTimer]) continue;
			PhoneEmitUberOrder(playerid, c, false);
		}
	}
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberOrderCommit");

	new active = -1;
	foreach(new c : Player)
	{
		if(UberAppTemp[c][ServiceAcceptedBy] == playerid) active = c;
	}
	if(active != -1)
	{
		PhoneEmitUberOrder(playerid, active, true);
	}
	else
	{
		new empty[PHONE_TEXT_CELLS] = {0, 0, 0, 0, 0, 0, 0, 0};
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberActive",
			PHONE_ARG_INT(-1), PHONE_EMIT_TEXT(empty), PHONE_EMIT_TEXT(empty),
			PHONE_EMIT_TEXT(empty), PHONE_EMIT_TEXT(empty), PHONE_ARG_INT(0));
	}
	return 1;
}

stock PhoneSyncUber(playerid)
{
	if(UberAppTemp[playerid][NeedUber] && gettime() > UberAppTemp[playerid][NeedUberTimer])
		PhoneUberClear(playerid);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberDestClear");
	for(new i = 0; i < sizeof(PhoneUberDest); i++)
	{
		new nameStr[PHONE_TEXT_MAX], nameCells[PHONE_TEXT_CELLS];
		format(nameStr, sizeof(nameStr), "%s", PhoneUberDest[i]);
		PhonePackText(nameStr, nameCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberDestAdd",
			PHONE_ARG_INT(i), PHONE_EMIT_TEXT(nameCells), PHONE_ARG_INT(PhoneUberFare[i]));
	}
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberDestCommit");

	new st = 0;
	if(UberAppTemp[playerid][ServiceAcceptedBy] != INVALID_PLAYER_ID) st = 2;
	else if(UberAppTemp[playerid][NeedUber]) st = 1;

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:uberState",
		PHONE_ARG_INT(st), PHONE_ARG_INT(Iter_Count(UberDuty)));
	if(st == 2) PhoneUberLoadDriver(playerid, UberAppTemp[playerid][ServiceAcceptedBy]);

	PhoneSyncUberDriver(playerid);
	return 1;
}

stock PhoneSyncUberAll()
{
	foreach(new d : UberDuty) PhoneSyncUberDriver(d);
	return 1;
}

stock PhoneUberOrder(playerid, idx)
{
	if(idx < 0 || idx >= sizeof(PhoneUberDest)) return PhoneNotify(playerid, "Tujuan tidak tersedia.");
	if(UberAppTemp[playerid][NeedUber] || UberAppTemp[playerid][ServiceAcceptedBy] != INVALID_PLAYER_ID)
		return PhoneNotify(playerid, "Anda sudah punya pesanan Uber yang aktif.");
	if(IsPlayerInAnyVehicle(playerid)) return PhoneNotify(playerid, "Anda sudah berada di dalam kendaraan.");
	if(AccountData[playerid][pBankMoney] < PhoneUberFare[idx])
		return PhoneNotify(playerid, "Saldo bank tidak cukup untuk memesan Uber.");

	new Float:px, Float:py, Float:pz;
	GetPlayerPos(playerid, px, py, pz);
	UberAppTemp[playerid][PosTemp][0] = px;
	UberAppTemp[playerid][PosTemp][1] = py;
	UberAppTemp[playerid][PosTemp][2] = pz;
	strcopy(UberAppTemp[playerid][DestTemp], PhoneUberDest[idx], 128);
	UberAppTemp[playerid][CostTemp] = PhoneUberFare[idx];
	UberAppTemp[playerid][PassangerTemp] = 1;
	UberAppTemp[playerid][NeedUberEat] = false;
	UberAppTemp[playerid][NeedUberTimer] = gettime() + PHONE_UBER_ORDER_TIME;
	UberAppTemp[playerid][ServiceAcceptedBy] = INVALID_PLAYER_ID;
	UberAppTemp[playerid][NeedUber] = true;

	new body[40];
	format(body, sizeof(body), "%s - %s", PhoneUberDest[idx], FormatMoney(PhoneUberFare[idx]));
	foreach(new d : UberDuty)
	{
		PhoneUberNotifyApp(d, "Order Uber baru", body);
		NotifCam_Push(d, NOTIFCAM_APP_UBER, "Pesanan masuk", body);
	}

	PhoneSyncUber(playerid);
	PhoneSyncUberAll();
	return PhoneNotify(playerid, "Pesanan Uber dikirim ke driver...");
}

stock PhoneUberCancel(playerid)
{
	if(UberAppTemp[playerid][ServiceAcceptedBy] != INVALID_PLAYER_ID)
		return PhoneNotify(playerid, "Driver sudah menerima pesanan Anda.");
	if(!UberAppTemp[playerid][NeedUber])
		return PhoneNotify(playerid, "Tidak ada pesanan yang bisa dibatalkan.");

	PhoneUberClear(playerid);
	PhoneSyncUber(playerid);
	PhoneSyncUberAll();
	return PhoneNotify(playerid, "Pesanan Uber dibatalkan.");
}

stock PhoneUberAccept(driverid, custid)
{
	if(custid < 0 || custid >= MAX_PLAYERS || !IsPlayerConnected(custid))
		return PhoneNotify(driverid, "Pemesan sudah tidak terhubung.");
	if(AccountData[driverid][pFaction] != FACTION_UBER || !AccountData[driverid][pOnDuty])
		return PhoneNotify(driverid, "Anda harus on duty sebagai Uber.");
	if(GetPlayerState(driverid) != PLAYER_STATE_DRIVER || !IsUberVehicle(GetPlayerVehicleID(driverid)))
		return PhoneNotify(driverid, "Anda harus berada di dalam kendaraan Uber!");

	foreach(new c : Player)
	{
		if(UberAppTemp[c][ServiceAcceptedBy] == driverid)
			return PhoneNotify(driverid, "Selesaikan pesanan aktif Anda terlebih dahulu.");
	}
	if(!UberAppTemp[custid][NeedUber] || UberAppTemp[custid][ServiceAcceptedBy] != INVALID_PLAYER_ID)
		return PhoneNotify(driverid, "Order itu sudah diambil driver lain.");
	if(gettime() > UberAppTemp[custid][NeedUberTimer])
	{
		PhoneUberClear(custid);
		PhoneSyncUber(custid);
		PhoneSyncUberAll();
		return PhoneNotify(driverid, "Order itu sudah kedaluwarsa.");
	}

	if(DestroyDynamicRaceCP(AccountData[driverid][UberRCP]))
		AccountData[driverid][UberRCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;
	new Float:px = UberAppTemp[custid][PosTemp][0], Float:py = UberAppTemp[custid][PosTemp][1], Float:pz = UberAppTemp[custid][PosTemp][2];
	AccountData[driverid][UberRCP] = CreateDynamicRaceCP(1, px, py, pz, px, py, pz, 3.5, -1, -1, driverid, 10000.00, -1, 0);

	UberAppTemp[custid][NeedUber] = false;
	UberAppTemp[custid][NeedUberTimer] = 0;
	UberAppTemp[custid][ServiceAcceptedBy] = driverid;

	new msg[128];
	format(msg, sizeof(msg), "(Uber) Driver %s telah menerima orderan anda, mohon tunggu di lokasi.", AccountData[driverid][pName]);
	SendClientMessage(custid, 0xc0c0c8A6, msg);
	PhoneUberNotifyApp(custid, "Driver ditemukan", "Driver menuju lokasi Anda");

	PhoneSyncUber(custid);
	PhoneSyncUberAll();
	return PhoneNotify(driverid, "Order diterima. Lokasi penjemputan ditandai di map.");
}

stock PhoneUberComplete(driverid)
{
	new custid = -1;
	foreach(new c : Player)
	{
		if(UberAppTemp[c][ServiceAcceptedBy] == driverid) custid = c;
	}
	if(custid == -1) return PhoneNotify(driverid, "Tidak ada pesanan aktif.");

	new cost = UberAppTemp[custid][CostTemp];
	if(AccountData[custid][pBankMoney] < cost) return PhoneNotify(driverid, "Saldo bank pemesan tidak cukup!");

	AccountData[custid][pBankMoney] -= cost;
	AccountData[driverid][pBankMoney] += cost;

	new query[160];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_BankMoney`=%d WHERE `pID`=%d", AccountData[custid][pBankMoney], AccountData[custid][pID]);
	mysql_tquery(g_SQL, query, "", "");
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_BankMoney`=%d WHERE `pID`=%d", AccountData[driverid][pBankMoney], AccountData[driverid][pID]);
	mysql_tquery(g_SQL, query, "", "");

	UberAppTemp[custid][ServiceAcceptedBy] = INVALID_PLAYER_ID;
	PhoneUberClear(custid);

	if(DestroyDynamicRaceCP(AccountData[driverid][UberRCP]))
		AccountData[driverid][UberRCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

	new msg[128];
	format(msg, sizeof(msg), "(Uber) Driver %s telah menyelesaikan orderan anda, jangan lupa berikan rating.", AccountData[driverid][pName]);
	SendClientMessage(custid, 0xc0c0c8A6, msg);
	format(msg, sizeof(msg), "(Uber) Order dari %s selesai, saldo bank bertambah %s", AccountData[custid][pName], FormatMoney(cost));
	SendClientMessage(driverid, 0xc0c0c8A6, msg);
	PhoneUberNotifyApp(custid, "Perjalanan selesai", "Biaya sudah dipotong dari bank");

	RateDriverAcc[custid] = AccountData[driverid][pID];
	format(RateDriverName[custid], MAX_PLAYER_NAME + 1, "%s", AccountData[driverid][pName]);
	PhoneUberAskRate(custid);
	PhoneUberNotifyApp(driverid, "Order selesai", "Saldo bank Anda bertambah");

	PhoneSyncBank(custid);
	PhoneSyncBank(driverid);
	PhoneSyncUber(custid);
	PhoneSyncUberAll();
	return 1;
}

public OnPhoneUberSync(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneSyncUber(playerid);
	return 1;
}

public OnPhoneUberOrder(playerid, browserid, idx)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneUberOrder(playerid, idx);
	return 1;
}

public OnPhoneUberCancel(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneUberCancel(playerid);
	return 1;
}

public OnPhoneUberAccept(playerid, browserid, custid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneUberAccept(playerid, custid);
	return 1;
}

public OnPhoneUberComplete(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneUberComplete(playerid);
	return 1;
}


stock PhoneUberOrderFree(playerid, const dest[])
{
	if(!dest[0]) return PhoneNotify(playerid, "Tulis tujuan terlebih dahulu.");
	if(UberAppTemp[playerid][NeedUber] || UberAppTemp[playerid][ServiceAcceptedBy] != INVALID_PLAYER_ID)
		return PhoneNotify(playerid, "Anda sudah punya pesanan Uber yang aktif.");
	if(IsPlayerInAnyVehicle(playerid)) return PhoneNotify(playerid, "Anda sudah berada di dalam kendaraan.");
	if(AccountData[playerid][pBankMoney] < PHONE_UBER_FREE_FARE)
		return PhoneNotify(playerid, "Saldo bank tidak cukup untuk memesan Uber.");

	new Float:px, Float:py, Float:pz;
	GetPlayerPos(playerid, px, py, pz);
	UberAppTemp[playerid][PosTemp][0] = px;
	UberAppTemp[playerid][PosTemp][1] = py;
	UberAppTemp[playerid][PosTemp][2] = pz;
	strcopy(UberAppTemp[playerid][DestTemp], dest, 128);
	UberAppTemp[playerid][CostTemp] = PHONE_UBER_FREE_FARE;
	UberAppTemp[playerid][PassangerTemp] = 1;
	UberAppTemp[playerid][NeedUberEat] = false;
	UberAppTemp[playerid][NeedUberTimer] = gettime() + PHONE_UBER_ORDER_TIME;
	UberAppTemp[playerid][ServiceAcceptedBy] = INVALID_PLAYER_ID;
	UberAppTemp[playerid][NeedUber] = true;

	new body[64];
	format(body, sizeof(body), "%s - %s", dest, FormatMoney(PHONE_UBER_FREE_FARE));
	foreach(new d : UberDuty)
	{
		PhoneUberNotifyApp(d, "Order Uber baru", body);
		NotifCam_Push(d, NOTIFCAM_APP_UBER, "Pesanan masuk", body);
	}

	PhoneSyncUber(playerid);
	PhoneSyncUberAll();
	return PhoneNotify(playerid, "Pesanan Uber dikirim ke driver...");
}

public OnPhoneUberOrderFree(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new dest[PHONE_TEXT_MAX];
	PhoneTextFromCells(dest, sizeof(dest), t0, t1, t2, t3, t4, t5, t6, t7);
	for(new i = 0; dest[i] != EOS; i++)
	{
		if(dest[i] == '{' || dest[i] == '}' || dest[i] == '%') dest[i] = ' ';
	}
	PhoneUberOrderFree(playerid, dest);
	return 1;
}

stock PhoneUberCreateTables()
{
	mysql_pquery(g_SQL, "CREATE TABLE IF NOT EXISTS `uber_reviews` (`id` INT NOT NULL AUTO_INCREMENT, `driver_id` INT NOT NULL, `customer_id` INT NOT NULL, `author` VARCHAR(32) NOT NULL DEFAULT '', `stars` TINYINT NOT NULL DEFAULT 5, `comment` VARCHAR(128) NOT NULL DEFAULT '', `created` INT NOT NULL DEFAULT 0, PRIMARY KEY (`id`), KEY `idx_driver` (`driver_id`, `id`))");
	return 1;
}

stock PhoneUberLoadDriver(custid, driverid)
{
	if(driverid == INVALID_PLAYER_ID || AccountData[driverid][pID] <= 0) return 0;

	new dacc = AccountData[driverid][pID], dname[MAX_PLAYER_NAME + 1], query[320];
	format(dname, sizeof(dname), "%s", AccountData[driverid][pName]);

	mysql_format(g_SQL, query, sizeof(query), "SELECT IFNULL(ROUND(AVG(`stars`)*10),0) AS `avg10`, COUNT(*) AS `total` FROM `uber_reviews` WHERE `driver_id`=%d", dacc);
	mysql_tquery(g_SQL, query, "OnUberDriverStats", "iis", custid, dacc, dname);

	mysql_format(g_SQL, query, sizeof(query), "SELECT `author`, `stars`, `comment` FROM `uber_reviews` WHERE `driver_id`=%d ORDER BY `id` DESC LIMIT %d", dacc, PHONE_UBER_REVIEW_MAX);
	mysql_tquery(g_SQL, query, "OnUberReviewsLoaded", "ii", custid, dacc);
	return 1;
}

public OnUberDriverStats(custid, dacc, dname[])
{
	#pragma unused dacc
	if(!IsPlayerConnected(custid) || !PhoneCefReady[custid]) return 1;

	new avg10 = 0, total = 0;
	if(cache_num_rows() > 0)
	{
		cache_get_value_name_int(0, "avg10", avg10);
		cache_get_value_name_int(0, "total", total);
	}

	new nameStr[PHONE_TEXT_MAX], nameCells[PHONE_TEXT_CELLS], vehStr[PHONE_TEXT_MAX], vehCells[PHONE_TEXT_CELLS];
	format(nameStr, sizeof(nameStr), "%s", dname);
	PhoneStripColours(nameStr);
	PhonePackText(nameStr, nameCells);
	format(vehStr, sizeof(vehStr), "Mobil Uber");
	PhonePackText(vehStr, vehCells);

	CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:uberDriver",
		PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(vehCells), PHONE_ARG_INT(avg10), PHONE_ARG_INT(total));
	return 1;
}

public OnUberReviewsLoaded(custid, dacc)
{
	#pragma unused dacc
	if(!IsPlayerConnected(custid) || !PhoneCefReady[custid]) return 1;

	new rows = cache_num_rows();
	CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:uberRevClear");

	for(new i = 0; i < rows; i++)
	{
		new author[MAX_PLAYER_NAME + 1], comment[PHONE_UBER_COMMENT_MAX + 1], stars = 0;
		new authStr[PHONE_TEXT_MAX], authCells[PHONE_TEXT_CELLS];
		cache_get_value_name(i, "author", author);
		cache_get_value_name_int(i, "stars", stars);
		cache_get_value_name(i, "comment", comment);

		format(authStr, sizeof(authStr), "%s", author);
		PhoneStripColours(authStr);
		PhonePackText(authStr, authCells);
		CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:uberRev",
			PHONE_ARG_INT(i), PHONE_ARG_INT(stars), PHONE_EMIT_TEXT(authCells));

		new len = strlen(comment), off = 0, p = 0;
		while(off < len && p < PHONE_UBER_REVIEW_PARTS)
		{
			new part[PHONE_TEXT_MAX], cells[PHONE_TEXT_CELLS];
			strmid(part, comment, off, off + PHONE_UBER_PART_LEN);
			PhonePackText(part, cells);
			CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:uberRevText",
				PHONE_ARG_INT(i), PHONE_ARG_INT(p), PHONE_EMIT_TEXT(cells));
			off += PHONE_UBER_PART_LEN;
			p++;
		}
	}
	CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:uberRevCommit");
	return 1;
}

stock PhoneUberAskRate(custid)
{
	if(RateDriverAcc[custid] <= 0) return 0;

	new nameStr[PHONE_TEXT_MAX], nameCells[PHONE_TEXT_CELLS];
	format(nameStr, sizeof(nameStr), "%s", RateDriverName[custid]);
	PhoneStripColours(nameStr);
	PhonePackText(nameStr, nameCells);
	CEF_EmitEvent(custid, PHONE_CEF_BROWSER, "phone:rateAsk", PHONE_EMIT_TEXT(nameCells));
	return 1;
}

stock PhoneUberRateClear(playerid)
{
	RateDriverAcc[playerid] = 0;
	RateDriverName[playerid][0] = EOS;
	for(new p = 0; p < PHONE_UBER_REVIEW_PARTS; p++) RateBuf[playerid][p][0] = EOS;
	return 1;
}

stock PhoneUberSubmitRate(playerid, stars)
{
	if(RateDriverAcc[playerid] <= 0) return PhoneNotify(playerid, "Tidak ada perjalanan yang perlu diberi rating.");
	if(stars < 1 || stars > 5) return PhoneNotify(playerid, "Pilih bintang 1 sampai 5.");

	new comment[PHONE_UBER_COMMENT_MAX + 1];
	comment[0] = EOS;
	for(new p = 0; p < PHONE_UBER_REVIEW_PARTS; p++) strcat(comment, RateBuf[playerid][p], sizeof(comment));
	for(new i = 0; comment[i] != EOS; i++)
	{
		if(comment[i] == '{' || comment[i] == '}' || comment[i] == '%') comment[i] = ' ';
	}

	new query[400];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `uber_reviews` SET `driver_id`=%d, `customer_id`=%d, `author`='%e', `stars`=%d, `comment`='%e', `created`=%d",
		RateDriverAcc[playerid], AccountData[playerid][pID], AccountData[playerid][pName], stars, comment, gettime());
	mysql_tquery(g_SQL, query, "", "");

	PhoneUberRateClear(playerid);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:rateDone");
	return PhoneNotify(playerid, "Terima kasih, rating Anda sudah tersimpan.");
}

public OnPhoneRatePart(playerid, browserid, idx, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;
	if(idx < 0 || idx >= PHONE_UBER_REVIEW_PARTS) return 1;

	if(idx == 0)
	{
		for(new p = 0; p < PHONE_UBER_REVIEW_PARTS; p++) RateBuf[playerid][p][0] = EOS;
	}
	PhoneTextFromCells(RateBuf[playerid][idx], PHONE_TEXT_MAX, t0, t1, t2, t3, t4, t5, t6, t7);
	return 1;
}

public OnPhoneRateSubmit(playerid, browserid, stars)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;
	PhoneUberSubmitRate(playerid, stars);
	return 1;
}

public OnPhoneRateSkip(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;
	PhoneUberRateClear(playerid);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:rateDone");
	return 1;
}

stock PhoneAdTextClean(text[])
{
	for(new i = 0; text[i] != EOS; i++)
	{
		if(text[i] == '{' || text[i] == '}' || text[i] == '%') text[i] = ' ';
	}
	return 1;
}

stock PhoneAdSubmit(playerid)
{
	new text[PHONE_ADVERT_PARTS * PHONE_ADVERT_PART_LEN + 1];
	text[0] = EOS;
	for(new p = 0; p < PHONE_ADVERT_PARTS; p++)
	{
		strcat(text, PhoneAdParts[playerid][p], sizeof(text));
		PhoneAdParts[playerid][p][0] = EOS;
	}
	PhoneAdTextClean(text);

	new bool:hasText = false;
	for(new i = 0; text[i] != EOS; i++)
	{
		if(text[i] != ' ') { hasText = true; break; }
	}
	if(!hasText) return PhoneNotify(playerid, "Tulis iklan terlebih dahulu.");

	if(AccountData[playerid][pAdvertDelay] > gettime())
		return PhoneNotify(playerid, "Anda belum bisa memasang iklan lagi.");
	if(GM[g_TotalAdverts] >= MAX_ADVERTISEMENT)
		return PhoneNotify(playerid, "Antrean iklan sedang penuh, coba lagi nanti.");

	new slot = GM[g_TotalAdverts];
	AdvertisementEnum[slot][adActive] = true;
	AdvertisementEnum[slot][adSubmitted] = true;
	strcopy(AdvertisementEnum[slot][adNumb], PlayerPhoneData[playerid][phoneNumber], 13);
	strcopy(AdvertisementEnum[slot][adIssuer], AccountData[playerid][pName], MAX_PLAYER_NAME + 1);
	strcopy(AdvertisementEnum[slot][adDetail], text, 144);
	GM[g_TotalAdverts]++;

	foreach(new d : Player) if(AccountData[d][pSpawned] && ToggleInfo[d][TogAdv])
	{
		NotifCam_Push(d, NOTIFCAM_APP_YELLOW, AdvertisementEnum[slot][adIssuer], AdvertisementEnum[slot][adDetail]);
	}

	AccountData[playerid][pAdvertDelay] = gettime() + PHONE_ADVERT_DELAY;

	PhoneSyncAds(playerid);
	return PhoneNotify(playerid, "Iklan Anda masuk antrean dan akan ditayangkan.");
}

stock PhoneSyncAds(playerid)
{
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:adClear");

	for(new s = 0; s < MAX_ADVERTISEMENT; s++)
	{
		if(!AdvertisementEnum[s][adActive]) continue;

		new issuerStr[PHONE_TEXT_MAX], numStr[PHONE_TEXT_MAX];
		new issuerCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];
		format(issuerStr, sizeof(issuerStr), "%s", AdvertisementEnum[s][adIssuer]);
		format(numStr, sizeof(numStr), "%s", AdvertisementEnum[s][adNumb]);
		PhoneStripColours(issuerStr);
		PhoneStripColours(numStr);
		PhonePackText(issuerStr, issuerCells);
		PhonePackText(numStr, numCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:adItem",
			PHONE_ARG_INT(s), PHONE_EMIT_TEXT(issuerCells), PHONE_EMIT_TEXT(numCells));

		for(new p = 0; p < PHONE_ADVERT_PARTS; p++)
		{
			new off = p * PHONE_ADVERT_PART_LEN;
			if(off >= strlen(AdvertisementEnum[s][adDetail])) break;

			new part[PHONE_TEXT_MAX], cells[PHONE_TEXT_CELLS];
			strmid(part, AdvertisementEnum[s][adDetail], off, off + PHONE_ADVERT_PART_LEN);
			PhonePackText(part, cells);
			CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:adLine",
				PHONE_ARG_INT(s), PHONE_ARG_INT(p), PHONE_EMIT_TEXT(cells));
		}
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:adCommit");

	new left = AccountData[playerid][pAdvertDelay] - gettime();
	if(left < 0) left = 0;
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:adCooldown", PHONE_ARG_INT(left));
	return 1;
}

public OnPhoneAdPart(playerid, browserid, idx, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;
	if(idx < 0 || idx >= PHONE_ADVERT_PARTS) return 1;

	if(idx == 0)
	{
		for(new p = 0; p < PHONE_ADVERT_PARTS; p++) PhoneAdParts[playerid][p][0] = EOS;
	}
	PhoneTextFromCells(PhoneAdParts[playerid][idx], PHONE_TEXT_MAX, t0, t1, t2, t3, t4, t5, t6, t7);
	return 1;
}

public OnPhoneAdSubmit(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneAdSubmit(playerid);
	return 1;
}

public OnPhoneAdSync(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneSyncAds(playerid);
	return 1;
}

stock PhoneSyncNearby(playerid)
{
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:nearbyClear");

	foreach(new i : Player)
	{
		if(i == playerid || !IsPlayerConnected(i)) continue;
		if(!PlayerHasItem(i, "Smartphone")) continue;
		if(!IsPlayerNearPlayer(playerid, i, PHONE_AIRDROP_RANGE)) continue;

		new nameCells[PHONE_TEXT_CELLS];
		PhonePackText(AccountData[i][pName], nameCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:nearbyAdd", PHONE_ARG_INT(i), PHONE_EMIT_TEXT(nameCells));
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:nearbyCommit");
	return 1;
}

stock PhoneSendCallState(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;

	new callState = PhoneState[playerid], partner = PhonePartner[playerid];
	new elapsed = 0, otherNumber[64], otherName[32];

	if(callState == 0 || partner == INVALID_PLAYER_ID || !IsPlayerConnected(partner))
		callState = 0;
	else
	{
		format(otherNumber, sizeof(otherNumber), "%s", PhoneIsCaller[playerid] ? PhoneCallTo[playerid] : PhoneCallFrom[partner]);
		PhoneNameForNumber(playerid, otherNumber, otherName, sizeof(otherName));
		if(callState == 3) elapsed = gettime() - PhoneAnsweredAt[playerid];
	}

	new nameCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];
	PhonePackText(otherName, nameCells);
	PhonePackText(otherNumber, numCells);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:callState",
		PHONE_ARG_INT(callState), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(numCells), PHONE_ARG_INT(elapsed));
	return 1;
}

new YtApiKey[64];
new bool:YtApiKeyLoaded = false;

stock PhoneLoadYtKey()
{
	YtApiKeyLoaded = true;
	YtApiKey[0] = EOS;

	new File:f = fopen("yt_api_key.txt", io_read);
	if(!f) return 0;

	new line[96];
	if(fread(f, line) > 0)
	{
		new len = strlen(line);
		while(len > 0 && (line[len - 1] == '\r' || line[len - 1] == '\n' || line[len - 1] == ' '))
			line[--len] = EOS;

		for(new i = 0; i < sizeof(YtApiKey) - 1 && line[i] != EOS; i++)
			YtApiKey[i] = line[i];
		YtApiKey[len < sizeof(YtApiKey) - 1 ? len : sizeof(YtApiKey) - 1] = EOS;
	}
	fclose(f);
	return 1;
}

stock PhoneSendYtKey(playerid)
{
	if(!YtApiKeyLoaded) PhoneLoadYtKey();

	new partA[PHONE_TEXT_MAX], partB[PHONE_TEXT_MAX], len = strlen(YtApiKey);
	for(new i = 0; i < PHONE_TEXT_MAX - 1; i++)
	{
		partA[i] = (i < len) ? YtApiKey[i] : EOS;
		partB[i] = (32 + i < len) ? YtApiKey[32 + i] : EOS;
	}
	partA[PHONE_TEXT_MAX - 1] = EOS;
	partB[PHONE_TEXT_MAX - 1] = EOS;

	new cellsA[PHONE_TEXT_CELLS], cellsB[PHONE_TEXT_CELLS];
	PhonePackText(partA, cellsA);
	PhonePackText(partB, cellsB);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:ytKeyA", PHONE_EMIT_TEXT(cellsA));
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:ytKeyB", PHONE_EMIT_TEXT(cellsB));
	return 1;
}

stock PhoneSyncAll(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;

	PhoneSyncIdentity(playerid);
	PhoneSyncBank(playerid);
	PhoneSyncTime(playerid);
	PhoneSyncContacts(playerid);
	PhoneSyncJobs(playerid);
	PhoneSyncVehicles(playerid);
	PhoneSyncUber(playerid);
	PhoneSyncAds(playerid);
	PhoneSendCallState(playerid);
	PhoneSendYtKey(playerid);
	return 1;
}


stock PhoneEmitHistory(playerid, me, const other[], const body[], stamp)
{
	new nameStr[32], numCells[PHONE_TEXT_CELLS], nameCells[PHONE_TEXT_CELLS], bodyCells[PHONE_TEXT_CELLS];

	PhoneNameForNumber(playerid, other, nameStr, sizeof(nameStr));
	PhonePackText(other, numCells);
	PhonePackText(nameStr, nameCells);
	PhonePackText(body, bodyCells);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:historyAdd",
		PHONE_ARG_INT(me), PHONE_EMIT_TEXT(numCells), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(bodyCells), PHONE_ARG_INT(stamp));
	return 1;
}

stock PhoneLoadHistory(playerid)
{
	new query[384], number[64];

	format(number, sizeof(number), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(number)) return 0;

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT `TextFrom`, `TextTo`, `Message`, `Time` FROM `messages` WHERE `TextFrom`='%e' OR `TextTo`='%e' ORDER BY `Time` DESC LIMIT %d",
		number, number, PHONE_HISTORY_LIMIT);
	mysql_tquery(g_SQL, query, "OnPhoneHistoryLoaded", "i", playerid);
	return 1;
}

public OnPhoneHistoryLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new mine[64], rows = cache_num_rows();
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:historyClear");

	for(new i = rows - 1; i >= 0; i--)
	{
		new from[64], to[64], body[128], stamp, other[64];

		cache_get_value_name(i, "TextFrom", from);
		cache_get_value_name(i, "TextTo", to);
		cache_get_value_name(i, "Message", body);
		cache_get_value_name_int(i, "Time", stamp);

		new bool:isMine = !strcmp(from, mine, false);
		format(other, sizeof(other), "%s", isMine ? to : from);

		PhoneEmitHistory(playerid, isMine, other, body, stamp);
	}
	PhoneWaLoadMeta(playerid);
	return 1;
}

public OnPhoneWaChatDelete(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new peer[64], mine[64], query[320];
	PhoneTextFromCells(peer, sizeof(peer), t0, t1, t2, t3, t4, t5, t6, t7);
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(mine) || !strlen(peer)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_chat_hidden` (`owner`, `peer`, `hidden_at`) VALUES ('%e', '%e', %d) ON DUPLICATE KEY UPDATE `hidden_at`=VALUES(`hidden_at`)", mine, peer, gettime());
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

stock PhoneWaLoadMeta(playerid)
{
	new mine[64], query[320];
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(mine)) return 0;

	mysql_format(g_SQL, query, sizeof(query), "SELECT `peer`, `hidden_at` FROM `wa_chat_hidden` WHERE `owner`='%e'", mine);
	mysql_tquery(g_SQL, query, "OnPhoneWaHiddenLoaded", "i", playerid);
	mysql_format(g_SQL, query, sizeof(query), "SELECT `peer`, `delivered_upto`, `read_upto` FROM `wa_chat_state` WHERE `owner`='%e'", mine);
	mysql_tquery(g_SQL, query, "OnPhoneWaStateLoaded", "i", playerid);
	mysql_format(g_SQL, query, sizeof(query), "SELECT `peer`, `cnt` FROM `wa_unread` WHERE `owner`='%e' AND `cnt` > 0", mine);
	mysql_tquery(g_SQL, query, "OnPhoneWaUnreadLoaded", "i", playerid);
	return 1;
}

public OnPhoneWaHiddenLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new peer[64], hiddenAt = 0, peerStr[PHONE_TEXT_MAX], peerCells[PHONE_TEXT_CELLS];
		cache_get_value_name(i, "peer", peer);
		cache_get_value_name_int(i, "hidden_at", hiddenAt);
		format(peerStr, sizeof(peerStr), "%s", peer);
		PhonePackText(peerStr, peerCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waHidden", PHONE_EMIT_TEXT(peerCells), PHONE_ARG_INT(hiddenAt));
	}
	return 1;
}

public OnPhoneWaUnreadLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new peer[64], cnt = 0, peerStr[PHONE_TEXT_MAX], peerCells[PHONE_TEXT_CELLS];
		cache_get_value_name(i, "peer", peer);
		cache_get_value_name_int(i, "cnt", cnt);
		format(peerStr, sizeof(peerStr), "%s", peer);
		PhonePackText(peerStr, peerCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waUnread", PHONE_EMIT_TEXT(peerCells), PHONE_ARG_INT(cnt));
	}
	return 1;
}

public OnPhoneWaStateLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new peer[64], du = 0, ru = 0, peerStr[PHONE_TEXT_MAX], peerCells[PHONE_TEXT_CELLS];
		cache_get_value_name(i, "peer", peer);
		cache_get_value_name_int(i, "delivered_upto", du);
		cache_get_value_name_int(i, "read_upto", ru);
		format(peerStr, sizeof(peerStr), "%s", peer);
		PhonePackText(peerStr, peerCells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waState", PHONE_EMIT_TEXT(peerCells), PHONE_ARG_INT(du), PHONE_ARG_INT(ru));
	}
	return 1;
}


stock PhoneWaSetState(const owner[], const peer[], upto, readv)
{
	new query[384];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_chat_state` (`owner`, `peer`, `delivered_upto`, `read_upto`) VALUES ('%e', '%e', %d, %d) ON DUPLICATE KEY UPDATE `delivered_upto`=GREATEST(`delivered_upto`, VALUES(`delivered_upto`)), `read_upto`=GREATEST(`read_upto`, VALUES(`read_upto`))", owner, peer, upto, readv);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

stock PhoneWaTickTo(playerid, const number[], lvl)
{
	new numStr[PHONE_TEXT_MAX], numCells[PHONE_TEXT_CELLS];
	format(numStr, sizeof(numStr), "%s", number);
	PhonePackText(numStr, numCells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:waTick", PHONE_EMIT_TEXT(numCells), PHONE_ARG_INT(lvl));
	return 1;
}

stock PhoneWaBumpUnread(const owner[], const peer[])
{
	new wtarget = GetNumberOwner(owner);
	if(wtarget != INVALID_PLAYER_ID && IsPlayerConnected(wtarget))
	{
		new wname[32];
		PhoneNameForNumber(wtarget, peer, wname, sizeof(wname));
		NotifCam_Push(wtarget, NOTIFCAM_APP_WHATSAPP, wname, "Pesan baru");
	}

	new query[256];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_unread` (`owner`, `peer`, `cnt`) VALUES ('%e', '%e', 1) ON DUPLICATE KEY UPDATE `cnt`=`cnt`+1", owner, peer);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

public OnPhoneWaRead(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new peer[64], mine[64];
	PhoneTextFromCells(peer, sizeof(peer), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneDigitsOnly(peer);
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(mine) || !strlen(peer)) return 1;

	new now = gettime();
	PhoneWaSetState(peer, mine, now, now);

	new clearQ[160];
	mysql_format(g_SQL, clearQ, sizeof(clearQ), "UPDATE `wa_unread` SET `cnt`=0 WHERE `owner`='%e' AND `peer`='%e'", mine, peer);
	mysql_tquery(g_SQL, clearQ, "", "");

	new partner = GetNumberOwner(peer);
	if(partner != INVALID_PLAYER_ID && IsPlayerConnected(partner) && PhoneCefReady[partner])
		PhoneWaTickTo(partner, mine, 3);
	return 1;
}

public OnWaSendersNotify(playerid, const mine[])
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows();
	for(new i = 0; i < rows; i++)
	{
		new owner[64];
		cache_get_value_name(i, "owner", owner);
		new sender = GetNumberOwner(owner);
		if(sender == INVALID_PLAYER_ID || !IsPlayerConnected(sender) || !PhoneCefReady[sender]) continue;
		PhoneWaTickTo(sender, mine, 2);
	}
	return 1;
}

stock PhonePresenceOnline(playerid)
{
	new mine[64], query[320];
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(mine)) return 0;

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_presence` (`number`, `last_seen`) VALUES ('%e', %d) ON DUPLICATE KEY UPDATE `last_seen`=VALUES(`last_seen`)", mine, gettime());
	mysql_tquery(g_SQL, query, "", "");
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `wa_chat_state` SET `delivered_upto`=GREATEST(`delivered_upto`, %d) WHERE `peer`='%e'", gettime(), mine);
	mysql_tquery(g_SQL, query, "", "");
	mysql_format(g_SQL, query, sizeof(query), "SELECT `owner` FROM `wa_chat_state` WHERE `peer`='%e'", mine);
	mysql_tquery(g_SQL, query, "OnWaSendersNotify", "is", playerid, mine);

	PhonePresenceBroadcast(mine);
	return 1;
}

stock PhonePresenceOffline(playerid)
{
	new mine[64], query[256];
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(mine)) return 0;

	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `wa_presence` (`number`, `last_seen`) VALUES ('%e', %d) ON DUPLICATE KEY UPDATE `last_seen`=VALUES(`last_seen`)", mine, gettime());
	mysql_tquery(g_SQL, query, "OnPresenceSaved", "s", mine);
	return 1;
}

public OnPresenceSaved(const mine[])
{
	PhonePresenceBroadcast(mine);
	return 1;
}

stock PhonePresenceSend(viewerid, const number[], online, const seen[])
{
	new numStr[PHONE_TEXT_MAX], numCells[PHONE_TEXT_CELLS], seenStr[PHONE_TEXT_MAX], seenCells[PHONE_TEXT_CELLS];
	format(numStr, sizeof(numStr), "%s", number);
	PhonePackText(numStr, numCells);
	format(seenStr, sizeof(seenStr), "%s", seen);
	PhonePackText(seenStr, seenCells);
	CEF_EmitEvent(viewerid, PHONE_CEF_BROWSER, "phone:presence", PHONE_EMIT_TEXT(numCells), PHONE_ARG_INT(online), PHONE_EMIT_TEXT(seenCells));
	return 1;
}

stock PhonePresenceEmit(viewerid, const number[])
{
	new target = GetNumberOwner(number);
	if(target != INVALID_PLAYER_ID && IsPlayerConnected(target) && PhoneCefReady[target] && !AccountData[target][phoneAirplaneMode])
	{
		PhonePresenceSend(viewerid, number, 1, "");
		return 1;
	}

	new query[640];
	mysql_format(g_SQL, query, sizeof(query), "SELECT COALESCE((SELECT `last_seen` FROM `wa_presence` WHERE `number`='%e' LIMIT 1), (SELECT MAX(`Time`) FROM `messages` WHERE `TextFrom`='%e')) AS `ts`", number, number);
	mysql_tquery(g_SQL, query, "OnPresenceSeen", "is", viewerid, number);
	return 1;
}

public OnPresenceSeen(viewerid, const number[])
{
	if(!IsPlayerConnected(viewerid) || !PhoneCefReady[viewerid]) return 1;

	new seen[32] = "", ts = 0;
	if(cache_num_rows() > 0) cache_get_value_name_int(0, "ts", ts);
	if(ts > 0) format(seen, sizeof(seen), "%d", ts);
	PhonePresenceSend(viewerid, number, 0, seen);
	return 1;
}

stock PhonePresenceBroadcast(const number[])
{
	foreach(new p : Player)
	{
		if(!IsPlayerConnected(p) || !PhoneCefReady[p]) continue;
		for(new i = 0; i < MAX_CONTACTS; i++)
		{
			if(!ContactData[p][i][contactExists]) continue;
			if(strcmp(ContactData[p][i][contactNumber], number, false)) continue;
			PhonePresenceEmit(p, number);
			break;
		}
	}
	return 1;
}

stock PhoneLoadBankHistory(playerid)
{
	new query[512];

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT t.`senderCharID`, t.`receiverCharID`, t.`amount`, t.`createdAt`, s.`Char_Name` AS sName, r.`Char_Name` AS rName  FROM `bank_transfers` t  JOIN `player_characters` s ON s.`pID`=t.`senderCharID`  JOIN `player_characters` r ON r.`pID`=t.`receiverCharID`  WHERE t.`senderCharID`=%d OR t.`receiverCharID`=%d ORDER BY t.`createdAt` DESC LIMIT 50",
		AccountData[playerid][pID], AccountData[playerid][pID]);
	mysql_tquery(g_SQL, query, "OnPhoneBankHistoryLoaded", "i", playerid);
	return 1;
}

public OnPhoneBankHistoryLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new rows = cache_num_rows(), mineId = AccountData[playerid][pID];

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:bankHistoryClear");

	for(new i = rows - 1; i >= 0; i--)
	{
		new senderId, amount, stamp, name[32], nameCells[PHONE_TEXT_CELLS], dir;

		cache_get_value_name_int(i, "senderCharID", senderId);
		cache_get_value_name_int(i, "amount", amount);
		cache_get_value_name_int(i, "createdAt", stamp);

		dir = (senderId == mineId) ? 0 : 1;
		cache_get_value_name(i, (dir == 0) ? "rName" : "sName", name);
		PhonePackText(name, nameCells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:bankHistoryAdd",
			PHONE_ARG_INT(dir), PHONE_EMIT_TEXT(nameCells), PHONE_ARG_INT(amount), PHONE_ARG_INT(stamp));
	}
	return 1;
}

stock PhoneLoadCallLog(playerid)
{
	new query[384], number[64];

	format(number, sizeof(number), "%s", PlayerPhoneData[playerid][phoneNumber]);
	if(!strlen(number)) return 0;

	mysql_format(g_SQL, query, sizeof(query),
		"SELECT `callerNumber`, `calleeNumber`, `status`, `startedAt`, `durationSec` FROM `phone_call_logs` WHERE `callerNumber`='%e' OR `calleeNumber`='%e' ORDER BY `startedAt` DESC LIMIT %d",
		number, number, PHONE_LOG_LIMIT);
	mysql_tquery(g_SQL, query, "OnPhoneCallLogLoaded", "i", playerid);
	return 1;
}

public OnPhoneCallLogLoaded(playerid)
{
	if(!IsPlayerConnected(playerid) || !PhoneCefReady[playerid]) return 1;

	new mine[64], rows = cache_num_rows();
	format(mine, sizeof(mine), "%s", PlayerPhoneData[playerid][phoneNumber]);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:callLogClear");

	for(new i = 0; i < rows; i++)
	{
		new caller[64], callee[64], status[16], stamp, dur, other[64], type, nameStr[32], nameCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];

		cache_get_value_name(i, "callerNumber", caller);
		cache_get_value_name(i, "calleeNumber", callee);
		cache_get_value_name(i, "status", status);
		cache_get_value_name_int(i, "startedAt", stamp);
		cache_get_value_name_int(i, "durationSec", dur);

		new bool:isOut = !strcmp(caller, mine, false);
		format(other, sizeof(other), "%s", isOut ? callee : caller);

		if(isOut) type = 0;
		else if(!strcmp(status, "answered", false)) type = 1;
		else type = 2;

		PhoneNameForNumber(playerid, other, nameStr, sizeof(nameStr));
		PhonePackText(nameStr, nameCells);
		PhonePackText(other, numCells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:callLogAdd",
			PHONE_ARG_INT(type), PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(numCells), PHONE_ARG_INT(stamp), PHONE_ARG_INT(dur));
	}
	return 1;
}

stock PhoneLogCall(caller, callee, const logStatus[])
{
	#pragma unused callee
	new query[384], duration = 0;

	if(!strcmp(logStatus, "answered", false) && PhoneAnsweredAt[caller] > 0)
		duration = gettime() - PhoneAnsweredAt[caller];

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `phone_call_logs` (`callerNumber`, `calleeNumber`, `status`, `startedAt`, `durationSec`) VALUES ('%e', '%e', '%e', %d, %d)",
		PhoneCallFrom[caller], PhoneCallTo[caller], logStatus, PhoneCallStarted[caller], duration);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}


stock PhoneSetAnimCall(playerid, bool:on)
{
	if(on)
	{
		ApplyAnimation(playerid, "ped", "phone_talk", 3.1, false, true, false, true, 1, SYNC_ALL);
		RemovePlayerAttachedObject(playerid, 9);
		SetPlayerAttachedObject(playerid, 9, 18870, 6, 0.099000, 0.009999, 0.000000, 78.200027, 179.000061, -1.500000, 1.000000, 1.000000, 1.000000);
	}
	else
	{
		RemovePlayerAttachedObject(playerid, 9);
		if(!IsPlayerInAnyVehicle(playerid)) ClearAnimations(playerid, SYNC_ALL);
	}
	return 1;
}

stock PhoneShowForCall(playerid)
{
	if(PhoneCefOpen[playerid]) return 1;

	PhoneCefOpen[playerid] = true;
	NotifCamSetPhoneOpen(playerid, true);
	AccountData[playerid][pOpenPhone] = 1;
	HideRadialUI(playerid);

	PhoneSyncAll(playerid);
	CEF_SetBrowserVisible(playerid, PHONE_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, PHONE_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:show");
	return 1;
}

stock PhoneDial(playerid, const rawnum[])
{
	if(PhoneState[playerid] != 0) return PhoneNotify(playerid, "Anda sedang dalam panggilan!");

	new digits[PHONE_TEXT_MAX];
	format(digits, sizeof(digits), "%s", rawnum);
	PhoneDigitsOnly(digits);

	if(strlen(digits) < 3) return PhoneNotify(playerid, "Masukkan nomor telepon!");
	if(!strcmp(PlayerPhoneData[playerid][phoneNumber], digits, false)) return PhoneNotify(playerid, "Tidak dapat menghubungi diri sendiri!");

	new target = GetNumberOwner(digits);
	if(target == INVALID_PLAYER_ID || !PhoneCefReady[target] || !IsPlayerConnected(target))
		return PhoneNotify(playerid, "Mohon maaf nomor tersebut sedang tidak aktif!");
	if(AccountData[target][phoneAirplaneMode]) return PhoneNotify(playerid, "Nomor tidak aktif...");
	if(PhoneState[target] != 0) return PhoneNotify(playerid, "Panggilan sedang sibuk...");

	PhoneState[playerid] = 1;
	PhonePartner[playerid] = target;
	PhoneIsCaller[playerid] = true;
	PhoneCallStarted[playerid] = gettime();
	PhoneAnsweredAt[playerid] = 0;
	format(PhoneCallFrom[playerid], 24, "%s", PlayerPhoneData[playerid][phoneNumber]);
	format(PhoneCallTo[playerid], 24, "%s", PlayerPhoneData[target][phoneNumber]);

	PhoneState[target] = 2;
	PhonePartner[target] = playerid;
	PhoneIsCaller[target] = false;

	PhoneSetAnimCall(playerid, true);

	PhoneShowForCall(target);
	PlayAudioStreamForPlayer(target, AccountData[target][phoneCallRingtone], 0.0, 0.0, 0.0, 30.0, false);
	PhoneSendCallState(target);

	PhoneRingTimer[playerid] = SetTimerEx("OnPhoneRingTimeout", PHONE_RING_SECONDS * 1000, false, "ii", playerid, target);
	PhoneSendCallState(playerid);
	return 1;
}

stock PhoneAnswer(playerid)
{
	if(PhoneState[playerid] != 2) return 0;

	new caller = PhonePartner[playerid];
	if(caller == INVALID_PLAYER_ID || !IsPlayerConnected(caller) || PhoneState[caller] != 1)
	{
		PhoneTerminate(playerid, "", "", "");
		return 0;
	}

	if(PhoneRingTimer[caller]) { KillTimer(PhoneRingTimer[caller]); PhoneRingTimer[caller] = 0; }
	StopAudioStreamForPlayer(playerid);

	PhoneAnsweredAt[caller] = gettime();
	PhoneAnsweredAt[playerid] = PhoneAnsweredAt[caller];
	PhoneState[caller] = 3;
	PhoneState[playerid] = 3;

	PhoneSetAnimCall(caller, true);
	PhoneSetAnimCall(playerid, true);
	PhoneSendCallState(caller);
	PhoneSendCallState(playerid);
	return 1;
}

stock PhoneTerminate(playerid, const logStatus[], const notePlayer[], const notePartner[])
{
	if(PhoneState[playerid] == 0) return 0;

	new partner = PhonePartner[playerid];
	new caller = PhoneIsCaller[playerid] ? playerid : partner;

	if(logStatus[0] && partner != INVALID_PLAYER_ID && caller != INVALID_PLAYER_ID)
		PhoneLogCall(caller, (caller == playerid) ? partner : playerid, logStatus);

	if(caller != INVALID_PLAYER_ID && PhoneRingTimer[caller])
	{
		KillTimer(PhoneRingTimer[caller]);
		PhoneRingTimer[caller] = 0;
	}

	new members[2];
	members[0] = playerid;
	members[1] = partner;

	for(new k = 0; k < 2; k++)
	{
		new p = members[k];
		if(p == INVALID_PLAYER_ID) continue;

		PhoneState[p] = 0;
		PhonePartner[p] = INVALID_PLAYER_ID;
		PhoneIsCaller[p] = false;
		PhoneAnsweredAt[p] = 0;
		PhoneCallStarted[p] = 0;

		if(IsPlayerConnected(p))
		{
			StopAudioStreamForPlayer(p);
			PhoneSetAnimCall(p, false);
			PhoneSendCallState(p);
		}
	}

	if(notePlayer[0] && IsPlayerConnected(playerid)) PhoneNotify(playerid, notePlayer);
	if(notePartner[0] && partner != INVALID_PLAYER_ID && IsPlayerConnected(partner)) PhoneNotify(partner, notePartner);
	return 1;
}

stock PhoneEndByPlayer(playerid)
{
	if(PhoneState[playerid] == 0) return 0;
	if(PhoneState[playerid] == 3) return PhoneTerminate(playerid, "answered", "", "");
	if(PhoneIsCaller[playerid]) return PhoneTerminate(playerid, "cancelled", "", "Panggilan dibatalkan");
	return PhoneTerminate(playerid, "declined", "", "Panggilan ditolak");
}

stock CutCallingLine(playerid)
{
	return PhoneEndByPlayer(playerid);
}

public OnPhoneRingTimeout(callerid, calleeid)
{
	PhoneRingTimer[callerid] = 0;

	if(PhoneState[callerid] != 1 || PhonePartner[callerid] != calleeid || PhoneState[calleeid] != 2) return 1;

	PhoneTerminate(callerid, "missed", "Panggilan tidak dijawab", "Panggilan tidak terjawab");
	return 1;
}


stock PhoneSaveContact(playerid, const name[], const rawnum[])
{
	new digits[PHONE_TEXT_MAX], cname[32];

	format(digits, sizeof(digits), "%s", rawnum);
	PhoneDigitsOnly(digits);
	format(cname, sizeof(cname), "%s", name);

	if(!strlen(cname)) return PhoneNotify(playerid, "Nama kontak tidak boleh kosong!");
	if(strlen(digits) < 3) return PhoneNotify(playerid, "Nomor telepon tidak valid!");
	if(!strcmp(PlayerPhoneData[playerid][phoneNumber], digits, false)) return PhoneNotify(playerid, "Tidak dapat menyimpan nomor sendiri!");
	if(IsContactHas(playerid, digits)) return PhoneNotify(playerid, "Nomor ini sudah terdaftar pada kontak!");

	if(CreateContact(playerid, digits, cname) == -1) return PhoneNotify(playerid, "Kontak kamu sudah terlalu penuh.");

	PhoneSyncContacts(playerid);
	return 1;
}

stock PhoneDeleteContact(playerid, const name[])
{
	for(new i = 0; i < MAX_CONTACTS; i++)
	{
		if(!ContactData[playerid][i][contactExists]) continue;
		if(strcmp(ContactData[playerid][i][contactName], name, false)) continue;

		if(ContactData[playerid][i][contactID] > 0)
		{
			new query[128];
			mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `contacts` WHERE `contactID`=%d", ContactData[playerid][i][contactID]);
			mysql_tquery(g_SQL, query, "", "");
		}

		ContactData[playerid][i][contactExists] = false;
		PhoneSyncContacts(playerid);
		return 1;
	}
	return 0;
}

stock PhoneAirdropTo(playerid, targetid)
{
	if(targetid == playerid || targetid < 0 || targetid >= MAX_PLAYERS || !IsPlayerConnected(targetid))
		return PhoneNotify(playerid, "Perangkat tidak ditemukan.");
	if(!PlayerHasItem(targetid, "Smartphone")) return PhoneNotify(playerid, "Perangkat tidak ditemukan.");
	if(!IsPlayerNearPlayer(playerid, targetid, PHONE_AIRDROP_RANGE)) return PhoneNotify(playerid, "Perangkat terlalu jauh.");
	if(!AccountData[playerid][pShareContact]) return PhoneNotify(playerid, "Nyalakan AirDrop terlebih dahulu.");
	if(!AccountData[targetid][pShareContact]) return PhoneNotify(playerid, "Pemain tersebut mematikan AirDrop.");

	SetPVarInt(targetid, "ShareFromID", playerid);

	new shstr[256];
	format(shstr, sizeof(shstr), "Anda menerima permintaan penyimpanan kontak dari:\nNama: %s\nNomor HP: %s\nApakah anda yakin ingin menyimpan kontak tersebut?",
		AccountData[playerid][pName], PlayerPhoneData[playerid][phoneNumber]);
	Dialog_Show(targetid, "AcceptContact", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Airdrop", shstr, "Iya", "Tidak");

	return PhoneNotify(playerid, "Kontak dikirim, menunggu konfirmasi...");
}

stock PhoneTakeJob(playerid, idx)
{
	if(idx < 0 || idx >= sizeof(_g_GPS_Job)) return 0;

	AccountData[playerid][pUsingGPS] = true;

	if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
		AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

	AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, _g_GPS_Job[idx][Pos][0], _g_GPS_Job[idx][Pos][1], _g_GPS_Job[idx][Pos][2],
		_g_GPS_Job[idx][Pos][0], _g_GPS_Job[idx][Pos][1], _g_GPS_Job[idx][Pos][2], 3.5, -1, -1, playerid, 10000.00, -1, 0);
	ShowTDN(playerid, NOTIFICATION_WARNING, "Mohon ikuti checkpoint di map!");
	return 1;
}

#define PHONE_GPS_JOB_BASE	100
#define PHONE_GPS_SHOP_BASE	200
#define PHONE_GPS_SHOP_LIMIT	60

new PhoneGpsMarked[MAX_PLAYERS] = {-1, ...};

stock PhoneGpsEmitPlace(playerid, id, cat, icon, Float:x, Float:y, const name[], const desc[] = "")
{
	new nm[PHONE_TEXT_MAX], cells[PHONE_TEXT_CELLS];

	format(nm, sizeof(nm), "%s", name);
	PhoneStripColours(nm);
	PhonePackText(nm, cells);

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsAdd",
		PHONE_ARG_INT(id), PHONE_ARG_INT(cat), PHONE_ARG_INT(icon),
		PHONE_ARG_INT(floatround(x)), PHONE_ARG_INT(floatround(y)), PHONE_EMIT_TEXT(cells));

	if(!isnull(desc))
	{
		new ds[PHONE_TEXT_MAX], dcells[PHONE_TEXT_CELLS];

		format(ds, sizeof(ds), "%s", desc);
		PhoneStripColours(ds);
		PhonePackText(ds, dcells);

		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsDesc", PHONE_ARG_INT(id), PHONE_EMIT_TEXT(dcells));
	}
	return 1;
}

stock PhoneSyncGps(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsReset");

	for(new c = 0; c < sizeof(_g_GPSCatName); c++)
	{
		new cells[PHONE_TEXT_CELLS];

		PhonePackText(_g_GPSCatName[c], cells);
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsCat", PHONE_ARG_INT(c), PHONE_EMIT_TEXT(cells));
	}

	for(new i = 0; i < sizeof(_g_GPS_Place); i++)
	{
		PhoneGpsEmitPlace(playerid, i, _g_GPS_Place[i][gpsCat], _g_GPS_Place[i][gpsIcon],
			_g_GPS_Place[i][gpsPos][0], _g_GPS_Place[i][gpsPos][1], _g_GPS_Place[i][gpsName]);
	}

	for(new j = 0; j < sizeof(_g_GPS_Job) && j < PHONE_JOB_LIMIT; j++)
	{
		PhoneGpsEmitPlace(playerid, PHONE_GPS_JOB_BASE + j, 1, 18,
			_g_GPS_Job[j][Pos][0], _g_GPS_Job[j][Pos][1], _g_GPS_Job[j][JobName], _g_GPS_Job[j][Name]);
	}

	new shopCount = 0, shopName[PHONE_TEXT_MAX];

	foreach(new sid : Shops)
	{
		if(shopCount >= PHONE_GPS_SHOP_LIMIT) break;
		if(ShopData[sid][shopVw] != 0 || ShopData[sid][shopInt] != 0) continue;

		new icon = 10;

		switch(ShopData[sid][shopType])
		{
			case 1: { format(shopName, sizeof(shopName), "Warung #%d", sid); icon = 11; }
			case 2: format(shopName, sizeof(shopName), "Toko Pakaian #%d", sid);
			case 3: format(shopName, sizeof(shopName), "Toko Elektronik #%d", sid);
			case 4: format(shopName, sizeof(shopName), "Ammunation #%d", sid);
			default: format(shopName, sizeof(shopName), "Toko #%d", sid);
		}

		PhoneGpsEmitPlace(playerid, PHONE_GPS_SHOP_BASE + sid, 2, icon,
			ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], shopName);
		shopCount++;
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsCommit");
	return 1;
}

stock bool:PhoneGpsResolve(id, &Float:x, &Float:y, &Float:z)
{
	if(id >= 0 && id < sizeof(_g_GPS_Place))
	{
		x = _g_GPS_Place[id][gpsPos][0];
		y = _g_GPS_Place[id][gpsPos][1];
		z = _g_GPS_Place[id][gpsPos][2];
		return true;
	}

	if(id >= PHONE_GPS_JOB_BASE && id < PHONE_GPS_JOB_BASE + sizeof(_g_GPS_Job))
	{
		new j = id - PHONE_GPS_JOB_BASE;

		x = _g_GPS_Job[j][Pos][0];
		y = _g_GPS_Job[j][Pos][1];
		z = _g_GPS_Job[j][Pos][2];
		return true;
	}

	if(id >= PHONE_GPS_SHOP_BASE && id < PHONE_GPS_SHOP_BASE + MAX_SHOPS)
	{
		new sid = id - PHONE_GPS_SHOP_BASE;

		if(!Iter_Contains(Shops, sid)) return false;

		x = ShopData[sid][shopPos][0];
		y = ShopData[sid][shopPos][1];
		z = ShopData[sid][shopPos][2];
		return true;
	}
	return false;
}

stock PhoneGpsSendPos(playerid)
{
	if(!PhoneCefReady[playerid]) return 0;

	new Float:x, Float:y, Float:z, Float:a;

	if(IsPlayerInAnyVehicle(playerid))
	{
		new vehid = GetPlayerVehicleID(playerid);

		GetVehiclePos(vehid, x, y, z);
		GetVehicleZAngle(vehid, a);
	}
	else
	{
		GetPlayerPos(playerid, x, y, z);
		GetPlayerFacingAngle(playerid, a);
	}

	new cpMark = PhoneGpsMarked[playerid], isInside = (GetPlayerInterior(playerid) != 0) ? 1 : 0;

	if(IsValidDynamicRaceCP(AccountData[playerid][pGPSCP]))
	{
		if(cpMark == -1) cpMark = -2;
	}
	else
	{
		PhoneGpsMarked[playerid] = -1;
		cpMark = -1;
	}

	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:gpsPos",
		PHONE_ARG_INT(floatround(x)), PHONE_ARG_INT(floatround(y)), PHONE_ARG_INT(floatround(a)),
		PHONE_ARG_INT(cpMark), PHONE_ARG_INT(isInside));
	return 1;
}

stock PhoneGpsMark(playerid, id)
{
	new Float:x, Float:y, Float:z;

	if(!PhoneGpsResolve(id, x, y, z)) return PhoneNotify(playerid, "Lokasi tidak ditemukan.");

	AccountData[playerid][pUsingGPS] = true;

	if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
		AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

	AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, x, y, z, x, y, z, 3.5, -1, -1, playerid, 10000.00, -1, 0);
	PhoneGpsMarked[playerid] = id;

	ShowTDN(playerid, NOTIFICATION_WARNING, "Mohon ikuti checkpoint di map!");
	return PhoneGpsSendPos(playerid);
}

stock PhoneGpsUnmark(playerid)
{
	if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
		AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

	AccountData[playerid][pUsingGPS] = false;
	PhoneGpsMarked[playerid] = -1;
	HudMapClearWaypoint(playerid);

	ShowTDN(playerid, NOTIFICATION_INFO, "Checkpoint GPS telah dihapus.");
	return PhoneGpsSendPos(playerid);
}

stock PhoneGpsClickRoute(playerid, x, y)
{
	if(x < -3000 || x > 3000 || y < -3000 || y > 3000) return 0;

	HudMapSetWaypoint(playerid, float(x), float(y), 0.0);
	ShowTDN(playerid, NOTIFICATION_INFO, "Rute ke titik yang ditandai tampil di minimap.");
	return 1;
}

stock PhoneTransferResult(playerid, ok, const msg[])
{
	if(!PhoneCefReady[playerid]) return ShowTDN(playerid, NOTIFICATION_INFO, msg);

	new msgCells[PHONE_TEXT_CELLS];
	PhonePackText(msg, msgCells);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:transferResult", PHONE_ARG_INT(ok), PHONE_EMIT_TEXT(msgCells));
	return 1;
}

stock PhoneTransfer(playerid, const toText[], amount)
{
	new digits[PHONE_TEXT_MAX], target = INVALID_PLAYER_ID, len;

	format(digits, sizeof(digits), "%s", toText);
	PhoneDigitsOnly(digits);
	len = strlen(digits);

	if(!len) return PhoneTransferResult(playerid, 0, "Isi ID atau nomor tujuan!");

	if(len >= 9) target = GetNumberOwner(digits);
	else
	{
		new id = strval(digits);
		if(id >= 0 && id < MAX_PLAYERS && IsPlayerConnected(id)) target = id;
	}

	if(target == INVALID_PLAYER_ID || !IsPlayerConnected(target)) return PhoneTransferResult(playerid, 0, "Pemain tujuan tidak ditemukan!");
	if(target == playerid) return PhoneTransferResult(playerid, 0, "Tidak dapat transfer ke diri sendiri!");
	if(amount < 1) return PhoneTransferResult(playerid, 0, "Jumlah transfer tidak valid!");
	if(AccountData[playerid][pBankMoney] < amount) return PhoneTransferResult(playerid, 0, "Saldo tidak cukup!");

	new Float:afterFee = float(amount) - (float(amount) * PHONE_TRANSFER_FEE), received = floatround(afterFee);
	if(received < 1) return PhoneTransferResult(playerid, 0, "Jumlah transfer terlalu kecil!");

	AccountData[playerid][pBankMoney] -= amount;
	AccountData[target][pBankMoney] += received;

	new bankMsg[64];
	format(bankMsg, sizeof(bankMsg), "Rp %d dari %s", received, GetName(playerid));
	NotifCam_Push(target, NOTIFCAM_APP_BANK, "Uang masuk", bankMsg);

	AddTransactionLog(GetName(playerid), AccountData[playerid][pUCP], GetName(target), AccountData[target][pUCP], amount, "PHONE TRANSFER");

	new query[256];
	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `bank_transfers` (`senderCharID`, `receiverCharID`, `amount`, `createdAt`) VALUES (%d, %d, %d, %d)",
		AccountData[playerid][pID], AccountData[target][pID], amount, gettime());
	mysql_tquery(g_SQL, query, "", "");

	PhoneSyncBank(playerid);
	PhoneSyncBank(target);
	PhoneLoadBankHistory(playerid);

	new info[96];
	format(info, sizeof(info), "Anda menerima transfer $%s dari %s", FormatMoney(received), AccountData[playerid][pName]);
	PhoneNotify(target, info);

	return PhoneTransferResult(playerid, 1, "Transfer berhasil dikirim!");
}


CreatePhoneUI()
{
	CEF_AddResource(CEF_RESOURCE_PHONE);

	CEF_RegisterEvent("phone:ready", "OnPhoneReady");
	CEF_RegisterEvent("phone:close", "OnPhoneClose");
	CEF_RegisterEvent("phone:visibility", "OnPhoneVisibility", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:appOpened", "OnPhoneAppOpened", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:appClosed", "OnPhoneAppClosed");
	CEF_RegisterEvent("phone:sendMessage", "OnPhoneSendMessage", PHONE_TYPE_TEXT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:call", "OnPhoneCall", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:endCall", "OnPhoneEndCall", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:answer", "OnPhoneAnswer", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:transfer", "OnPhoneTransfer", PHONE_TYPE_TEXT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:airdrop", "OnPhoneAirdrop", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:job", "OnPhoneJob", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:gpsSync", "OnPhoneGpsSync");
	CEF_RegisterEvent("phone:gpsMark", "OnPhoneGpsMark", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:gpsUnmark", "OnPhoneGpsUnmark");
	CEF_RegisterEvent("phone:gpsClick", "OnPhoneGpsClick", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:vehLock", "OnPhoneVehLock", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:vehTrack", "OnPhoneVehTrack", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:vehValet", "OnPhoneVehValet", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:uberSync", "OnPhoneUberSync");
	CEF_RegisterEvent("phone:uberOrder", "OnPhoneUberOrder", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:uberCancel", "OnPhoneUberCancel");
	CEF_RegisterEvent("phone:uberAccept", "OnPhoneUberAccept", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:uberComplete", "OnPhoneUberComplete");
	CEF_RegisterEvent("phone:uberOrderFree", "OnPhoneUberOrderFree", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:ratePart", "OnPhoneRatePart", PHONE_TYPE_INT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:rateSubmit", "OnPhoneRateSubmit", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:rateSkip", "OnPhoneRateSkip");
	CEF_RegisterEvent("phone:adPart", "OnPhoneAdPart", PHONE_TYPE_INT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:adSubmit", "OnPhoneAdSubmit");
	CEF_RegisterEvent("phone:adSync", "OnPhoneAdSync");
	CEF_RegisterEvent("phone:contactSave", "OnPhoneContactSave", PHONE_TYPE_TEXT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:contactDelete", "OnPhoneContactDelete", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:shareContact", "OnPhoneShareContact", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:airplane", "OnPhoneAirplane", PHONE_TYPE_INT);

	CEF_RegisterEvent("phone:waUp", "OnPhoneWaUp", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:waUpDone", "OnPhoneWaUpDone", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waSendMedia", "OnPhoneWaSendMedia", PHONE_TYPE_TEXT, PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waFetch", "OnPhoneWaFetch", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waStatusPost", "OnPhoneWaStatusPost", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waStatusDelete", "OnPhoneWaStatusDelete", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waStatusEdit", "OnPhoneWaStatusEdit", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waStatusList", "OnPhoneWaStatusList");
	CEF_RegisterEvent("phone:waLike", "OnPhoneWaLike", PHONE_TYPE_TEXT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waView", "OnPhoneWaView", PHONE_TYPE_TEXT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waChatDelete", "OnPhoneWaChatDelete", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:waRead", "OnPhoneWaRead", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:waBioSet", "OnPhoneWaBioSet", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:waBioReq", "OnPhoneWaBioReq", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:waAvSet", "OnPhoneWaAvSet", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:waAvReq", "OnPhoneWaAvReq", PHONE_TYPE_TEXT);

	CEF_RegisterEvent("phone:xList", "OnPhoneXList", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xPost", "OnPhoneXPost", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xPostOne", "OnPhoneXPostOne", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xLike", "OnPhoneXLike", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xComment", "OnPhoneXComment", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xComments", "OnPhoneXComments", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xDelete", "OnPhoneXDelete", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xFollow", "OnPhoneXFollow", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xProfile", "OnPhoneXProfile", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xUsers", "OnPhoneXUsers", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xSearch", "OnPhoneXSearch", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:xActivity", "OnPhoneXActivity");
	CEF_RegisterEvent("phone:xRename", "OnPhoneXRename", PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:xAvatar", "OnPhoneXAvatar", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xDmList", "OnPhoneXDmList");
	CEF_RegisterEvent("phone:xDmThread", "OnPhoneXDmThread", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xDmSend", "OnPhoneXDmSend", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xSuggest", "OnPhoneXSuggest");
	CEF_RegisterEvent("phone:xUp", "OnPhoneXUp", PHONE_TYPE_INT, PHONE_TYPE_INT, PHONE_TYPE_TEXT);
	CEF_RegisterEvent("phone:xUpDone", "OnPhoneXUpDone", PHONE_TYPE_INT, PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xFetch", "OnPhoneXFetch", PHONE_TYPE_INT);
	CEF_RegisterEvent("phone:xView", "OnPhoneXView", PHONE_TYPE_INT);
	return 1;
}

PhoneOnCefInitialize(playerid, success)
{
	PhoneCefReady[playerid] = false;
	PhoneCefOpen[playerid] = false;
	NotifCamSetPhoneOpen(playerid, false);

	if(!success) return 1;

	CEF_CreateBrowser(playerid, PHONE_CEF_BROWSER, CEF_URL_PHONE, false, true);
	CEF_SetBrowserVisible(playerid, PHONE_CEF_BROWSER, false);
	return 1;
}

PhoneOnBrowserCreated(playerid)
{
	CEF_SetBrowserAudioMode(playerid, PHONE_CEF_BROWSER, AUDIO_MODE_UI);
	CEF_FocusBrowser(playerid, PHONE_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, PHONE_CEF_BROWSER, false);
	return 1;
}

PhoneShowUI(playerid)
{
	if(IsPlayerInWater(playerid))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat membuka Smartphone di dalam air!");

	if(!PlayerHasItem(playerid, "Smartphone"))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Smartphone!");

	if(AccountData[playerid][pKnockdown])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak bisa melakukannya saat ini!");

	if(!PhoneCefReady[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Smartphone belum siap, pastikan client CEF Anda aktif!");

	HideRadialUI(playerid);
	AllGuiHide(playerid);

	PhoneCefOpen[playerid] = true;
	NotifCamSetPhoneOpen(playerid, true);
	AccountData[playerid][pOpenPhone] = 1;

	PhoneSyncAll(playerid);
	PhoneLoadHistory(playerid);
	PhoneLoadBankHistory(playerid);
	PhoneLoadCallLog(playerid);

	CEF_SetBrowserVisible(playerid, PHONE_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, PHONE_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:show");
	return 1;
}

PhoneHideUI(playerid)
{
	if(!PhoneCefOpen[playerid]) return 0;

	PhoneCefOpen[playerid] = false;
	NotifCamSetPhoneOpen(playerid, false);
	AccountData[playerid][pOpenPhone] = 0;

	if(PhoneCefReady[playerid])
		CEF_EmitEvent(playerid, PHONE_CEF_BROWSER, "phone:hide");

	CEF_FocusBrowser(playerid, PHONE_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, PHONE_CEF_BROWSER, false);

	RemovePlayerAttachedObject(playerid, 9);
	if(!IsPlayerInAnyVehicle(playerid)) ClearAnimations(playerid, SYNC_ALL);

	AllGuiShow(playerid);
	return 1;
}


public OnPhoneReady(playerid, browserid)
{
	#pragma unused browserid
	PhoneCefReady[playerid] = true;
	PhonePresenceOnline(playerid);
	return 1;
}

public OnPhoneClose(playerid, browserid)
{
	#pragma unused browserid
	if(!PhoneCefOpen[playerid]) return 1;

	PhoneHideUI(playerid);
	return 1;
}

public OnPhoneVisibility(playerid, browserid, visible)
{
	#pragma unused playerid, browserid, visible
	return 1;
}

public OnPhoneAppOpened(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(browserid != PHONE_CEF_BROWSER) return 1;

	new app[PHONE_TEXT_MAX];
	PhoneTextFromCells(app, sizeof(app), t0, t1, t2, t3, t4, t5, t6, t7);

	if(!strcmp(app, "AirDrop", false)) PhoneSyncNearby(playerid);
	if(!strcmp(app, "GPS", false))
	{
		PhoneSyncGps(playerid);
		PhoneGpsSendPos(playerid);
	}
	return 1;
}

public OnPhoneAppClosed(playerid, browserid)
{
	#pragma unused browserid
	return 1;
}

public OnPhoneSendMessage(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, b0, b1, b2, b3, b4, b5, b6, b7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	if(!PlayerHasItem(playerid, "Smartphone"))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Smartphone!");

	new number[PHONE_TEXT_MAX], body[PHONE_TEXT_MAX], senderPhone[PHONE_TEXT_MAX], query[356];

	PhoneTextFromCells(number, sizeof(number), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneTextFromCells(body, sizeof(body), b0, b1, b2, b3, b4, b5, b6, b7);
	PhoneDigitsOnly(number);

	if(strlen(number) < 3 || !strlen(body)) return 1;

	format(senderPhone, sizeof(senderPhone), "%s", PlayerPhoneData[playerid][phoneNumber]);

	mysql_format(g_SQL, query, sizeof(query),
		"INSERT INTO `messages` (`TextTo`, `TextFrom`, `Message`, `Time`) VALUES('%e', '%e', '%e', '%d')",
		number, senderPhone, body, gettime());
	mysql_tquery(g_SQL, query, "", "");
	PhoneWaBumpUnread(number, senderPhone);

	foreach(new i : Player)
	{
		if(!IsPlayerConnected(i) || !PhoneCefReady[i]) continue;
		if(strcmp(PlayerPhoneData[i][phoneNumber], number, false)) continue;

		new fromName[32], nameCells[PHONE_TEXT_CELLS], bodyCells[PHONE_TEXT_CELLS], numCells[PHONE_TEXT_CELLS];
		PhoneNameForNumber(i, senderPhone, fromName, sizeof(fromName));
		PhonePackText(fromName, nameCells);
		PhonePackText(body, bodyCells);
		PhonePackText(senderPhone, numCells);
		CEF_EmitEvent(i, PHONE_CEF_BROWSER, "phone:receiveMessage",
			PHONE_EMIT_TEXT(nameCells), PHONE_EMIT_TEXT(bodyCells), PHONE_EMIT_TEXT(numCells));
		PhoneWaSetState(senderPhone, number, gettime(), 0);
		PhoneWaTickTo(playerid, number, 2);
	}
	return 1;
}

public OnPhoneCall(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new number[PHONE_TEXT_MAX];
	PhoneTextFromCells(number, sizeof(number), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneDial(playerid, number);
	return 1;
}

public OnPhoneEndCall(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7)
{
	#pragma unused t0, t1, t2, t3, t4, t5, t6, t7
	if(browserid != PHONE_CEF_BROWSER) return 1;

	PhoneEndByPlayer(playerid);
	return 1;
}

public OnPhoneAnswer(playerid, browserid, accept)
{
	if(browserid != PHONE_CEF_BROWSER) return 1;

	if(accept) PhoneAnswer(playerid);
	else PhoneEndByPlayer(playerid);
	return 1;
}

public OnPhoneTransfer(playerid, browserid, t0, t1, t2, t3, t4, t5, t6, t7, amount)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new to[PHONE_TEXT_MAX];
	PhoneTextFromCells(to, sizeof(to), t0, t1, t2, t3, t4, t5, t6, t7);
	PhoneTransfer(playerid, to, amount);
	return 1;
}

public OnPhoneAirdrop(playerid, browserid, targetid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneAirdropTo(playerid, targetid);
	return 1;
}

public OnPhoneJob(playerid, browserid, idx)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneTakeJob(playerid, idx);
	return 1;
}

public OnPhoneGpsSync(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneGpsSendPos(playerid);
	return 1;
}

public OnPhoneGpsMark(playerid, browserid, id)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneGpsMark(playerid, id);
	return 1;
}

public OnPhoneGpsUnmark(playerid, browserid)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneGpsUnmark(playerid);
	return 1;
}

public OnPhoneGpsClick(playerid, browserid, x, y)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneGpsClickRoute(playerid, x, y);
	return 1;
}

public OnPhoneVehLock(playerid, browserid, slot)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneVehToggleLock(playerid, slot);
	return 1;
}

public OnPhoneVehTrack(playerid, browserid, slot)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneVehTrack(playerid, slot);
	return 1;
}

public OnPhoneVehValet(playerid, browserid, slot)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	PhoneVehValet(playerid, slot);
	return 1;
}

public OnPhoneContactSave(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7, m0, m1, m2, m3, m4, m5, m6, m7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new cname[PHONE_TEXT_MAX], cnum[PHONE_TEXT_MAX];
	PhoneTextFromCells(cname, sizeof(cname), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneTextFromCells(cnum, sizeof(cnum), m0, m1, m2, m3, m4, m5, m6, m7);
	PhoneSaveContact(playerid, cname, cnum);
	return 1;
}

public OnPhoneContactDelete(playerid, browserid, n0, n1, n2, n3, n4, n5, n6, n7)
{
	if(!PhoneCefOpen[playerid] || browserid != PHONE_CEF_BROWSER) return 1;

	new cname[PHONE_TEXT_MAX];
	PhoneTextFromCells(cname, sizeof(cname), n0, n1, n2, n3, n4, n5, n6, n7);
	PhoneDeleteContact(playerid, cname);
	return 1;
}

public OnPhoneShareContact(playerid, browserid, on)
{
	if(browserid != PHONE_CEF_BROWSER) return 1;

	AccountData[playerid][pShareContact] = on ? 1 : 0;
	return 1;
}

public OnPhoneAirplane(playerid, browserid, on)
{
	if(browserid != PHONE_CEF_BROWSER) return 1;

	AccountData[playerid][phoneAirplaneMode] = on ? true : false;
	if(on && PhoneState[playerid] != 0) PhoneEndByPlayer(playerid);
	return 1;
}

Dialog:AcceptContact(playerid, response, listitem, inputtext[])
{
	#pragma unused listitem, inputtext
	if(!response) return 1;

	new targetid = GetPVarInt(playerid, "ShareFromID");

	if(!IsPlayerConnected(targetid) || !IsPlayerNearPlayer(playerid, targetid, 10.0))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu terlalu jauh dari pembagi kontak.");

	if(IsContactHas(playerid, PlayerPhoneData[targetid][phoneNumber]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Nomor ini sudah terdaftar pada kontak!");

	if(CreateContact(playerid, PlayerPhoneData[targetid][phoneNumber], AccountData[targetid][pName]) == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kontak kamu sudah terlalu penuh.");

	ShowTDN(playerid, NOTIFICATION_INFO, "Sukses menambahkan kontak baru!");
	PhoneSyncContacts(playerid);
	return 1;
}


public LoadPlayerContact(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
	if(cache_num_rows())
	{
		for(new i = 0; i < cache_num_rows() && i < MAX_CONTACTS; i++)
		{
			ContactData[playerid][i][contactExists] = true;
			cache_get_value_name_int(i, "contactID", ContactData[playerid][i][contactID]);
			cache_get_value_name(i, "contactName", ContactData[playerid][i][contactName]);
			cache_get_value_name(i, "contactNumber", ContactData[playerid][i][contactNumber]);
			cache_get_value_name_int(i, "contactUnread", ContactData[playerid][i][contactUnread]);
			cache_get_value_name_int(i, "contactBlocked", ContactData[playerid][i][contactBlocked]);
			cache_get_value_name_int(i, "contactOwner", ContactData[playerid][i][contactOwnerID]);
		}
	}
	return 1;
}

public OnContactAdd(playerid, id)
{
	ContactData[playerid][id][contactID] = cache_insert_id();
	return 1;
}

stock CreateContact(playerid, const number[], const name[])
{
	new id, query[156];
	if((id = GetFreeContactID(playerid)) != -1)
	{
		ContactData[playerid][id][contactExists] = true;
		strcpy(ContactData[playerid][id][contactNumber], number);
		strcpy(ContactData[playerid][id][contactName], name);

		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `contacts` (`contactName`, `contactNumber`, `contactOwner`) VALUES('%e', '%e', '%d')", name, number, AccountData[playerid][pID]);
		mysql_tquery(g_SQL, query, "OnContactAdd", "dd", playerid, id);
	}
	return id;
}

stock GetFreeContactID(playerid)
{
	new id = -1;
	for(new i = 0; i < MAX_CONTACTS; i++) if(!ContactData[playerid][i][contactExists])
	{
		id = i;
		break;
	}
	return id;
}

stock IsContactHas(playerid, const number[])
{
	for(new i; i < MAX_CONTACTS; i++)
	{
		if(ContactData[playerid][i][contactExists])
		{
			if(!strcmp(ContactData[playerid][i][contactNumber], number, false))
				return true;
		}
	}
	return false;
}

stock IsNumberKnow(playerid, number[])
{
	new string[32];
	PhoneNameForNumber(playerid, number, string, sizeof(string));
	return string;
}

GetNumberOwner(const number[])
{
	foreach(new i : Player) if(!strcmp(PlayerPhoneData[i][phoneNumber], number, false) && PlayerHasItem(i, "Smartphone"))
	{
		return i;
	}
	return INVALID_PLAYER_ID;
}

forward LoadPlayerPhone(playerid);
public LoadPlayerPhone(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
	if(cache_num_rows())
	{
		cache_get_value_name(0, "phoneOwnerName", PlayerPhoneData[playerid][phoneOwnerName]);
		cache_get_value_name(0, "phoneNumber", PlayerPhoneData[playerid][phoneNumber]);
		cache_get_value_name_int(0, "phoneWallpaper", PlayerPhoneData[playerid][phoneWallpaper]);
		cache_get_value_name_int(0, "WhatsappInstalled", PlayerPhoneData[playerid][phoneWhatsAppInstalled]);
		cache_get_value_name_int(0, "SpotifyInstalled", PlayerPhoneData[playerid][phoneSpotifyInstalled]);
		cache_get_value_name_int(0, "TwitterInstalled", PlayerPhoneData[playerid][phoneTwitterInstalled]);
		cache_get_value_name_int(0, "UberInstalled", PlayerPhoneData[playerid][phoneUberInstalled]);
		cache_get_value_name_int(0, "YellowInstalled", PlayerPhoneData[playerid][phoneYellowInstalled]);
		cache_get_value_name_int(0, "TwitterLoggedIn", PlayerPhoneData[playerid][IsTwitterLoggedIn]);
		printf("[Player Smartphone Loaded] %s [DBID: %d]", AccountData[playerid][pUCP], AccountData[playerid][pID]);
	}
	return 1;
}

forward OnPlayerBuySmartphone(playerid);
public OnPlayerBuySmartphone(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
	if(cache_num_rows() > 0)
	{
		Inventory_Add(playerid, "Smartphone", 18873);
	}
	else
	{
		static query[128], lray[128];
		new rand = RandomEx(1111111, 9888888);
		new simnumb = rand + AccountData[playerid][pID];
		format(lray, sizeof(lray), "0828%d", simnumb);
		mysql_format(g_SQL, query, sizeof(query), "SELECT `phoneNumber` FROM `player_phones` WHERE `phoneNumber`='%e'", lray);
		mysql_pquery(g_SQL, query, "MakeNewPhoneNumber", "is", playerid, lray);
	}
	return 1;
}

forward MakeNewPhoneNumber(playerid, const phone[]);
public MakeNewPhoneNumber(playerid, const phone[])
{
	if(cache_num_rows() > 0)
	{
		static query[128], lray[128];
		new rand = RandomEx(1111111, 9888888);
		new phones = rand + AccountData[playerid][pID];
		format(lray, sizeof(lray), "0828%d", phones);
		mysql_format(g_SQL, query, sizeof(query), "SELECT `phoneNumber` FROM `player_phones` WHERE `phoneNumber`='%e'", lray);
		mysql_pquery(g_SQL, query, "MakeNewPhoneNumber", "is", playerid, lray);
	}
	else
	{
		strcopy(PlayerPhoneData[playerid][phoneOwnerName], GetPlayerRoleplayName(playerid));
		strcopy(PlayerPhoneData[playerid][phoneNumber], phone);

		static query[560];
		mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `player_phones` SET `phoneOwner`=%d, `phoneOwnerName`='%e', `phoneNumber`='%e', `phoneWallpaper`=5, `WhatsappInstalled`=0, `SpotifyInstalled`=0, `TwitterInstalled`=0, `UberInstalled`=0, `YellowInstalled`=0",
			AccountData[playerid][pID], PlayerPhoneData[playerid][phoneOwnerName], PlayerPhoneData[playerid][phoneNumber]);
		mysql_pquery(g_SQL, query);

		Inventory_Add(playerid, "Smartphone", 18873);
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	#pragma unused reason
	if(PhoneCefReady[playerid]) PhonePresenceOffline(playerid);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	PhoneState[playerid] = 0;
	PhonePartner[playerid] = INVALID_PLAYER_ID;
	PhoneIsCaller[playerid] = false;
	PhoneRingTimer[playerid] = 0;
	PhoneCefReady[playerid] = false;
	PhoneCefOpen[playerid] = false;
	NotifCamSetPhoneOpen(playerid, false);
	PhoneGpsMarked[playerid] = -1;
	return 1;
}

#include "core/phone_systemv2/phone_wa"
#include "core/phone_systemv2/phone_x"
