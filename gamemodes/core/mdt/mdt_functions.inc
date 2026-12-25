
#include <YSI_Coding/y_hooks>

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == MDTTD[7]) //skck
	{
        Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");

		HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[9]) //plate
	{
        Dialog_Show(playerid, "MakeVehPlate", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pemasangan Plat", 
        "Anda akan memasang plat kendaraan\n"YELLOW"(Mohon masukkan VID kendaraan, dapat dilihat di '/myv'):", 
        "Input", "Batal");
    
        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[11]) //uang
	{
        new rtx[158];
        format(rtx, sizeof(rtx), "Saldo Kepolisian Kota Nexvorin saat ini ialah:\n\
        "DARKGREEN"$%s", FormatMoney(PolisiMoneyVault));
        Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Kepolisian Balance", rtx, "Tutup", "");

        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[13]) //anggota
	{
        Show_FactionOnMember(playerid);

		HideDashboardTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[15]) //lacak
	{
        Dialog_Show(playerid, "Trace", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lacak", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Lacak seseorang\n"GOLD"[Type 1. HP, 2. Plate] [Plate/HP]\n\n"WHITE"Example:\n"GOLD"2 H - 45555 - QQ",
		"Masukan", "Batal");

        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[17]) //tarik lisensi
	{
        Dialog_Show(playerid, "License", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tarik License", 
        "Anda akan menarik license\n"YELLOW"(Mohon masukkan ID pemain yang akan anda tarik):", 
        "Input", "Batal");
    
        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[19]) //close
	{
        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);
    }
    if (clickedid == MDTTD[4]) //lokasi
	{
        if(SignalNembakPOS[0] == 0.0)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Belum ada signal penembakan!");

        ResetAllRaceCP(playerid);
		
        HideMDTTD(playerid);
		CancelSelectTextDraw(playerid);

		SignalNembakCP[playerid] = CreateDynamicRaceCP(1, SignalNembakPOS[0], SignalNembakPOS[1], SignalNembakPOS[2], SignalNembakPOS[0], SignalNembakPOS[1], SignalNembakPOS[2], 3.5, 0, 0, playerid, 10000.00, -1, 0);
		ShowTDN(playerid, NOTIFICATION_INFO, "Silahkan ikuti cekpoin yang berada di MAP");
    }
    return 1;
}

Dialog:CreateSKCK(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

	new targetid, duration, text[64], esxs[512];

    if(sscanf(inputtext, "ids[64]", targetid, duration, text))
    {
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}
    
    if(!IsPlayerConnected(targetid))
	{
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""TOMATO"Pemain tersebut tidak terkoneksi ke server!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}

    if(!AccountData[targetid][pSpawned])
	{
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""TOMATO"Pemain tersebut belum spawn!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}

    if(!IsPlayerNearPlayer(playerid, targetid, 2.5)) 
	{
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""TOMATO"Anda tidak berada dekat dengan pemain tersebut!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}

    if(DocumentInfo[targetid][SKCK])
	{
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""TOMATO"Pemain tersebut sudah memiliki SKCK!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}

    if(duration < 1 || duration > 24)
	{
		Dialog_Show(playerid, "CreateSKCK", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKCK", 
		""TOMATO"Expired SKCK tidak valid (1 - 24 hari)!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKCK\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Tidak ditemukan catatan kriminal",
		"Masukan", "Batal");
		return 1;
	}
    
    DocumentInfo[targetid][SKCK] = true;
    DocumentInfo[targetid][SKCKDur] = gettime() + (duration * 86400);
    strcopy(DocumentInfo[targetid][SKCKText], text);
    strcopy(DocumentInfo[targetid][SKCKIssuer], GetPlayerRoleplayName(playerid));
    strcopy(DocumentInfo[targetid][SKCKIssuerRank], GetRankName(playerid));
    strcopy(DocumentInfo[targetid][SKCKIssueDate], GetAdvTime());

    mysql_format(g_SQL, esxs, sizeof(esxs), "INSERT INTO `documents` SET `Owner_ID` = %d, `Type` = 3, `SKCK_Dur` = %d, `SKCK_Text` = '%e', `SKCK_Issuer` = '%e', `SKCK_IssuerRank` = '%e', `SKCK_IssueDate` = '%e'",
    AccountData[targetid][pID], DocumentInfo[targetid][SKCKDur], DocumentInfo[targetid][SKCKText], DocumentInfo[targetid][SKCKIssuer], DocumentInfo[targetid][SKCKIssuerRank], DocumentInfo[targetid][SKCKIssueDate]);
    mysql_pquery(g_SQL, esxs);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan SKCK berhasil dilakukan.");
    ShowTDN(targetid, NOTIFICATION_INFO, "Anda telah diberikan SKCK dari petugas.");
	return 1;
}

Dialog:Trace(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new type, number[16], targetid, Float:targetX, Float:targetY, Float:targetZ;
    if (sscanf(inputtext, "ds[16]", type, number))
    {
        Dialog_Show(playerid, "Trace", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lacak", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Lacak seseorang\n"GOLD"[Type 1. HP, 2. Plate] [Plate/HP]\n\n"WHITE"Example:\n"GOLD"2 H - 45555 - QQ",
		"Masukan", "Batal");
        return 1;
    }

    if (type < 1 || type > 2)
    {
        Dialog_Show(playerid, "Trace", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Lacak", 
		""TOMATO"Invalid trace type\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Lacak seseorang\n"GOLD"[Type 1. HP, 2. Plate] [Plate/HP]\n\n"WHITE"Example:\n"GOLD"2 H - 45555 - QQ",
		"Masukan", "Batal");

        return 1;
    }

    switch (type)
    {
        case 1: // HP
        {
            targetid = GetNumberOwner(number);
            if (targetid == INVALID_PLAYER_ID)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Nomor HP tersebut tidak ada di dalam server!");
            if (!IsPlayerConnected(targetid) && !AccountData[targetid][pSpawned])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Nomor HP tersebut tidak ada di dalam server atau belum spawn!");
            if(!PlayerPhoneData[targetid][phoneOn]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Nomor HP tersebut tidak aktif / HP dalam keadaan mati!");
            GetPlayerPos(targetid, targetX, targetY, targetZ);
            ResetAllRaceCP(playerid);
            AccountData[playerid][pUsingGPS] = true;
            AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, targetX, targetY, targetZ, targetX, targetY, targetZ, 3.5, 0, 0, playerid, 10000.00, -1, 0);
            SendClientMessageEx(playerid, -1, "Pemilik nomor %s, bernama %s, berada di %s, checkpoint telah diberikan!", number, GetPlayerRoleplayName(targetid), GetLocation(targetX, targetY, targetZ));
        }
        case 2: // Plate
        {
            new count = 0;
            foreach (new v : PvtVehicles)
            {
                if(!IsValidVehicle(PlayerVehicle[v][pVehPhysic])) continue;
                if(isnull(PlayerVehicle[v][pVehPlate])) continue;
                if(strcmp(PlayerVehicle[v][pVehPlate], "-", true, 16) == 0) continue;

                if(strcmp(PlayerVehicle[v][pVehPlate], number, true, 16) == 0)
                {
                    GetVehiclePos(PlayerVehicle[v][pVehPhysic], targetX, targetY, targetZ);
                    ResetAllRaceCP(playerid);
                    AccountData[playerid][pUsingGPS] = true;
                    AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, targetX, targetY, targetZ, targetX, targetY, targetZ, 3.5, 0, 0, playerid, 10000.00, -1, 0);
                    SendClientMessageEx(playerid, -1, "Pemilik kendaraan %s [%s], bernama %s, berada di %s, checkpoint telah diberikan!", number, GetVehicleModelName(PlayerVehicle[v][pVehModelID]), GetVehicleOwnerName(v), GetLocation(targetX, targetY, targetZ));
                    count++;
                }
            }
            if(count == 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan atau plat tersebut tidak ada di dalam server!");
        }
    }
    return 1;
}

Dialog:License(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new otherid;
    if (sscanf(inputtext, "d", otherid))
    {
        Dialog_Show(playerid, "License", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tarik License", 
        "Anda akan menarik license\n"YELLOW"(Mohon masukkan ID pemain yang akan anda tarik):", 
        "Input", "Batal");
        return 1;
    }

    if (!IsPlayerConnected(otherid) && !AccountData[otherid][pSpawned])
    {
        Dialog_Show(playerid, "License", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tarik License", 
        ""TOMATO"Pemain tersebut tidak terkoneksi/belum spawn\n\nAnda akan menarik license\n"YELLOW"(Mohon masukkan ID pemain yang akan anda tarik):", 
        "Input", "Batal");
        return 1;
    }
        
    if (!IsPlayerNearPlayer(playerid, otherid, 2.0))
    {
        Dialog_Show(playerid, "License", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tarik License", 
        ""TOMATO"Pemain tersebut tidak dekat dengan anda\n\nAnda akan menarik license\n"YELLOW"(Mohon masukkan ID pemain yang akan anda tarik):", 
        "Input", "Batal");
        return 1;
    }

    AccountData[playerid][pTempValue2] = otherid;

    Dialog_Show(playerid, "TakeLicense", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- "WHITE"Tarik Lisensi", 
    "SIM A\n\
    SIM B\n\
    SIM C\n\
    Surat Izin Berlayar\n\
    Surat Izin Helikopter\n\
    Surat Izin Pesawat\n\
    Kartu Izin Berburu\n\
    Kartu Izin Senjata Api", "Pilih", "Batal");

    return 1;
}