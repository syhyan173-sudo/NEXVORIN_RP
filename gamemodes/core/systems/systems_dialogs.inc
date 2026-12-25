Dialog:PlayerComma(playerid, response, listitem, inputtext[]) 
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	AssignPlayerComma(playerid);
	SendClientMessage(playerid, -1, "[i] Anda telah menyetujui untuk spawn, artinya karakter anda dinyatakan koma.");
    SendClientMessage(playerid, -1, "[i] Dengan demikian senjata, seluruh barang di tas dan uang di saku akan hilang.");
	return 1;
}

Dialog:UnusedDialog(playerid, response, listitem, inputtext[])
{
	if(response == 0 || response == 1)
		return 1;
	return 1;
}

Dialog:FactionRestoSlicing(playerid, response, listitem, inputtext[]) 
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //Kentang
		{
			if(Inventory_Count(playerid, "Kentang") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki 2 Kentang!");

			Inventory_Remove(playerid, "Kentang", 2);
			Inventory_Add(playerid, "Kentang Potong", 19574, 10);

			ShowItemBox(playerid, "Kentang", "Removed 2x", 19638, 4);
			ShowItemBox(playerid, "Kentang Potong", "Received 10x", 19574, 5);
		}
		case 1: //Kubis
		{
			if(Inventory_Count(playerid, "Kubis") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki 2 Kubis!");

			Inventory_Remove(playerid, "Kubis", 2);
			Inventory_Add(playerid, "Kubis Potong", 19576, 10);

			ShowItemBox(playerid, "Kubis", "Removed 2x", 19637, 4);
			ShowItemBox(playerid, "Kubis Potong", "Received 10x", 19576, 5);
		}
		case 2: //Bawang
		{
			if(Inventory_Count(playerid, "Bawang") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki 2 Bawang!");
		
			Inventory_Remove(playerid, "Bawang", 2);
			Inventory_Add(playerid, "Bawang Potong", 19575, 10);

			ShowItemBox(playerid, "Bawang", "Removed 2x", 19636, 4);
			ShowItemBox(playerid, "Bawang Potong", "Received 10x", 19575, 5);
		}
		case 3: //Tomat
		{
			if(Inventory_Count(playerid, "Tomat") < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki 2 Tomat!");
		
			Inventory_Remove(playerid, "Tomat", 2);
			Inventory_Add(playerid, "Tomat Potong", 19577, 10);

			ShowItemBox(playerid, "Tomat", "Removed 2x", 19636, 4);
			ShowItemBox(playerid, "Tomat Potong", "Received 10x", 19577, 5);
		}
	}
	return 1;
}

Dialog:Blindfold(playerid, response, listitem, inputtext[]) 
{
	if(!response) return 1;
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain terdekat!");

	new id = NearestUser[playerid][listitem];
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain terdekat!");
	
	if(!IsPlayerConnected(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, id, 3.2)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");
	
	if(AccountData[id][pBlindfolded]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sedang dikarungi. Gunakan '/unbfold' untuk melepas!");

	AccountData[id][pBlindfolded] = true;
	SetPlayerAttachedObject(id, 9, 2663, 2, 0.049999, -0.009999, -0.005999, -10.099994, -98.199989, -5.000000, 0.873000, 1.524000, 0.623999);

	Inventory_Remove(playerid, "Karung Goni");
	ShowItemBox(playerid, "Karung Goni", "Removed 1x", 2663, 4);

	FxSet(id, FX_BLINDFOLD, 1);
	
	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggunakan blindfold terhadap Pemain tersebut!");

	SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Gunakan "CMDEA"'/unbfold' "WHITE"untuk melepaskan karung goni.");

	SendClientMessageEx(id, 0xFF00FFAA, "[Server] Anda telah dikarungi oleh %s [%s] (ID: %d).", AccountData[playerid][pName], AccountData[playerid][pUCP], playerid);

	for(new x; x < 100; x++)
	{
		NearestUser[playerid][x] = INVALID_PLAYER_ID;
	}
	return 1;
}


Auth_Dispatch(playerid, const inputtext[])
{
	switch(AuthCurMode[playerid])
	{
		case AUTH_MODE_LOGIN:        return Auth_HandleLogin(playerid, inputtext);
		case AUTH_MODE_REGISTER:     return Auth_HandleRegister(playerid, inputtext);
		case AUTH_MODE_RECPASS:      return Auth_HandleRecPass(playerid, inputtext);
		case AUTH_MODE_VERIFY:       return Auth_HandleVerify(playerid, inputtext);
		case AUTH_MODE_VERIFY_LOGIN: return Auth_HandleVerifyLogin(playerid, inputtext);
		case AUTH_MODE_RECOVERY:     return Auth_HandleRecovery(playerid, inputtext);
	}
	return 1;
}

Auth_Cancel(playerid)
{
	switch(AuthCurMode[playerid])
	{
		case AUTH_MODE_LOGIN, AUTH_MODE_REGISTER: return Kick(playerid);
	}
	return KickEx(playerid);
}

Auth_CheckPassword(const password[])
{
	new len = strlen(password);

	if(len < 7 || len > 32) return AUTH_ERR_LENGTH;
	if(!IsValidPassword(password)) return AUTH_ERR_CHARS;
	return AUTH_ERR_NONE;
}

Auth_HandleLogin(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	new string[555];
	mysql_format(g_SQL, string, sizeof(string), "SELECT `Password` FROM `player_ucp` WHERE `UCP` = '%e' LIMIT 1", AccountData[playerid][pUCP]);
	mysql_pquery(g_SQL, string, "OnLoginPassCheck", "is", playerid, inputtext);
	return 1;
}

Auth_HandleRegister(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	new err = Auth_CheckPassword(inputtext);
	if(err != AUTH_ERR_NONE) return Auth_Prompt(playerid, AUTH_MODE_REGISTER, err);

	bcrypt_hash(playerid, "OnPasswordHashed", inputtext, BCRYPT_COST);
	return 1;
}

Auth_HandleRecPass(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	new err = Auth_CheckPassword(inputtext);
	if(err != AUTH_ERR_NONE) return Auth_Prompt(playerid, AUTH_MODE_RECPASS, err);

	bcrypt_hash(playerid, "OnPasswordRecChanged", inputtext, BCRYPT_COST);
	return 1;
}

Auth_HandleVerify(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	if(!IsNumericEx(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		return Auth_Prompt(playerid, AUTH_MODE_VERIFY, AUTH_ERR_NUMERIC);
	}

	new newpin = strval(inputtext);
	if(newpin != tempverify[playerid])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Kode verifikasi salah!");
		KickEx(playerid);
		return 1;
	}

	new string[512];
	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `whitelists` WHERE `ucp`='%e' LIMIT 1", AccountData[playerid][pUCP]);
	mysql_query(g_SQL, string);

	if(!cache_num_rows())
	{
		KickEx(playerid);
		return 1;
	}

	mysql_format(g_SQL, string, sizeof(string), "UPDATE `whitelists` SET `verify`=-1 WHERE `ucp`='%e'", AccountData[playerid][pUCP]);
	mysql_pquery(g_SQL, string);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menyelesaikan verifikasi!");
	return Auth_Prompt(playerid, AUTH_MODE_REGISTER);
}

Auth_HandleVerifyLogin(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	if(!IsNumericEx(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		return Auth_Prompt(playerid, AUTH_MODE_VERIFY_LOGIN, AUTH_ERR_NUMERIC);
	}

	new newpin = strval(inputtext);
	if(newpin != tempverify[playerid])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Kode verifikasi salah!");
		KickEx(playerid);
		return 1;
	}

	new string[512];
	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `whitelists` WHERE `ucp`='%e' LIMIT 1", AccountData[playerid][pUCP]);
	mysql_query(g_SQL, string);

	if(!cache_num_rows())
	{
		KickEx(playerid);
		return 1;
	}

	mysql_format(g_SQL, string, sizeof(string), "UPDATE `whitelists` SET `verify`=-1 WHERE `ucp`='%e'", AccountData[playerid][pUCP]);
	mysql_pquery(g_SQL, string);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menyelesaikan verifikasi!");
	return Auth_Prompt(playerid, AUTH_MODE_LOGIN);
}

Auth_HandleRecovery(playerid, const inputtext[])
{
	if(isnull(inputtext))
	{
		Kick(playerid);
		return 1;
	}

	if(!IsNumericEx(inputtext))
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Kode recovery hanya berupa angka!");
		return Auth_Prompt(playerid, AUTH_MODE_RECOVERY, AUTH_ERR_NUMERIC);
	}

	new newpin = strval(inputtext);
	if(newpin != tempverify[playerid] && newpin != temprecovery[playerid])
	{
		ShowTDN(playerid, NOTIFICATION_ERROR, "Kode recovery salah!");
		KickEx(playerid);
		return 1;
	}

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasukkan kode recovery!");
	return Auth_Prompt(playerid, AUTH_MODE_RECPASS);
}

Dialog:VerifPW(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleRecovery(playerid, inputtext);
}

Dialog:RecPassword(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleRecPass(playerid, inputtext);
}

Dialog:Register(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleRegister(playerid, inputtext);
}

Dialog:Login(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleLogin(playerid, inputtext);
}

Dialog:Verification(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleVerify(playerid, inputtext);
}

Dialog:VerificationLogin(playerid, response, listitem, inputtext[])
{
	if(!response) return Auth_Cancel(playerid);
	return Auth_HandleVerifyLogin(playerid, inputtext);
}

CharacterListHandle(playerid, response, listitem)
{
	static string[315];
	if(!response) return Kick(playerid);
	if(listitem < 0 || listitem > 2) 
	{
		ShowCharacterList(playerid);
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih karakter apapun!");
		return 1;
	}

	if(isnull(PlayerChar[playerid][listitem]))
	{
		Dialog_Show(playerid, "MakeNewChar", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pembuatan Karakter", ""WHITE"Selamat datang di "NEXVORIN"Nexvorin Roleplay.\n\
		"WHITE"Sebelum bermain anda harus membuat karakter terlebih dahulu.\n\
		Masukkan nama karakter sesuai kultur server yaitu "RED"INDONESIA\n\nCth: Udin_Ahmad, Jefri_Sianturi", "Input", "Kembali");
		return 1;
	}
	strcopy(AccountData[playerid][pName], PlayerChar[playerid][listitem]);

	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `player_bans` WHERE (name = '%e') OR (longip & %i = %i) LIMIT 1", AccountData[playerid][pName], BAN_MASK, (Ban_GetLongIP(AccountData[playerid][pIP]) & BAN_MASK));
	mysql_pquery(g_SQL, string, "CheckBan", "i", playerid);
	return 1;
}

Dialog:CharacterList(playerid, response, listitem, inputtext[])
{
	return CharacterListHandle(playerid, response, listitem);
}

Dialog:MakeNewChar(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowCharacterList(playerid);

	if(strlen(inputtext) < 1 || strlen(inputtext) > 24)
		return Dialog_Show(playerid, "MakeNewChar", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pembuatan Karakter", ""RED"Error: "WHITE"Nama karakter harus berisi 1 - 24 huruf!\nContoh nama yang baik: Udin_Ahmad, Jefri_Sianturi\n"YELLOW"(Mohon masukkan nama yang benar):", "Input", "Kembali");

	if(!IsRoleplayName(inputtext))
		return Dialog_Show(playerid, "MakeNewChar", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pembuatan Karakter", ""RED"Error: "WHITE"Format nama karakter salah!\nContoh nama yang baik: Udin_Ahmad, Jefri_Sianturi\n"YELLOW"(Mohon masukkan nama yang benar):", "Input", "Kembali");

	static string[178];
	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `player_characters` WHERE `Char_Name` = '%e'", inputtext);
	mysql_pquery(g_SQL, string, "InsertPlayerName", "is", playerid, inputtext);

	strcopy(AccountData[playerid][pUCP], GetName(playerid));
	return 1;
}

Dialog:NewCharAge(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		static
			iDay,
			iMonth,
			iYear,
			day,
			month,
			year;
			
		getdate(year, month, day);

		static const
				arrMonthDays[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

		if(sscanf(inputtext, "p</>ddd", iDay, iMonth, iYear)) 
		{
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0); Dialog_Show(playerid, "NewCharAge", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Birthday", "Error: Format salah!\nPlease insert the birthday with following format hh/bb/tttt cth: (25/08/2001)", "Input", "");
		}
		else if(iYear < 1900 || iYear > year) 
		{
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0); Dialog_Show(playerid, "NewCharAge", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Birthday", "Error: Invalid input tahun kelahiran!\nPlease insert the birthday with following format hh/bb/tttt cth: (25/08/2001)", "Input", "");
		}
		else if(iMonth < 1 || iMonth > 12) 
		{
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0); Dialog_Show(playerid, "NewCharAge", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Birthday", "Error: Invalid input bulan kelahiran!\nPlease insert the birthday with following format hh/bb/tttt cth: (25/08/2001)", "Input", "");
		}
		else if(iDay < 1 || iDay > arrMonthDays[iMonth - 1]) 
		{
			PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0); Dialog_Show(playerid, "NewCharAge", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Birthday", "Error: Invalid input tanggal kelahiran!\nPlease insert the birthday with following format hh/bb/tttt cth: (25/08/2001)", "Input", "");
		}
		else 
		{
			strcopy(AccountData[playerid][pBirthday], inputtext);

			static originstring[3528+1];
			for(new x = 0; x < sizeof(_g_originName);x++)
			{
				format(originstring, sizeof(originstring), "%s%s\n", originstring, _g_originName[x]);
			}
			Dialog_Show(playerid, "NewCharOrigin", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Origin", originstring, "Pilih", "");
		}
	}
	else
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharAge", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Birthday", 
		"Error: Tidak dapat dibatalkan!\n\
		Mohon masukkan tanggal lahir karakter!\n\
		Perhatian: Format berupa hh/bb/tttt (cth: 25/08/2001).", "Input", "Batal");
	}
	return 1;
}

Dialog:NewCharOrigin(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		static originstring[3528+1];
		for(new x; x < sizeof(_g_originName); x++)
		{
			format(originstring, sizeof(originstring), "%s%s\n", originstring, _g_originName[x]);
		}
		return Dialog_Show(playerid, "NewCharOrigin", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Origin", originstring, "Pilih", "");
	}

	if(listitem == -1 || listitem > sizeof(_g_originName) - 1)
	{
		strcopy(AccountData[playerid][pOrigin], _g_originName[0]);
	}
	else
	{
		strcopy(AccountData[playerid][pOrigin], _g_originName[listitem]);
	}

	Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", "Please insert your body height (cm)!", "Input", "");
	return 1;
}

Dialog:NewCharHeight(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", 
		"Error: Tidak dapat dibatalkan!\n\
		Mohon masukkan Body Height (cm) karakter!\n\
		Perhatian: Format hanya berupa angka satuan cm (cth: 169).", "Input", "");
		return 1;
	}

	if(isnull(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", "Error: Tidak dapat dikosongkan!", "Input", "");
		return 1;
	}
	if(!IsNumericEx(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", "Error: Masukkan hanya angka!", "Input", "");
		return 1;
	}
	if(strval(inputtext) > 200)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", "Error: Tidak bisa lebih dari 200 cm!", "Input", "");
		return 1;
	}
	if(strval(inputtext) < 140)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharHeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Height (cm)", "Error: Tidak bisa di bawah 140 cm!", "Input", "");
		return 1;
	}
	AccountData[playerid][pBodyHeight] = strval(inputtext);
	Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", "Masukkan berat badan karakter (kg)!", "Input", "");
	return 1;
}

Dialog:NewCharWeight(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", 
		"Error: Tidak dapat dibatalkan!\n\
		Mohon masukkan Body Weight (kg) karakter!\n\
		Perhatian: Format hanya berupa angka satuan kg (cth: 75).", "Input", "Batal");
		return 1;
	}

	if(isnull(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", "Error: Tidak dapat dikosongkan!", "Input", "");
		return 1;
	}
	if(!IsNumericEx(inputtext))
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", "Error: Masukkan hanya angka!", "Input", "");
		return 1;
	}
	if(strval(inputtext) > 100)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", "Error: Tidak bisa lebih dari 100 kg!", "Input", "");
		return 1;
	}
	if(strval(inputtext) < 40)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		Dialog_Show(playerid, "NewCharWeight", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Body Weight (kg)", "Error: Tidak bisa di bawah 40 kg!", "Input", "");
		return 1;
	}
	AccountData[playerid][pBodyWeight] = strval(inputtext);
	Dialog_Show(playerid, "NewCharGender", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Jenis Kelamin", "Laki-Laki\n"GRAY"Perempuan", "Pilih", "");
	return 1;
}

Dialog:SpawnSelectPD(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		ShowPlayerSpawnSelection(playerid);
		return 1;
	}

	switch(listitem)
	{
		case 0: //SAMSAT
		{
			AccountData[playerid][pInDoor] = -1;
			AccountData[playerid][pInHouse] = -1;
			AccountData[playerid][pInBiz] = -1;
			AccountData[playerid][pInRusun] = -1;
			AVC_PConnected[playerid] = true;

			SetPlayerVirtualWorldEx(playerid, 0);
			SetPlayerInteriorEx(playerid, 0);
			AccountData[playerid][pPos][0] = 1015.6490;
			AccountData[playerid][pPos][1] = 2369.1287;
			AccountData[playerid][pPos][2] = 10.8203;
			AccountData[playerid][pPos][3] = 36.9737;
			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], 1015.6490,2369.1287,10.8203,36.9737, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			TogglePlayerSpectating(playerid, false);
			SetCameraBehindPlayer(playerid);
			Anticheat[playerid][acImmunity] = gettime() + 5;
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			GameTextForPlayer(playerid, "Memuat Object...", 6500, 3);
		}
		case 1: //coming soon
		{
			AccountData[playerid][pInDoor] = -1;
			AccountData[playerid][pInHouse] = -1;
			AccountData[playerid][pInBiz] = -1;
			AccountData[playerid][pInRusun] = -1;
			AVC_PConnected[playerid] = true;

			SetPlayerVirtualWorldEx(playerid, 0);
			SetPlayerInteriorEx(playerid, 0);
			AccountData[playerid][pPos][0] = 1015.6490;
			AccountData[playerid][pPos][1] = 2369.1287;
			AccountData[playerid][pPos][2] = 10.8203;
			AccountData[playerid][pPos][3] = 36.9737;
			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], 1015.6490,2369.1287,10.8203,36.9737, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			TogglePlayerSpectating(playerid, false);
			SetCameraBehindPlayer(playerid);
			Anticheat[playerid][acImmunity] = gettime() + 5;
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			GameTextForPlayer(playerid, "Memuat Object...", 6500, 3);
		}
	}
	return 1;
}


CSGetSpawnPoint(idx, &Float:x, &Float:y, &Float:z, &Float:a)
{
	if(idx == 1) { x = 364.7811; y = -2012.7539; z = 7.8359; a = 269.3952; return 1; }
	if(idx == 2) { x = 2794.6418; y = 1300.8049; z = 10.8984; a = 185.6623; return 1; }
	if(idx == 3) { x = -1987.0912; y = 137.9899; z = 27.5391; a = 81.7118; return 1; }
	return 0;
}

CSSpawnCamTarget(playerid, idx, &Float:x, &Float:y, &Float:z)
{
	if(idx == 0) { x = AirportLSSpawn[0][0]; y = AirportLSSpawn[0][1]; z = AirportLSSpawn[0][2]; return 1; }
	if(idx == 4)
	{
		x = AccountData[playerid][pPos][0];
		y = AccountData[playerid][pPos][1];
		z = AccountData[playerid][pPos][2];
		return 1;
	}
	new Float:a;
	return CSGetSpawnPoint(idx, x, y, z, a);
}

CSPreviewSpawnCamera(playerid, idx, dur)
{
	new Float:tx, Float:ty, Float:tz;
	if(!CSSpawnCamTarget(playerid, idx, tx, ty, tz)) return 0;

	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, CS_VW_BASE + playerid);

	new Float:fo = 150.0, Float:fh = 220.0, Float:no = 30.0, Float:nh = 40.0;
	SetPlayerCameraPos(playerid, tx - fo, ty - fo, tz + fh);
	SetPlayerCameraLookAt(playerid, tx, ty, tz);
	InterpolateCameraPos(playerid, tx - fo, ty - fo, tz + fh, tx - no, ty - no, tz + nh, dur, CAMERA_MOVE);
	InterpolateCameraLookAt(playerid, tx, ty, tz, tx, ty, tz, dur, CAMERA_MOVE);
	return 1;
}

CSSpawnAtPoint(playerid, idx)
{
	new Float:x, Float:y, Float:z, Float:a;
	if(!CSGetSpawnPoint(idx, x, y, z, a)) return 0;

	AccountData[playerid][pInDoor] = -1;
	AccountData[playerid][pInHouse] = -1;
	AccountData[playerid][pInBiz] = -1;
	AccountData[playerid][pInRusun] = -1;
	AVC_PConnected[playerid] = true;

	SetPlayerVirtualWorldEx(playerid, 0);
	SetPlayerInteriorEx(playerid, 0);

	AccountData[playerid][pPos][0] = x;
	AccountData[playerid][pPos][1] = y;
	AccountData[playerid][pPos][2] = z;
	AccountData[playerid][pPos][3] = a;
	SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], x, y, z, a, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
	TogglePlayerSpectating(playerid, false);
	SetCameraBehindPlayer(playerid);
	Anticheat[playerid][acImmunity] = gettime() + 5;
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
	return 1;
}

SpawnSelectionHandle(playerid, response, listitem)
{
	if(!response)
	{
		AccountData[playerid][pInDoor] = -1;
		AccountData[playerid][pInHouse] = -1;
		AccountData[playerid][pInBiz] = -1;
		AccountData[playerid][pInRusun] = -1;
		AVC_PConnected[playerid] = true;

		SetPlayerVirtualWorldEx(playerid, 0);
		SetPlayerInteriorEx(playerid, 0);
		
		new rand = random(sizeof(AirportLSSpawn));
		AccountData[playerid][pPos][0] = AirportLSSpawn[rand][0];
		AccountData[playerid][pPos][1] = AirportLSSpawn[rand][1];
		AccountData[playerid][pPos][2] = AirportLSSpawn[rand][2];
		AccountData[playerid][pPos][3] = AirportLSSpawn[rand][3];
		SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AirportLSSpawn[rand][0], AirportLSSpawn[rand][1], AirportLSSpawn[rand][2], AirportLSSpawn[rand][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
		TogglePlayerSpectating(playerid, false);
		Anticheat[playerid][acImmunity] = gettime() + 5;
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
		return 1;
	}

	switch(listitem)
	{
		case 0: //bandara
		{
			AccountData[playerid][pInDoor] = -1;
			AccountData[playerid][pInHouse] = -1;
			AccountData[playerid][pInBiz] = -1;
			AccountData[playerid][pInRusun] = -1;
			AVC_PConnected[playerid] = true;

			SetPlayerVirtualWorldEx(playerid, 0);
			SetPlayerInteriorEx(playerid, 0);
			
			new rand = random(sizeof(AirportLSSpawn));
			AccountData[playerid][pPos][0] = AirportLSSpawn[rand][0];
			AccountData[playerid][pPos][1] = AirportLSSpawn[rand][1];
			AccountData[playerid][pPos][2] = AirportLSSpawn[rand][2];
			AccountData[playerid][pPos][3] = AirportLSSpawn[rand][3];
			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AirportLSSpawn[rand][0], AirportLSSpawn[rand][1], AirportLSSpawn[rand][2], AirportLSSpawn[rand][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			TogglePlayerSpectating(playerid, false);
			SetCameraBehindPlayer(playerid);
			Anticheat[playerid][acImmunity] = gettime() + 5;
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
		}
		case 1: //carnaval
		{
			CSSpawnAtPoint(playerid, 1);
		}
		case 2: //lv station
		{
			CSSpawnAtPoint(playerid, 2);
		}
		case 3: //sf station
		{
			CSSpawnAtPoint(playerid, 3);
		}
		case 4:
		{
			AVC_PConnected[playerid] = true;

			SetPlayerVirtualWorldEx(playerid, AccountData[playerid][pWorld]);
			SetPlayerInteriorEx(playerid, AccountData[playerid][pInterior]);
			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AccountData[playerid][pPos][0], AccountData[playerid][pPos][1], AccountData[playerid][pPos][2], 0.0, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			TogglePlayerSpectating(playerid, false);
			SetCameraBehindPlayer(playerid);
			Anticheat[playerid][acImmunity] = gettime() + 5;
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
		}
	}
	return 1;
}

Dialog:SpawnSelection(playerid, response, listitem, inputtext[])
{
	return SpawnSelectionHandle(playerid, response, listitem);
}

Dialog:SelectionRegSpawn(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pInDoor] = -1;
		AccountData[playerid][pInHouse] = -1;
		AccountData[playerid][pInBiz] = -1;
		AccountData[playerid][pInRusun] = -1;
		AVC_PConnected[playerid] = true;
		AccountData[playerid][IsLoggedIn] = true;

		SetPlayerVirtualWorldEx(playerid, 0);
		SetPlayerInteriorEx(playerid, 0);

		new rand = random(sizeof(AirportLSSpawn));
		AccountData[playerid][pPos][0] = AirportLSSpawn[rand][0];
		AccountData[playerid][pPos][1] = AirportLSSpawn[rand][1];
		AccountData[playerid][pPos][2] = AirportLSSpawn[rand][2];
		AccountData[playerid][pPos][3] = AirportLSSpawn[rand][3];
		SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AirportLSSpawn[rand][0], AirportLSSpawn[rand][1], AirportLSSpawn[rand][2], AirportLSSpawn[rand][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
		TogglePlayerSpectating(playerid, false);
		Anticheat[playerid][acImmunity] = gettime() + 5;
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
		return 1;
	}

	switch(listitem)
	{
		case 0: //airport
		{
			AccountData[playerid][pInDoor] = -1;
			AccountData[playerid][pInHouse] = -1;
			AccountData[playerid][pInBiz] = -1;
			AccountData[playerid][pInRusun] = -1;
			AVC_PConnected[playerid] = true;
			AccountData[playerid][IsLoggedIn] = true;

			SetPlayerVirtualWorldEx(playerid, 0);
			SetPlayerInteriorEx(playerid, 0);
			
			new rand = random(sizeof(AirportLSSpawn));
			AccountData[playerid][pPos][0] = AirportLSSpawn[rand][0];
			AccountData[playerid][pPos][1] = AirportLSSpawn[rand][1];
			AccountData[playerid][pPos][2] = AirportLSSpawn[rand][2];
			AccountData[playerid][pPos][3] = AirportLSSpawn[rand][3];
			SetSpawnInfo(playerid, NO_TEAM, AccountData[playerid][pSkin], AirportLSSpawn[rand][0], AirportLSSpawn[rand][1], AirportLSSpawn[rand][2], AirportLSSpawn[rand][3], WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
			TogglePlayerSpectating(playerid, false);
			SetCameraBehindPlayer(playerid);
			Anticheat[playerid][acImmunity] = gettime() + 5;
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			GameTextForPlayer(playerid, "Memuat Objek...", 6500, 3);
		}
	}
	return 1;
}

Dialog:NewCharGender(playerid, response, listitem, inputtext[])
{
	if(!response)
		return Dialog_Show(playerid, "NewCharGender", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Jenis Kelamin", "Laki-Laki\n"GRAY"Perempuan", "Pilih", "");

	switch(listitem)
	{
		case 0:
		{
			static randmodel;
			randmodel = __g_RandomSkinMale[random(sizeof(__g_RandomSkinMale))];
			AccountData[playerid][pGender] = 1;
			AccountData[playerid][pSkin] = randmodel;
			SetPlayerHealthEx(playerid, 100.0);
			SetPlayerArmourEx(playerid, 0.0);
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan karakter berhasil dilakukan!");

			SetPlayerCameraPos(playerid, 642.535644, -2237.217285, 143.806137);
			SetPlayerCameraLookAt(playerid, 523.445556, -1929.099853, 0.045935);
			InterpolateCameraPos(playerid,642.535644, -2237.217285, 143.806137, 523.445556, -1929.099853, 143.806137,50000,CAMERA_MOVE);

			Dialog_Show(playerid, "SelectionRegSpawn", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pilih Lokasi Spawn", 
			"Titik spawn\tDetail\tLokasi\n\
			Los Santos International Airport\tAnda spawn di bandara\tLos Santos (LS)", "Pilih", "");
		}
		case 1:
		{
			static randmodel;
			randmodel = __g_RandomSkinFemale[random(sizeof(__g_RandomSkinFemale))];
			AccountData[playerid][pGender] = 2;
			AccountData[playerid][pSkin] = randmodel;
			SetPlayerHealthEx(playerid, 100.0);
			SetPlayerArmourEx(playerid, 0.0);
			SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan karakter berhasil dilakukan!");

			SetPlayerCameraPos(playerid, 642.535644, -2237.217285, 143.806137);
			SetPlayerCameraLookAt(playerid, 523.445556, -1929.099853, 0.045935);
			InterpolateCameraPos(playerid,642.535644, -2237.217285, 143.806137, 523.445556, -1929.099853, 143.806137,50000,CAMERA_MOVE);
			
			Dialog_Show(playerid, "SelectionRegSpawn", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Pilih Lokasi Spawn", 
			"Titik spawn\tDetail\tLokasi\n\
			Los Santos International Airport\tAnda spawn di bandara\tLos Santos (LS)", "Pilih", "");
		}
	}
	return 1;
}


Dialog:VendingDrink(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(listitem < 0 || listitem > 1) return 1;

	if(AccountData[playerid][pMoney] < 200) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
	AccountData[playerid][pTempValue] = listitem;
	Dialog_Show(playerid, "VendingDrinkConfirm", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Vending Menu", 
	"Anda akan membeli minuman dari vending machine seharga "DARKGREEN"$200.50/pcs\n\
	"YELLOW"(Mohon masukkan berapa banyak yang ingin dibeli):", "Beli", "Batal");
	return 1;
}

Dialog:VendingDrinkConfirm(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(isnull(inputtext))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");

	if(!IsNumericEx(inputtext))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");

	if(strval(inputtext) < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

	if(AccountData[playerid][pTempValue] < 0 || AccountData[playerid][pTempValue] > 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");

	static pricing;
	pricing = strval(inputtext) * 200;

	if(AccountData[playerid][pMoney] < RoundNegativeToPositive(pricing)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
	if(AccountData[playerid][pTempValue] == 0)
	{
		static Float:countingtotalweight;
		countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Cola"))/1000;
		if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

		TakePlayerMoneyEx(playerid, pricing);

		Inventory_Add(playerid, "Cola", 2647, strval(inputtext));

		ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(pricing)), 1212, 4);
		ShowItemBox(playerid, "Cola", sprintf("Received %dx", strval(inputtext)), 2647, 5);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membeli ~b~%d cola ~l~seharga ~r~$%s.", strval(inputtext), FormatMoney(pricing)));
	}
	else
	{
		static Float:countingtotalweight;
		countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Sprunk"))/1000;
		if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

		TakePlayerMoneyEx(playerid, pricing);

		Inventory_Add(playerid, "Sprunk", 2601, strval(inputtext));

		ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(pricing)), 1212, 4);
		ShowItemBox(playerid, "Sprunk", sprintf("Received %dx", strval(inputtext)), 2601, 5);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membeli ~b~%d sprunk ~l~seharga ~r~$%s.", strval(inputtext), FormatMoney(pricing)));
	}
	PlayerPlaySound(playerid, 42600, 0.0, 0.0, 0.0);
	return 1;
}

Dialog:VendingSnack(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(listitem < 0 || listitem > 1) return 1;

	if(AccountData[playerid][pMoney] < 200) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
	AccountData[playerid][pTempValue] = listitem;
	Dialog_Show(playerid, "VendingSnackConfirm", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Vending Menu", 
	"Anda akan membeli snack dari vending machine seharga "DARKGREEN"$200.50/pcs\n\
	"YELLOW"(Mohon masukkan berapa banyak yang ingin dibeli):", "Beli", "Batal");
	return 1;
}

Dialog:VendingSnackConfirm(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(isnull(inputtext))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");

	if(!IsNumericEx(inputtext))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");

	if(strval(inputtext) < 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

	if(AccountData[playerid][pTempValue] < 0 || AccountData[playerid][pTempValue] > 1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");

	static pricing;
	pricing = strval(inputtext) * 200;

	if(AccountData[playerid][pMoney] < RoundNegativeToPositive(pricing)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
	if(AccountData[playerid][pTempValue] == 0)
	{
		static Float:countingtotalweight;
		countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Snack"))/1000;
		if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

		TakePlayerMoneyEx(playerid, pricing);

		Inventory_Add(playerid, "Snack", 19565, strval(inputtext));

		ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(pricing)), 1212, 4);
		ShowItemBox(playerid, "Snack", sprintf("Received %dx", strval(inputtext)), 19565, 5);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membeli ~b~%d snack ~l~seharga ~r~$%s.", strval(inputtext), FormatMoney(pricing)));
	}
	else
	{
		static Float:countingtotalweight;
		countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Cereal"))/1000;
		if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

		TakePlayerMoneyEx(playerid, pricing);

		Inventory_Add(playerid, "Cereal", 19562, strval(inputtext));

		ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(pricing)), 1212, 4);
		ShowItemBox(playerid, "Cereal", sprintf("Received %dx", strval(inputtext)), 19562, 5);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil membeli ~b~%d cereal ~l~seharga ~r~$%s.", strval(inputtext), FormatMoney(pricing)));
	}
	PlayerPlaySound(playerid, 42601, 0.0, 0.0, 0.0);
	return 1;
}


Dialog:AmmunationCatalog(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	if(AccountData[playerid][pLevel] < 5) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mencapai setidaknya level 5 karakter!");
	if(!AccountData[playerid][pFirearmLic]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Kartu Izin Senjata Api!");

	switch(listitem)
	{
		case 0: //katana
		{
			if(AccountData[playerid][pMoney] < 46500) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 46500);

			GivePlayerWeaponEx(playerid, 8, 1, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $46,500x", 1212, 4);
			ShowItemBox(playerid, "Katana", "Received 1x", 339, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 1: //Colt 45
		{
			if(AccountData[playerid][pMoney] < 155000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 155000);

			GivePlayerWeaponEx(playerid, 22, 250, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $155,000x", 1212, 4);
			ShowItemBox(playerid, "Colt-45", "Received 1x", 346, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 2: //Silenced Pistol
		{
			if(AccountData[playerid][pMoney] < 155000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 155000);

			GivePlayerWeaponEx(playerid, 23, 250, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $155,000x", 1212, 4);
			ShowItemBox(playerid, "SLC Pistol", "Received 1x", 347, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 3: //Desert Eagle
		{
			if(AccountData[playerid][pMoney] < 180000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 180000);

			GivePlayerWeaponEx(playerid, 24, 250, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $180.000x", 1212, 4);
			ShowItemBox(playerid, "Desert Eagle", "Received 1x", 348, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 4: //Shotgun
		{
			if(AccountData[playerid][pMoney] < 285000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 285000);

			GivePlayerWeaponEx(playerid, 25, 350, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $285.000x", 1212, 4);
			ShowItemBox(playerid, "Shotgun", "Received 1x", 349, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 5: //Uzi
		{
			if(AccountData[playerid][pMoney] < 267000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 267000);

			GivePlayerWeaponEx(playerid, 28, 500, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $267.000x", 1212, 4);
			ShowItemBox(playerid, "Uzi", "Received 1x", 352, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 6: //MP5
		{
			if(AccountData[playerid][pMoney] < 426000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 426000);

			GivePlayerWeaponEx(playerid, 29, 500, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $426.000x", 1212, 4);
			ShowItemBox(playerid, "MP-5", "Received 1x", 353, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
		case 7: //Tec 9
		{
			if(AccountData[playerid][pMoney] < 267000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");

			TakePlayerMoneyEx(playerid, 267000);

			GivePlayerWeaponEx(playerid, 32, 500, WEAPON_TYPE_PLAYER);
			ShowItemBox(playerid, "Cash", "Removed $267.000x", 1212, 4);
			ShowItemBox(playerid, "Tec-9", "Received 1x", 372, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Transaksi berhasil dilakukan.");
		}
	}
	return 1;
}


Dialog:JobFarmerBuySeeds(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	AccountData[playerid][pTempValue] = listitem;
	switch(listitem)
	{
		case 0: //cabe
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsConfirm", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Cabai", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Cabai "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
		case 1: //tebu
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsConfirm", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Tebu", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Tebu "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
		case 2: //padi
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsConfirm", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Padi", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Padi "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
	}
	return 1;
}

Dialog:JobFarmerBuyFSeeds(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	AccountData[playerid][pTempValue] = listitem;
	switch(listitem)
	{
		case 0: //Strawberry
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsFC", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Strawberry", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Strawberry "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
		case 1: //Jeruk
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsFC", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Jeruk", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Jeruk "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
		case 2: //Anggur
		{
			Dialog_Show(playerid, "JobFarmerBuySeedsFC", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bibit Anggur", 
			""WHITE"Anda akan membeli "YELLOW"Bibit Anggur "WHITE"seharga "GREEN"$40/bibit\n\
			"YELLOW"(Masukkan berapa banyak bibit yang ingin anda beli):", "Input", "Batal");
		}
	}
	return 1;
}

Dialog:JobFarmerBuySeedsConfirm(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempValue] = -1;
		return 1;
	}

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");
	if(strval(inputtext) < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

	static rumusharga;
	switch(AccountData[playerid][pTempValue])
	{
		case 0: //cabe
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Cabai"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Cabai", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Cabai", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
		case 1: //tebu
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Tebu"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Tebu", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Tebu", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
		case 2: //padi
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Padi"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Padi", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Padi", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
	}
	AccountData[playerid][pTempValue] = -1;
	return 1;
}

Dialog:JobFarmerBuySeedsFC(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempValue] = -1;
		return 1;
	}

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");
	if(strval(inputtext) < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah tidak valid!");

	static rumusharga;
	switch(AccountData[playerid][pTempValue])
	{
		case 0: //cabe
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Strawberry"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Strawberry", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Strawberry", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
		case 1: //tebu
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Jeruk"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Jeruk", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Jeruk", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
		case 2: //padi
		{
			rumusharga = strval(inputtext) * 40;

			if(AccountData[playerid][pMoney] < RoundNegativeToPositive(rumusharga)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
	
			new Float:countingtotalweight;
			countingtotalweight = GetTotalWeightFloat(playerid) + float(strval(inputtext) * GetItemWeight("Bibit Anggur"))/1000;
			if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

			TakePlayerMoneyEx(playerid, rumusharga);
			Inventory_Add(playerid, "Bibit Anggur", 2663, strval(inputtext));
			ShowItemBox(playerid, "Cash", sprintf("Removed $%sx", FormatMoney(rumusharga)), 1212, 5);
			ShowItemBox(playerid, "Bibit Anggur", sprintf("Received %dx", strval(inputtext)), 2663, 6);
		}
	}
	AccountData[playerid][pTempValue] = -1;
	return 1;
}

Dialog:VehicleInsurance(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih kendaraan untuk ditebus!");
	static id;
	id = ReturnVehicleIDInsuranced(playerid, listitem);
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih kendaraan untuk ditebus!");

	if(AccountData[playerid][pMoney] < 3500) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki uang yang cukup!");
	if(PlayerVehicle[id][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaaan ini bukan milik anda!");


	PlayerVehicle[id][pVehParked] = -1;
	PlayerVehicle[id][pVehFamGarage] = -1;
	PlayerVehicle[id][pVehHouseGarage] = -1;
	PlayerVehicle[id][pVehInsuranced] = false;
	PlayerVehicle[id][pVehTireLocked] = false;

	PlayerVehicle[id][pVehPos][0] = 668.1179;
	PlayerVehicle[id][pVehPos][1] = -546.0861;
	PlayerVehicle[id][pVehPos][2] = 15.9922;
	PlayerVehicle[id][pVehPos][3] = 268.9484;
	
	PlayerVehicle[id][pVehFuel] = 30;
	PlayerVehicle[id][pVehHealth] = 650.0;
	PlayerVehicle[id][pVehDamage][0] = 0;
	PlayerVehicle[id][pVehDamage][1] = 0;
	PlayerVehicle[id][pVehDamage][2] = 0;
	PlayerVehicle[id][pVehDamage][3] = 0;
	PlayerVehicle[id][pVehWorld] = 0;
	PlayerVehicle[id][pVehInterior] = 0;

	TakePlayerMoneyEx(playerid, 3500);
	ShowItemBox(playerid, "Cash", "Removed $3,500x", 1212, 5);
	
	OnPlayerVehicleRespawn(id);

	SetTimerEx("ForcePlayerHopInVehicle", 1500, false, "idd", playerid, PlayerVehicle[id][pVehPhysic], 0);

	static string[144];
	mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_vehicles` SET `PVeh_Parked` = -1, `PVeh_Insuranced` = 0 WHERE `id` = %d", PlayerVehicle[id][pVehID]);
	mysql_pquery(g_SQL, string);
	return 1;
}

Dialog:VehicleTrunk(playerid, response, listitem, inputtext[])
{
	if(!response)
		return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0:
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");
		
			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan trunk kendaraan anda!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini seang terkunci!");

			if(IsPlayerHunting[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus keluar dari mode berburu rusa sebelum akses holster");

			SwitchVehicleBoot(vehid, true);

			foreach(new carid : PvtVehicles)
			{
				if(vehid == PlayerVehicle[carid][pVehPhysic])
				{
					if(PlayerVehicle[carid][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang dalam kondisi tirelockedd!");

					AccountData[playerid][pTempVehIterID] = carid;
					AccountData[playerid][pMenuShowed] = true;
					RadialDialogShow(playerid, "VehicleHoslter", DIALOG_STYLE_LIST, sprintf("Holster %s", PlayerVehicle[carid][pVehPlate]), "Simpan Senjata\n"GRAY"Ambil Senjata", "Pilih", "Batal");
				}
			}
		}
		case 1:
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");
	
			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat trunk kendaraan!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			switch (GetTrunkStatus(vehid))
			{
				case false:
				{
					SwitchVehicleBoot(vehid, true);
				}
				case true:
				{
					SwitchVehicleBoot(vehid, false);
				}
			}
		}
		case 2:
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

			if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING || pInSpecMode[playerid] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat trunk kendaraan!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			if(CountPlayerTrunked(vehid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Trunk ini telah diisi orang lain!");
			
			GetPlayerHealth(playerid, AccountData[playerid][pHealth]);
			if(AccountData[playerid][pHasArmor])
			{
				GetPlayerArmour(playerid, AccountData[playerid][pArmor]);
			}
			else
			{
				AccountData[playerid][pArmor] = 0.0;
			}

			SavingVehID[playerid] = vehid;
			pInSpecMode[playerid] = 2;
			TogglePlayerSpectating(playerid, true);
			PlayerSpectateVehicle(playerid, vehid);

			SendClientMessage(playerid, -1, "Anda sekarang masuk di dalam trunk, gunakan "YELLOW"/out "WHITE"untuk keluar.");

			PlayerPlaySound(playerid, 12200, 0, 0, 0);
		}
		case 3:
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

			if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING || pInSpecMode[playerid] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat trunk kendaraan!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			if(CountPlayerTrunked(vehid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Trunk ini telah diisi orang lain!");

			new frmxt[522], count = 0;

			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 3.2)) 
			{
				if (i % 2 == 0) {
					format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count == 0) 
			{
				PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
				return RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Masukkan ke Trunk", "Tidak ada pemain terdekat!", "Tutup", "");
			}

			RadialDialogShow(playerid, "VehicleForceTrunk", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Masukkan ke Trunk", frmxt, "Pilih", "Batal");
		}
		case 4:
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berjalan kaki!");

			if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING || pInSpecMode[playerid] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

			new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
			if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");

			if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat trunk kendaraan!");

			if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");

			if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");

			new frmxt[522], count = 0;

			foreach(new i : Player) if(i != playerid) if((pInSpecMode[i] == 2 || pInSpecMode[i] == 3) && SavingVehID[i] == vehid) 
			{
				if (i % 2 == 0) {
					format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count == 0) 
			{
				PlayerPlaySound(playerid, 5206, 0.0, 0.0, 0.0);
				return RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Keluarkan dari Trunk", "Tidak ada player di dalam trunk!", "Tutup", "");
			}

			RadialDialogShow(playerid, "VehicleForceUntrunk", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Keluarkan dari Trunk", frmxt, "Pilih", "Batal");
		}
	}
	return 1;
}

Dialog:VehicleForceTrunk(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain terdekat!");

	new id = NearestUser[playerid][listitem];
	if(id == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain terdekat!");
	
	if(!IsPlayerConnected(id)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, id, 3.2)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");
	
	if(GetPlayerState(id) == PLAYER_STATE_SPECTATING) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(pInSpecMode[id] == 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah di dalam trunk!");

	new vehid = GetNearestVehicleToPlayer(playerid, 4.0, false);
	if(vehid == INVALID_VEHICLE_ID) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada kendaraan di dekat anda!");
	if(!IsPlayerNearBoot(playerid, vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus berada di dekat trunk kendaraan!");
	if(IsABike(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak memiliki trunk!");
	if(VehicleCore[vehid][vCoreLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sedang terkunci!");
	
	if(CountPlayerTrunked(vehid) >= 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Trunk ini telah diisi orang lain!");

	GetPlayerHealth(id, AccountData[id][pHealth]);
	if(AccountData[id][pHasArmor])
	{
		GetPlayerArmour(id, AccountData[id][pArmor]);
	}
	else
	{
		AccountData[id][pArmor] = 0.0;
	}

	SavingVehID[id] = vehid;
	pInSpecMode[id] = 3;
	TogglePlayerSpectating(id, true);
	PlayerSpectateVehicle(id, vehid);

	PlayerPlaySound(id, 12200, 0, 0, 0);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasukkan pemain tersebut!");

	SendClientMessageEx(id, -1, "Anda telah di-masukkan ke trunk oleh "YELLOW"%s [%s] (ID: %d)", AccountData[playerid][pName], AccountData[playerid][pUCP], playerid);

	for(new x; x < 100; x++)
	{
		NearestUser[playerid][x] = INVALID_PLAYER_ID;
	}
	return 1;
}

Dialog:VehicleForceUntrunk(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain di dalam trunk!");

	new otherid = NearestUser[playerid][listitem];
	if(otherid == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pemain di dalam trunk!");
	
	if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!AccountData[otherid][pSpawned]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut belum spawn!");
	if(pInSpecMode[otherid] != 2 && pInSpecMode[otherid] != 3) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak sedang dimasukkan ke trunk!");

	new vid = SavingVehID[otherid];
	if(!IsValidVehicle(vid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada/tidak valid!");

	PlayerSpectatePlayer(otherid, INVALID_PLAYER_ID);
	PlayerSpectateVehicle(otherid, INVALID_VEHICLE_ID);

	GetVehicleBoot(vid, AccountData[otherid][pPos][0], AccountData[otherid][pPos][1], AccountData[otherid][pPos][2]);

	AccountData[otherid][pInterior] = GetVehicleInterior(vid);
	AccountData[otherid][pWorld] = GetVehicleVirtualWorld(vid);

	SetSpawnInfo(otherid, NO_TEAM, AccountData[otherid][pSkin], AccountData[otherid][pPos][0], AccountData[otherid][pPos][1], AccountData[otherid][pPos][2], 180.0, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
	TogglePlayerSpectating(otherid, false);

	SavingVehID[otherid] = INVALID_VEHICLE_ID;
	pInSpecMode[otherid] = 0;

	ShowTDN(otherid, NOTIFICATION_WARNING, "Anda telah ditendang dari trunk kendaraan.");
	ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah mengeluarkan Pemain tersebut dari trunk kendaraan.");

	PlayerPlaySound(otherid, 12200, 0, 0, 0);

	for(new x; x < 100; x++)
	{
		NearestUser[playerid][x] = INVALID_PLAYER_ID;
	}
	return 1;
}

Dialog:VehicleFind(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	Dialog_Show(playerid, "VehicleTrack", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Track Veh", ""WHITE"Pencarian kendaraan\n"YELLOW"(Masukkan VID kendaraan yang ingin dicari):", "Input", "Batal");
	return 1;
}

Dialog:VehicleTrack(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	static Float:posisiX, Float:posisiY, Float:posisiZ,
		carid;
	
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");

	carid = strval(inputtext);
	
	if(!IsValidVehicle(carid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak terspawn!");

	foreach(new veh : PvtVehicles)
	{
		if(PlayerVehicle[veh][pVehPhysic] == carid)
		{
			if(PlayerVehicle[veh][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID kendaraan tersebut bukan milik anda!");

			AccountData[playerid][pUsingGPS] = true;

			if(DestroyDynamicRaceCP(AccountData[playerid][pGPSCP]))
				AccountData[playerid][pGPSCP] = STREAMER_TAG_RACE_CP: INVALID_STREAMER_ID;

			GetVehiclePos(carid, posisiX, posisiY, posisiZ);
			AccountData[playerid][pGPSCP] = CreateDynamicRaceCP(1, posisiX, posisiY, posisiZ, posisiX, posisiY, posisiZ, 3.5, 0, 0, playerid, 10000.00, -1, 0);
			SendClientMessageEx(playerid, -1, "%s milikmu berada di %s, ikutilah tanda yang telah diberikan.", GetVehicleModelName(PlayerVehicle[veh][pVehModelID]), GetLocation(posisiX, posisiY, posisiZ));
		}
	}
	return 1;
}

Dialog:VehicleSelling(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");

	static vid, string[358];
	vid = strval(inputtext);
	if(!IsValidVehicle(vid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak terspawn!");

	foreach(new pv : PvtVehicles)
	{
		if(PlayerVehicle[pv][pVehPhysic] == vid)
		{
			if(PlayerVehicle[pv][pVehOwnerID] != AccountData[playerid][pID]) return ShowTDN(playerid, NOTIFICATION_ERROR, "ID kendaraan tersebut bukan milik anda!");
			if(!strcmp(PlayerVehicle[pv][pVehPlate], "-", false)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak memiliki plat!");
			if(PlayerVehicle[pv][pVehRental] > -1 || PlayerVehicle[pv][pVehRentTime] > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan rental tidak dapat dijual!");
			if(PlayerVehicle[pv][pVehTireLocked]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Ban kendaraan tersebut sedang dikunci!");
			
			static Float:pricing;
			pricing = GetVehiclePrice(PlayerVehicle[pv][pVehModelID]) * 0.15;
			GivePlayerMoneyEx(playerid, floatround(pricing));
			
			SIM(playerid, ""WHITE"Kendaraan tersebut laku seharga $%s", FormatMoney(floatround(pricing)));

			if(Iter_Contains(Vehicle, PlayerVehicle[pv][pVehPhysic]))
			{
				SetVehicleNeonLights(PlayerVehicle[pv][pVehPhysic], false, PlayerVehicle[pv][pVehNeon], 0);
			}
			DestroyVehicle(PlayerVehicle[pv][pVehPhysic]);
			PlayerVehicle[pv][pVehHandbraked] = false;

			mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `vehicle_bagasi` WHERE `Veh_DBID`=%d", PlayerVehicle[pv][pVehID]);
			mysql_pquery(g_SQL, string);
			mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `vehicle_holster` WHERE `Veh_DBID`=%d", PlayerVehicle[pv][pVehID]);
			mysql_pquery(g_SQL, string);
			mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `player_vehicles` WHERE `id` = %d", PlayerVehicle[pv][pVehID]);
			mysql_pquery(g_SQL, string);
			mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `vtoys` WHERE `Veh_DBID`=%d", PlayerVehicle[pv][pVehID]);
			mysql_pquery(g_SQL, string);

			for(new x; x < 6; x++)
			{
				vtData[pv][x][vtoy_modelid] = 0;
				vtData[pv][x][vtoy_text][0] = EOS;
				strcopy(vtData[pv][x][vtoy_font], "Arial");
				vtData[pv][x][vtoy_fontsize] = 11;
				vtData[pv][x][vtoy_fontcolor][0] = 255;
				vtData[pv][x][vtoy_fontcolor][1] = 0;
				vtData[pv][x][vtoy_fontcolor][2] = 0;
				vtData[pv][x][vtoy_fontcolor][3] = 0;
				vtData[pv][x][vtoy_fontcolor][4] = 0;
				vtData[pv][x][vtoy_objectcolor][0] = 255;
				vtData[pv][x][vtoy_objectcolor][1] = 0;
				vtData[pv][x][vtoy_objectcolor][2] = 0;
				vtData[pv][x][vtoy_objectcolor][3] = 0;
				vtData[pv][x][vtoy_objectcolor][4] = 0;
				vtData[pv][x][vtoy_x] = 0.0;
				vtData[pv][x][vtoy_y] = 0.0;
				vtData[pv][x][vtoy_z] = 0.0;
				vtData[pv][x][vtoy_rx] = 0.0;
				vtData[pv][x][vtoy_ry] = 0.0;
				vtData[pv][x][vtoy_rz] = 0.0;
			}

			for(new x; x < MAX_BAGASI_ITEMS; x++)
			{
				VehicleBagasi[pv][x][vehicleBagasiExists] = false;
				VehicleBagasi[pv][x][vehicleBagasiID] = 0;
				VehicleBagasi[pv][x][vehicleBagasiVDBID] = 0;
				VehicleBagasi[pv][x][vehicleBagasiTemp][0] = EOS;
				VehicleBagasi[pv][x][vehicleBagasiModel] = 0;
				VehicleBagasi[pv][x][vehicleBagasiQuant] = 0;
			}

			for(new z; z < 3; z++)
			{
				VehicleHolster[pv][vHolsterTaken][z] = false;
				VehicleHolster[pv][vHolsterID][z] = -1;
				VehicleHolster[pv][vHolsterWeaponID][z] = 0;
				VehicleHolster[pv][vHolsterWeaponAmmo][z] = 0;
			}

			Iter_Remove(PvtVehicles, pv);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menjual kendaraan tersebut");
		}
	}
	return 1;
}

Dialog:ToggleSettings(playerid, response, listitem, inputtext[])
{
	static string[512];
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //pm
		{
			switch(ToggleInfo[playerid][TogPM])
			{
				case false:
				{
					ToggleInfo[playerid][TogPM] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogPM` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Private Message ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogPM] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogPM` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Private Message ~r~tidak aktif.");
				}
			}
		}
		case 1: //global ooc
		{
			switch(ToggleInfo[playerid][TogGOOC])
			{
				case false:
				{
					ToggleInfo[playerid][TogGOOC] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogGOOC` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Global OOC Messages ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogGOOC] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogGOOC` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Global OOC Messages ~r~tidak aktif.");
				}
			}
		}
		case 2: //TogLogin
		{
			switch(ToggleInfo[playerid][TogLogin])
			{
				case false:
				{
					ToggleInfo[playerid][TogLogin] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogLogin` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Login Messages ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogLogin] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogLogin` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Login Messages ~r~tidak aktif.");
				}
			}
		}
		case 3: //TogLevel
		{
			switch(ToggleInfo[playerid][TogLevel])
			{
				case false:
				{
					ToggleInfo[playerid][TogLevel] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogLevel` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Level Up Messages ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogLevel] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogLevel` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Level Up Messages ~g~tidak aktif.");
				}
			}
		}
		case 4: //TogAdv
		{
			switch(ToggleInfo[playerid][TogAdv])
			{
				case false:
				{
					ToggleInfo[playerid][TogAdv] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogAdv` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Advertisement Messages ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogAdv] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogAdv` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Advertisement Messages ~g~tidak aktif.");
				}
			}
		}
		case 5: //TogAdmCmd
		{
			switch(ToggleInfo[playerid][TogAdmCmd])
			{
				case false:
				{
					ToggleInfo[playerid][TogAdmCmd] = true;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogAdmCmd` = 1 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Admin Command Messages ~g~aktif.");
				}
				case true:
				{
					ToggleInfo[playerid][TogAdmCmd] = false;
					mysql_format(g_SQL, string, sizeof(string), "UPDATE `player_characters` SET `Char_TogAdmCmd` = 0 WHERE `pID` = %d", AccountData[playerid][pID]);
					mysql_pquery(g_SQL, string);

					ShowTDN(playerid, NOTIFICATION_INFO, "Admin Command Messages ~g~tidak aktif.");
				}
			}
		}
		// case 6: //toggle money cent dot
		// 		case false:

		// 		case true:

		case 6: //TogBroadcast
		{
			switch(ToggleInfo[playerid][TogBroadcast])
			{
				case false:
				{
					ToggleInfo[playerid][TogBroadcast] = true;
					ShowTDN(playerid, NOTIFICATION_INFO, "Broadcast status ~g~aktif.");

					CallRemoteFunction("UpdatePlayerListeningCast", "id", playerid, 1);
				}
				case true:
				{
					ToggleInfo[playerid][TogBroadcast] = false;
					ShowTDN(playerid, NOTIFICATION_INFO, "Broadcast status ~r~tidak aktif.");

					CallRemoteFunction("UpdatePlayerListeningCast", "id", playerid, 0);
				}
			}
		}
	}
	return 1;
}

Dialog:QueueAsks(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(listitem == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih pertanyaan!");
	
	static
		id,
		otherid;

	id = PlayerListitem[playerid][listitem];

	if(Iter_Contains(Asks, id))
    {
		otherid = AskData[id][askPlayer];

		static tstr[64], lstr[512 + 512];

		if(!IsPlayerConnected(otherid))
		{
			Ask_Remove(id);
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah keluar dari server!");
		}

		AccountData[playerid][pTempSQLFactMemberID] = id;

		format(tstr, sizeof(tstr), "Ask ID: #%d", id);
		format(lstr,sizeof(lstr),""WHITE"Nama Pemain: "YELLOW"%s\n"WHITE"Nama UCP: "YELLOW"%s\n"WHITE"Pertanyaan: "CYAN"%s\n"WHITE"Jawaban: "GREEN"(input below)", AccountData[otherid][pName], AccountData[otherid][pUCP], AskData[id][askText]);
		Dialog_Show(playerid, "AnswerAsks", DIALOG_STYLE_INPUT,tstr,lstr,"Jawab","Tutup");
	}
	return 1;
}

Dialog:AnswerAsks(playerid, response, listitem, inputtext[])
{
	static string[1524], counting, id;
	counting = 0;
	id = AccountData[playerid][pTempSQLFactMemberID];
	if(!response)
	{
		format(string, sizeof(string), "#ID\tDetail Pemain\tPertanyaan\n");

		foreach(new i : Asks)
		{
			if(strlen(AskData[i][askText]) > 64)
				format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%.64s...\n", string, i, AccountData[AskData[i][askPlayer]][pName], AccountData[AskData[i][askPlayer]][pUCP], AskData[i][askPlayer], AskData[i][askText]);
			else
				format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%s\n", string, i, AccountData[AskData[i][askPlayer]][pName], AccountData[AskData[i][askPlayer]][pUCP], AskData[i][askPlayer], AskData[i][askText]);

			if(counting < (200)) PlayerListitem[playerid][counting++] = i;
		}

		if(counting == 0)
			ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada daftar pertanyaan!");
		else
			Dialog_Show(playerid, "QueueAsks", DIALOG_STYLE_TABLIST_HEADERS,""NEXVORIN"Nexvorin Roleplay "WHITE"- Daftar Asks",string,"Cek","Tutup");
		return 1;
	}

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");

	if(!IsPlayerConnected(AskData[id][askPlayer]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah keluar dari server!");

	if(strfind(inputtext, "%", true) != -1 || strfind(inputtext, "#", true) != -1)  return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat memasukkan tanda persen!");

	AccountData[AskData[id][askPlayer]][pAskTime] = 0;
	SendStaffMessage(X11_YELLOW, "(Jawab #%d) %s menjawab %s (%d)", id, AccountData[playerid][pAdminname], AccountData[AskData[id][askPlayer]][pName], AskData[id][askPlayer]);
    SendStaffMessage(X11_YELLOW, "> %s", inputtext);
	SendClientMessageEx(AskData[id][askPlayer], X11_YELLOW, "(Jawaban) %s telah menjawab pertanyaan yang anda ajukan.", AccountData[playerid][pAdminname]);
    ShowMessageTD(AskData[id][askPlayer], X11_YELLOW, "ADMIN", inputtext);
	Ask_Remove(id);

	format(string, sizeof(string), "#ID\tDetail Pemain\tPertanyaan\n");

	foreach(new i : Asks)
	{
		if(strlen(AskData[i][askText]) > 64)
			format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%.64s...\n", string, i, AccountData[AskData[i][askPlayer]][pName], AccountData[AskData[i][askPlayer]][pUCP], AskData[i][askPlayer], AskData[i][askText]);
		else
			format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%s\n", string, i, AccountData[AskData[i][askPlayer]][pName], AccountData[AskData[i][askPlayer]][pUCP], AskData[i][askPlayer], AskData[i][askText]);

		if(counting < (200)) PlayerListitem[playerid][counting++] = i;
	}

	if(counting == 0)
		ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada daftar pertanyaan!");
	else
		Dialog_Show(playerid, "QueueAsks", DIALOG_STYLE_TABLIST_HEADERS,""NEXVORIN"Nexvorin Roleplay "WHITE"- Daftar Asks",string,"Cek","Tutup");
	return 1;
}

Dialog:QueueReports(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(listitem == -1)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih laporan!");

	static id, otherid;
	id = PlayerListitem[playerid][listitem];
	otherid = ReportData[id][rPlayer];

	static tstr[64], lstr[512 + 512];

	if(!IsPlayerConnected(otherid))
	{
		Report_Remove(id);
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah keluar dari server!");
	}

	AccountData[playerid][pTempSQLFactMemberID] = id;
	
	format(tstr, sizeof(tstr), "Report ID: #%d", id);
	format(lstr,sizeof(lstr),""WHITE"Nama Pemain: "YELLOW"%s\n"WHITE"Nama UCP: "YELLOW"%s\n"WHITE"Laporan: "ORANGERED"%s", AccountData[otherid][pName], AccountData[otherid][pUCP], ReportData[id][rText]);
	Dialog_Show(playerid, "RespondReports", DIALOG_STYLE_INPUT,tstr,lstr, "Jawab", "Tutup");
	return 1;
}

Dialog:RespondReports(playerid, response, listitem, inputtext[])
{
	static string[1524], counting, id;
	counting = 0;
	id = AccountData[playerid][pTempSQLFactMemberID];
	if(!response) 
	{
		format(string,sizeof(string),"#ID\tDetail Pemain\tLaporan\n");
		foreach(new i : Reports)
		{
			if(strlen(ReportData[i][rText]) > 64)
				format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%.64s...\n", string, i, AccountData[ReportData[i][rPlayer]][pName], AccountData[ReportData[i][rPlayer]][pUCP], ReportData[i][rPlayer], ReportData[i][rText]);
			else
				format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%s\n", string, i, AccountData[ReportData[i][rPlayer]][pName], AccountData[ReportData[i][rPlayer]][pUCP], ReportData[i][rPlayer], ReportData[i][rText]);

			if(counting < (200)) PlayerListitem[playerid][counting++] = i;
		}

		if(counting == 0)
			ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada daftar laporan!");
		else
			Dialog_Show(playerid, "QueueReports", DIALOG_STYLE_TABLIST_HEADERS,""NEXVORIN"Nexvorin Roleplay "WHITE"- Daftar Reports",string,"Cek","Tutup");
		return 1;
	}

	if(!IsPlayerConnected(ReportData[id][rPlayer])) 
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut telah keluar dari server!");
	
	if(strfind(inputtext, "%", true) != -1 || strfind(inputtext, "#", true) != -1)  return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat memasukkan tanda persen!");
	
	AccountData[ReportData[id][rPlayer]][pReportTime] = 0;
	SendStaffMessage(X11_RED, "(Respon #%d) %s telah menanggapi laporan %s (%d)", id, AccountData[playerid][pAdminname], AccountData[ReportData[id][rPlayer]][pName], ReportData[id][rPlayer]);
	SendClientMessageEx(ReportData[id][rPlayer], X11_RED, "(Report) %s telah menanggapi laporan anda.", AccountData[playerid][pAdminname]);
	if(!isnull(inputtext))
	{
		ShowMessageTD(ReportData[id][rPlayer], X11_RED, "ADMIN", inputtext);
	}
	Report_Remove(id);

	format(string,sizeof(string),"#ID\tDetail Pemain\tLaporan\n");

	foreach(new i : Reports)
	{
		if(strlen(ReportData[i][rText]) > 64)
			format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%.64s...\n", string, i, AccountData[ReportData[i][rPlayer]][pName], AccountData[ReportData[i][rPlayer]][pUCP], ReportData[i][rPlayer], ReportData[i][rText]);
		else
			format(string,sizeof(string), "%s#%d\t%s [%s] (%d)\t%s\n", string, i, AccountData[ReportData[i][rPlayer]][pName], AccountData[ReportData[i][rPlayer]][pUCP], ReportData[i][rPlayer], ReportData[i][rText]);

		if(counting < (200)) PlayerListitem[playerid][counting++] = i;
	}

	if(counting == 0)
		ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada daftar laporan!");
	else
		Dialog_Show(playerid, "QueueReports", DIALOG_STYLE_TABLIST_HEADERS,""NEXVORIN"Nexvorin Roleplay "WHITE"- Daftar Reports",string,"Cek","Tutup");
	return 1;
}

Dialog:GunEditBone(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		EditingWeapon[playerid] = 0;
		return 1;
	}
	if(listitem == -1 || listitem > 17)
	{
		EditingWeapon[playerid] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid bone ID, mohon pilih ulang!");
	}
	static weaponid, weaponname[18], string[1254];
	weaponid = EditingWeapon[playerid];

	if(GetPlayerWeaponEx(playerid) != weaponid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak meemgang senjata tersebut!");

	GetWeaponName(WEAPON:weaponid, weaponname, sizeof(weaponname));
	new enum_index = GetWeaponIndex(weaponid);
	GunEdit[playerid][enum_index][Bone] = listitem + 1;

	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil mengganti bone untuk senjata %s.", weaponname));
	
	mysql_format(g_SQL, string, sizeof(string), "UPDATE `gunpos` SET `PosX_0` = '%.3f', `PosY_0` = '%.3f', `PosZ_0` = '%.3f', `RotX_0` = '%.3f', `RotY_0` = '%.3f', `RotZ_0` = '%.3f', `Bone_0` = %d, `Hidden_0` = %d, `Tint_0` = %d, `PosX_1` = '%.3f', `PosY_1` = '%.3f', `PosZ_1` = '%.3f', `RotX_1` = '%.3f', `RotY_1` = '%.3f', `RotZ_1` = '%.3f', `Bone_1` = %d, `Hidden_1` = %d, `Tint_1` = %d, \
	`PosX_2` = '%.3f', `PosY_2` = '%.3f', `PosZ_2` = '%.3f', `RotX_2` = '%.3f', `RotY_2` = '%.3f', `RotZ_2` = '%.3f', `Bone_2` = %d, `Hidden_2` = %d, `Tint_2` = %d, `PosX_3` = '%.3f', `PosY_3` = '%.3f', `PosZ_3` = '%.3f', `RotX_3` = '%.3f', `RotY_3` = '%.3f', `RotZ_3` = '%.3f', `Bone_3` = %d, `Hidden_3` = %d, `Tint_3` = %d, \
	`PosX_4` = '%.3f', `PosY_4` = '%.3f', `PosZ_4` = '%.3f', `RotX_4` = '%.3f', `RotY_4` = '%.3f', `RotZ_4` = '%.3f', `Bone_4` = %d, `Hidden_4` = %d, `Tint_4` = %d WHERE `Owner` = %d", GunEdit[playerid][0][Position][0], GunEdit[playerid][0][Position][1], GunEdit[playerid][0][Position][2], GunEdit[playerid][0][Position][3], GunEdit[playerid][0][Position][4], GunEdit[playerid][0][Position][5], GunEdit[playerid][0][Bone], GunEdit[playerid][0][Hidden], GunEdit[playerid][0][WeaponTint],
	GunEdit[playerid][1][Position][0], GunEdit[playerid][1][Position][1], GunEdit[playerid][1][Position][2], GunEdit[playerid][1][Position][3], GunEdit[playerid][1][Position][4], GunEdit[playerid][1][Position][5], GunEdit[playerid][1][Bone], GunEdit[playerid][1][Hidden], GunEdit[playerid][1][WeaponTint],
	GunEdit[playerid][2][Position][0], GunEdit[playerid][2][Position][1], GunEdit[playerid][2][Position][2], GunEdit[playerid][2][Position][3], GunEdit[playerid][2][Position][4], GunEdit[playerid][2][Position][5], GunEdit[playerid][2][Bone], GunEdit[playerid][2][Hidden], GunEdit[playerid][2][WeaponTint],
	GunEdit[playerid][3][Position][0], GunEdit[playerid][3][Position][1], GunEdit[playerid][3][Position][2], GunEdit[playerid][3][Position][3], GunEdit[playerid][3][Position][4], GunEdit[playerid][3][Position][5], GunEdit[playerid][3][Bone], GunEdit[playerid][3][Hidden], GunEdit[playerid][3][WeaponTint],
	GunEdit[playerid][4][Position][0], GunEdit[playerid][4][Position][1], GunEdit[playerid][4][Position][2], GunEdit[playerid][4][Position][3], GunEdit[playerid][4][Position][4], GunEdit[playerid][4][Position][5], GunEdit[playerid][4][Bone], GunEdit[playerid][4][Hidden], GunEdit[playerid][4][WeaponTint], AccountData[playerid][pID]);
	mysql_pquery(g_SQL, string);

	EditingWeapon[playerid] = 0;
	return 1;
}

Dialog:GunEditTint(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		EditingWeapon[playerid] = 0;
		return 1;
	}
	
	if(listitem < 0 || listitem > 11)
	{
		EditingWeapon[playerid] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih warna apapun!");
	}

	static weaponid, weaponname[18];
	weaponid = EditingWeapon[playerid];

	if(GetPlayerWeaponEx(playerid) != weaponid) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak meemgang senjata tersebut!");

	GetWeaponName(WEAPON:weaponid, weaponname, sizeof(weaponname));
	new enum_index = GetWeaponIndex(weaponid);

	EditingWeapon[playerid] = 0;
	GunEdit[playerid][enum_index][WeaponTint] = listitem;
	SetWeapons(playerid);

	static string[1254];
	mysql_format(g_SQL, string, sizeof(string), "UPDATE `gunpos` SET `PosX_0` = '%.3f', `PosY_0` = '%.3f', `PosZ_0` = '%.3f', `RotX_0` = '%.3f', `RotY_0` = '%.3f', `RotZ_0` = '%.3f', `Bone_0` = %d, `Hidden_0` = %d, `Tint_0` = %d, `PosX_1` = '%.3f', `PosY_1` = '%.3f', `PosZ_1` = '%.3f', `RotX_1` = '%.3f', `RotY_1` = '%.3f', `RotZ_1` = '%.3f', `Bone_1` = %d, `Hidden_1` = %d, `Tint_1` = %d, \
	`PosX_2` = '%.3f', `PosY_2` = '%.3f', `PosZ_2` = '%.3f', `RotX_2` = '%.3f', `RotY_2` = '%.3f', `RotZ_2` = '%.3f', `Bone_2` = %d, `Hidden_2` = %d, `Tint_2` = %d, `PosX_3` = '%.3f', `PosY_3` = '%.3f', `PosZ_3` = '%.3f', `RotX_3` = '%.3f', `RotY_3` = '%.3f', `RotZ_3` = '%.3f', `Bone_3` = %d, `Hidden_3` = %d, `Tint_3` = %d, \
	`PosX_4` = '%.3f', `PosY_4` = '%.3f', `PosZ_4` = '%.3f', `RotX_4` = '%.3f', `RotY_4` = '%.3f', `RotZ_4` = '%.3f', `Bone_4` = %d, `Hidden_4` = %d, `Tint_4` = %d WHERE `Owner` = %d", GunEdit[playerid][0][Position][0], GunEdit[playerid][0][Position][1], GunEdit[playerid][0][Position][2], GunEdit[playerid][0][Position][3], GunEdit[playerid][0][Position][4], GunEdit[playerid][0][Position][5], GunEdit[playerid][0][Bone], GunEdit[playerid][0][Hidden], GunEdit[playerid][0][WeaponTint],
	GunEdit[playerid][1][Position][0], GunEdit[playerid][1][Position][1], GunEdit[playerid][1][Position][2], GunEdit[playerid][1][Position][3], GunEdit[playerid][1][Position][4], GunEdit[playerid][1][Position][5], GunEdit[playerid][1][Bone], GunEdit[playerid][1][Hidden], GunEdit[playerid][1][WeaponTint],
	GunEdit[playerid][2][Position][0], GunEdit[playerid][2][Position][1], GunEdit[playerid][2][Position][2], GunEdit[playerid][2][Position][3], GunEdit[playerid][2][Position][4], GunEdit[playerid][2][Position][5], GunEdit[playerid][2][Bone], GunEdit[playerid][2][Hidden], GunEdit[playerid][2][WeaponTint],
	GunEdit[playerid][3][Position][0], GunEdit[playerid][3][Position][1], GunEdit[playerid][3][Position][2], GunEdit[playerid][3][Position][3], GunEdit[playerid][3][Position][4], GunEdit[playerid][3][Position][5], GunEdit[playerid][3][Bone], GunEdit[playerid][3][Hidden], GunEdit[playerid][3][WeaponTint],
	GunEdit[playerid][4][Position][0], GunEdit[playerid][4][Position][1], GunEdit[playerid][4][Position][2], GunEdit[playerid][4][Position][3], GunEdit[playerid][4][Position][4], GunEdit[playerid][4][Position][5], GunEdit[playerid][4][Bone], GunEdit[playerid][4][Hidden], GunEdit[playerid][4][WeaponTint], AccountData[playerid][pID]);
	mysql_pquery(g_SQL, string);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil mengganti warna senjata %s.", weaponname));
	return 1;
}

Dialog:SidejobMowing(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		RemovePlayerFromVehicle(playerid);
		SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	if(!GetEngineStatus(SavingVehID[playerid]) && !AccountData[playerid][pTurningEngine])
	{
		AccountData[playerid][pTurningEngine] = true;
		SetTimerEx("EngineStatus", 2000, false, "id", playerid, SavingVehID[playerid]);
	}
	StartMowingSidejob(playerid);
	return 1;
}

Dialog:SidejobSweeper(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		RemovePlayerFromVehicle(playerid);
		SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	if(!GetEngineStatus(SavingVehID[playerid]) && !AccountData[playerid][pTurningEngine])
	{
		AccountData[playerid][pTurningEngine] = true;
		SetTimerEx("EngineStatus", 2000, false, "id", playerid, SavingVehID[playerid]);
	}
	StartSweeperSidejob(playerid);
	return 1;
}

Dialog:SidejobForklift(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		RemovePlayerFromVehicle(playerid);
		SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	if(!GetEngineStatus(SavingVehID[playerid]) && !AccountData[playerid][pTurningEngine])
	{
		AccountData[playerid][pTurningEngine] = true;
		SetTimerEx("EngineStatus", 2000, false, "id", playerid, SavingVehID[playerid]);
	}
	StartForkliftSidejob(playerid);
	return 1;
}

Dialog:SidejobTrashCollector(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
		RemovePlayerFromVehicle(playerid);
		SetTimerEx("RespawnPV", 1500, false, "d", SavingVehID[playerid]);
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	if(!GetEngineStatus(SavingVehID[playerid]) && !AccountData[playerid][pTurningEngine])
	{
		AccountData[playerid][pTurningEngine] = true;
		SetTimerEx("EngineStatus", 2000, false, "id", playerid, SavingVehID[playerid]);
	}
	StartTrashCollectorSidejob(playerid);
	return 1;
}

Dialog:MakeVehPlate(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");

	new carid = strval(inputtext);
	
	if(!IsValidVehicle(carid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak terspawn!");

	foreach(new veh : PvtVehicles)
	{
		if(PlayerVehicle[veh][pVehPhysic] == carid)
		{
			if(strcmp(PlayerVehicle[veh][pVehPlate], "-", false))
				return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut sudah memiliki plat!");

			new	tmswk[64],
				query[212],
				xd1 = random(sizeof(g_Alphabet)),
				xd2 = random(sizeof(g_Alphabet)),
				xd3 = random(sizeof(g_Alphabet));

			format(tmswk, sizeof(tmswk), "BK %d%d%d%d %s%s%s", random(10), random(10), random(10), random(10), g_Alphabet[xd1], g_Alphabet[xd2], g_Alphabet[xd3]);
			mysql_format(g_SQL, query, sizeof(query), "SELECT `PVeh_Plate` FROM `player_vehicles` WHERE `PVeh_Plate`='%e'", tmswk);
			mysql_pquery(g_SQL, query, "MakeNewPlateCreate", "ids", playerid, veh, tmswk);
		}
	}
	return 1;
}

// Bagasi
Dialog:VehicleStorage(playerid, response, listitem, inputtext[])
{
	if(AccountData[playerid][pTempVehIterID] == -1) 
	{
		AccountData[playerid][pMenuShowed] = false;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek bagasi!");
	}

	static vehid;
	vehid = AccountData[playerid][pTempVehIterID];

	if(!response) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return 1;
	}

	if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada di dalam server!");
	}

	if(!IsPlayerNearVehicle(playerid, PlayerVehicle[vehid][pVehPhysic], 3.5)) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dekat dengan anda!");
	}

	switch(listitem)
	{
		case 0: //deposit
		{
			new string[1218], count;
			count = 0;
			format(string, sizeof(string), "Nama Item\tJumlah\tBerat (%.3f/%d kg)\n", GetBagasiTotalWeightFloat(vehid), GetVehicleWeight(PlayerVehicle[vehid][pVehModelID]));
			for(new index; index < MAX_INVENTORY; index++)
			{
				if(InventoryData[playerid][index][invExists])
				{
					for(new i; i < sizeof(g_aInventoryItems); i ++) if (!strcmp(g_aInventoryItems[i][e_InventoryItem], InventoryData[playerid][index][invItem], true))
					{
						if (i % 2 == 0) {
							format(string, sizeof(string), "%s"WHITE"%s\t"WHITE"%d\t"WHITE"-\n", string, InventoryData[playerid][index][invItem], InventoryData[playerid][index][invQuantity]);
						} else {
							format(string, sizeof(string), "%s"GRAY"%s\t"GRAY"%d\t"GRAY"-\n", string, InventoryData[playerid][index][invItem], InventoryData[playerid][index][invQuantity]);
						}
						if(count < (200)) PlayerListitem[playerid][count++] = index;
					}
				}
			}

			if(count == 0)
			{
				RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
				"Anda tidak memiliki barang yang dapat disimpan!", "Tutup", "");
			}
			else
			{
				RadialDialogShow(playerid, "VehicleStorageDeposit", DIALOG_STYLE_TABLIST_HEADERS, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), string, "Pilih", "Batal");
			}
		}
		case 1: //withdraw
		{
			index_pagination[playerid] = 0;
			Vehicle_ShowBagasi(playerid, vehid);
		}
	}
	return 1;
}

Dialog:VehicleStorageDeposit(playerid, response, listitem, inputtext[])
{
	if(AccountData[playerid][pTempVehIterID] == -1) 
	{
		AccountData[playerid][pMenuShowed] = false;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek bagasi!");
	}
	static vehid;
	vehid = AccountData[playerid][pTempVehIterID];

	if(!response) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return 1;
	}

	if(listitem == -1)
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");
	}

	if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada di dalam server!");
	}

	if(!IsPlayerNearVehicle(playerid, PlayerVehicle[vehid][pVehPhysic], 3.5)) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dekat dengan anda!");
	}

	AccountData[playerid][pTempValue] = listitem;

	if(!strcmp(InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], "Changename Card")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat menyimpan Changename Card ke penyimpanan manapun!");
	if(!strcmp(InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], "Hunt Ammo"))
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

	static string[528];
	format(string, sizeof(string), ""WHITE"Anda akan menyimpan item:\nNama: "CYAN"%s\n"WHITE"Jumlah di tas: "YELLOW"%d\n"WHITE"Mohon masukkan jumlah yang ingin disimpan:", InventoryData[playerid][PlayerListitem[playerid][listitem]][invItem], InventoryData[playerid][PlayerListitem[playerid][listitem]][invQuantity]);
	Dialog_Show(playerid, "VehicleStorageIn", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
	string, "Input", "Batal");
	return 1;
}

Dialog:VehicleStorageIn(playerid, response, listitem, inputtext[])
{
	if(AccountData[playerid][pTempVehIterID] == -1) 
	{
		AccountData[playerid][pMenuShowed] = false;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek bagasi!");
	}
	
	static vehid;
	vehid = AccountData[playerid][pTempVehIterID];

	if(!response) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		AccountData[playerid][pTempValue] = -1;
		return 1;
	}

	if(AccountData[playerid][pTempValue] == -1)
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		AccountData[playerid][pTempValue] = -1;
		ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
		return 1;
	}

	if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		AccountData[playerid][pTempValue] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada di dalam server!");
	}

	if(!IsPlayerNearVehicle(playerid, PlayerVehicle[vehid][pVehPhysic], 3.5)) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		AccountData[playerid][pTempValue] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dekat dengan anda!");
	}
	
	static string[1028], id;
	id = AccountData[playerid][pTempValue];

	if(isnull(inputtext)) 
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan menyimpan item:\nNama: "CYAN"%s\n"WHITE"Jumlah di tas: "YELLOW"%d\n"WHITE"Error: Tidak dapat dikosongkan!\nPlease enter the quantity you want to store:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
		Dialog_Show(playerid, "VehicleStorageIn", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	if(!IsNumericEx(inputtext))
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan menyimpan item:\nNama: "CYAN"%s\n"WHITE"Jumlah di tas: "YELLOW"%d\n"WHITE"Error: Please enter only numbers!\nPlease enter the quantity you want to store:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
		Dialog_Show(playerid, "VehicleStorageIn", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	if(strval(inputtext) < 1 || strval(inputtext) > InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity])
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan menyimpan item:\nNama: "CYAN"%s\n"WHITE"Jumlah di tas: "YELLOW"%d\n"WHITE"Error: Jumlah tidak valid!\nPlease enter the quantity you want to store:", InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invQuantity]);
		Dialog_Show(playerid, "VehicleStorageIn", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	static quantity;
	quantity = strval(inputtext);
	
	SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);

	static Float:countingtotalweight;
	countingtotalweight = GetBagasiTotalWeightFloat(vehid) + float(quantity * GetItemWeight(InventoryData[playerid][PlayerListitem[playerid][id]][invItem]))/1000;
	if(countingtotalweight > GetVehicleWeight(PlayerVehicle[vehid][pVehModelID])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bagasi anda telah penuh!");

	SendRPMeAboveHead(playerid, sprintf("Menyimpan %dx %s ke dalam bagasi %s.", quantity, InventoryData[playerid][PlayerListitem[playerid][id]][invItem], GetVehicleModelName(PlayerVehicle[vehid][pVehModelID])));

	mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `vehicle_bagasi` WHERE `Veh_DBID`=%d AND `Item` = '%e'", PlayerVehicle[vehid][pVehID], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
	mysql_query(g_SQL, string);

	static rows;
	rows = cache_num_rows();
	if(rows > 0)
	{
		for(new x; x < MAX_BAGASI_ITEMS; ++x)
		{
			if(VehicleBagasi[vehid][x][vehicleBagasiExists] && VehicleBagasi[vehid][x][vehicleBagasiVDBID] == PlayerVehicle[vehid][pVehID] && !strcmp(VehicleBagasi[vehid][x][vehicleBagasiTemp], InventoryData[playerid][PlayerListitem[playerid][id]][invItem], true))
			{
				VehicleBagasi[vehid][x][vehicleBagasiQuant] += quantity;
			}
		}
		mysql_format(g_SQL, string, sizeof(string), "UPDATE `vehicle_bagasi` SET `Quantity` = `Quantity` + %d WHERE `Veh_DBID` = %d AND `Item` = '%e'", quantity, PlayerVehicle[vehid][pVehID], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
		mysql_pquery(g_SQL, string);

		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menyimpan item tersebut.");
	}
	else
	{
		for(new x; x < MAX_BAGASI_ITEMS; ++x)
		{
			if(!VehicleBagasi[vehid][x][vehicleBagasiExists]) 
			{
				VehicleBagasi[vehid][x][vehicleBagasiExists] = true;
				VehicleBagasi[vehid][x][vehicleBagasiVDBID] =  PlayerVehicle[vehid][pVehID];
				strcopy(VehicleBagasi[vehid][x][vehicleBagasiTemp], InventoryData[playerid][PlayerListitem[playerid][id]][invItem]);
				VehicleBagasi[vehid][x][vehicleBagasiModel] = InventoryData[playerid][PlayerListitem[playerid][id]][invModel];
				VehicleBagasi[vehid][x][vehicleBagasiQuant] = quantity;

				mysql_format(g_SQL, string, sizeof(string), "INSERT INTO `vehicle_bagasi` SET `Veh_DBID`=%d, `Item`='%e', `Model`=%d, `Quantity`=%d", PlayerVehicle[vehid][pVehID], InventoryData[playerid][PlayerListitem[playerid][id]][invItem], InventoryData[playerid][PlayerListitem[playerid][id]][invModel], quantity);
				mysql_pquery(g_SQL, string, "OnBagasiDeposited", "iid", playerid, vehid, x);

				break;
			}
		}
	}
	AccountData[playerid][pTempVehIterID] = -1;
	ShowItemBox(playerid, InventoryData[playerid][PlayerListitem[playerid][id]][invItem], sprintf("Removed %dx", quantity), InventoryData[playerid][PlayerListitem[playerid][id]][invModel], 5);
	Inventory_Remove(playerid, InventoryData[playerid][PlayerListitem[playerid][id]][invItem], quantity);
	return 1;
}

Dialog:VehicleStorageWithdraw(playerid, response, listitem, inputtext[])
{
    if (AccountData[playerid][pTempVehIterID] == -1) 
    {
        AccountData[playerid][pMenuShowed] = false;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek bagasi!");
    }

    static vehid;
    vehid = AccountData[playerid][pTempVehIterID];

    if (!response) 
    {
        AccountData[playerid][pMenuShowed] = false;
        SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
        AccountData[playerid][pTempVehIterID] = -1;
        return 1;
    }

    if (listitem == -1) 
    {
        AccountData[playerid][pMenuShowed] = false;
        SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
        AccountData[playerid][pTempVehIterID] = -1;
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
    }

    if (!strcmp(inputtext, ">> Selanjutnya", true)) 
    {
        index_pagination[playerid]++;
        Vehicle_ShowBagasi(playerid, vehid);
    } 
    else if (!strcmp(inputtext, "<< Sebelumnya", true)) 
    {
        index_pagination[playerid]--;
        if (index_pagination[playerid] < 0) {
            index_pagination[playerid] = 0;
        }
        Vehicle_ShowBagasi(playerid, vehid);
    }
    else 
    {
        if (PlayerListitem[playerid][listitem] == -1) 
        {
            AccountData[playerid][pMenuShowed] = false;
            SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
            AccountData[playerid][pTempVehIterID] = -1;
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
        }

		AccountData[playerid][pTempValue] = listitem;
		
        static string[528];
        format(string, sizeof(string), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Mohon masukkan berapa jumlah yang ingin diambil:", VehicleBagasi[vehid][PlayerListitem[playerid][listitem]][vehicleBagasiTemp], VehicleBagasi[vehid][PlayerListitem[playerid][listitem]][vehicleBagasiQuant]);
        Dialog_Show(playerid, "VehicleStorageOut", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
        string, "Input", "Batal");
    }

    return 1;
}

Dialog:VehicleStorageOut(playerid, response, listitem, inputtext[])
{
	if(AccountData[playerid][pTempVehIterID] == -1) 
	{
		AccountData[playerid][pMenuShowed] = false;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak sedang mengecek bagasi!");
	}

	static vehid;
	vehid = AccountData[playerid][pTempVehIterID];

	if(!response) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return 1;
	}

	if(!IsValidVehicle(PlayerVehicle[vehid][pVehPhysic]))
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak ada di dalam server!");
	}

	if(!IsPlayerNearVehicle(playerid, PlayerVehicle[vehid][pVehPhysic], 3.5)) 
	{
		AccountData[playerid][pMenuShowed] = false;
		SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);
		AccountData[playerid][pTempVehIterID] = -1;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tersebut tidak dekat dengan anda!");
	}

	static string[512], id;
	id = AccountData[playerid][pTempValue];
	if(isnull(inputtext)) 
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Error: Tidak dapat dikosongkan!\nPlease enter the quantity you want to retrieve:", VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant]);
		Dialog_Show(playerid, "VehicleStorageOut", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	if(!IsNumericEx(inputtext))
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Error: Please enter only numbers!\nPlease enter the quantity you want to retrieve:", VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant]);
		Dialog_Show(playerid, "VehicleStorageOut", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	if(strval(inputtext) < 1 || strval(inputtext) > VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant])
	{
		AccountData[playerid][pMenuShowed] = true;
		format(string, sizeof(string), ""WHITE"Anda akan mengambil item:\nNama: "CYAN"%s\n"WHITE"Jumlah tersimpan: "YELLOW"%d\n"WHITE"Error: Jumlah tidak valid!\nPlease enter the quantity you want to retrieve:", VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant]);
		Dialog_Show(playerid, "VehicleStorageOut", DIALOG_STYLE_INPUT, sprintf("Bagasi Kendaraan "YELLOW"%s "NEXVORIN"- %s", GetVehicleModelName(PlayerVehicle[vehid][pVehModelID]), PlayerVehicle[vehid][pVehPlate]), 
		string, "Input", "Batal");
		return 1;
	}

	static quantity;
	quantity = strval(inputtext);

	SwitchVehicleBoot(PlayerVehicle[vehid][pVehPhysic], false);

	static Float:countingtotalweight;
	countingtotalweight = GetTotalWeightFloat(playerid) + float(quantity * GetItemWeight(VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp]))/1000;
	if(countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");

	SendRPMeAboveHead(playerid, sprintf("Mengambil %dx %s dari bagasi %s.", quantity, VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], GetVehicleModelName(PlayerVehicle[vehid][pVehModelID])));

	if(!strcmp(VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], "Smartphone"))
	{
		mysql_format(g_SQL, string, sizeof(string), "SELECT * FROM `player_phones` WHERE `phoneOwner`=%d", AccountData[playerid][pID]);
		mysql_pquery(g_SQL, string, "OnPlayerBuySmartphone", "i", playerid);
	}
	else
	{
		Inventory_Add(playerid, VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiModel], quantity);
	}

	ShowItemBox(playerid, VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp], sprintf("Received %dx", quantity), VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiModel], 5);

	VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant] -= quantity;
	
	if(VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant] > 0)
	{
		mysql_format(g_SQL, string, sizeof(string), "UPDATE `vehicle_bagasi` SET `Quantity` = %d WHERE `ID`=%d", VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant], VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiID]);
		mysql_pquery(g_SQL, string);
	}
	else
	{
		mysql_format(g_SQL, string, sizeof(string), "DELETE FROM `vehicle_bagasi` WHERE `ID`=%d", VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiID]);
		mysql_pquery(g_SQL, string);

		VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiExists] = false;
		VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiID] = 0;
		VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiTemp][0] = EOS;
		VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiModel] = 0;
		VehicleBagasi[vehid][PlayerListitem[playerid][id]][vehicleBagasiQuant] = 0;
	}
	AccountData[playerid][pMenuShowed] = false;
	AccountData[playerid][pTempVehIterID] = -1;
	return 1;
}

Dialog:EmoteList(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	
	switch(listitem)
	{
		case 0:
		{
			static string[1524];
			if (!strlen(string)) {
				for(new i; i < sizeof(g_AnimDetails); i ++) {
					format(string, sizeof(string), "%s%s\n", string, g_AnimDetails[i][e_AnimationName]);
				}
			}
			return Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Emotes", string, "Tutup", "");
		}
		case 1:
		{
			static string[1524];
			if (!strlen(string)) {
				for(new i; i < sizeof(g_AnimPropDetails); i ++) {
					format(string, sizeof(string), "%s%s\n", string, g_AnimPropDetails[i][e_AnimationPropName]);
				}
			}
			return Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Emotes Property", string, "Tutup", "");
		}
		case 2:
		{
			static string[1524];
			if (!strlen(string)) 
			{
				for(new i; i < sizeof(g_AnimSharedName); i ++) 
				{
					format(string, sizeof(string), "%s%s\n", string, g_AnimSharedName[i]);
				}
			}
			return Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Emotes Shared", string, "Tutup", "");
		}
	}
	return 1;
}

Dialog:CheckWarns(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		Temptargetid[playerid] = INVALID_PLAYER_ID;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih riwayat peringatan apapun!");
	if(Temptargetid[playerid] == INVALID_PLAYER_ID && !IsPlayerConnected(Temptargetid[playerid]) && !AccountData[Temptargetid[playerid]][pSpawned])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");

	static frmxss[512], otherid;
	otherid = Temptargetid[playerid];
	switch(PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnType])
	{
		case 1:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "GREEN"[WARN]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnReason]);
		}
		case 2:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "YELLOW"[JAIL]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnReason]);
		}
		case 3:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "ORANGERED"[BAN]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[otherid][PlayerListitem[playerid][listitem]][warnReason]);
		}
	}
	Dialog_Show(playerid, "CheckWarnsDetail", DIALOG_STYLE_MSGBOX, "Detail Peringatan", frmxss, "Kembali", "");
	return 1;
}

Dialog:CheckMyWarns(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih riwayat peringatan apapun!");
	if(PlayerListitem[playerid][listitem] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih riwayat peringatan apapun!");

	static frmxss[512];
	switch(PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnType])
	{
		case 1:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "GREEN"[WARN]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnReason]);
		}
		case 2:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "YELLOW"[JAIL]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnReason]);
		}
		case 3:
		{
			format(frmxss, sizeof(frmxss), ""WHITE"Penerbit: "RED"%s\n\
			"WHITE"Type: "ORANGERED"[BAN]\n\
			"WHITE"Tanggal: "CYAN"%s\n\
			"WHITE"Alasan:\n\
			"AQUAMARINE"%s",
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnIssuer],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnDateTime],
			PlayerWarning[playerid][PlayerListitem[playerid][listitem]][warnReason]);
		}
	}
	Dialog_Show(playerid, "CheckMyWarnsDetail", DIALOG_STYLE_MSGBOX, "Detail Peringatan", frmxss, "Kembali", "");
	return 1;
}

Dialog:CheckWarnsDetail(playerid, response, listitem, inputtext[])
{
	if(response == 0 || response == 1)
	{
		static dahla[1024], count, otherid;
		count = 0;

		if(Temptargetid[playerid] != INVALID_PLAYER_ID && IsPlayerConnected(Temptargetid[playerid]) && AccountData[Temptargetid[playerid]][pSpawned])
			return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");

		otherid = Temptargetid[playerid];
		format(dahla, sizeof(dahla), "Type\tPenerbit\tTanggal\tAlasan\n");
		for(new id; id < 100; ++id)
		{
			if(PlayerWarning[otherid][id][warnExists] && PlayerWarning[otherid][id][warnOwner] == AccountData[playerid][pID]) 
			{
				switch(PlayerWarning[otherid][id][warnType])
				{
					case 1:
					{
						format(dahla, sizeof(dahla), "%s"GREEN"[WARN]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[otherid][id][warnIssuer], PlayerWarning[otherid][id][warnDate], PlayerWarning[otherid][id][warnReason]);
					}
					case 2:
					{
						format(dahla, sizeof(dahla), "%s"YELLOW"[JAIL]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[otherid][id][warnIssuer], PlayerWarning[otherid][id][warnDate], PlayerWarning[otherid][id][warnReason]);
					}
					case 3:
					{
						format(dahla, sizeof(dahla), "%s"ORANGERED"[BAN]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[otherid][id][warnIssuer], PlayerWarning[otherid][id][warnDate], PlayerWarning[otherid][id][warnReason]);
					}
				}
				if(count < (200)) PlayerListitem[playerid][count++] = id;
			}
		}

		if(count == 0)
		{
			Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, sprintf("Riwayat Peringatan %s", AccountData[otherid][pName]), "Pemain tersebut tidak memiliki riwayat peringatan apapun!", "Tutup", "");
		}
		else
		{
			Dialog_Show(playerid, "CheckWarns", DIALOG_STYLE_TABLIST_HEADERS, sprintf("Riwayat Peringatan %s", AccountData[otherid][pName]), dahla, "Pilih", "Tutup");
		}
	}
	return 1;
}

Dialog:CheckMyWarnsDetail(playerid, response, listitem, inputtext[])
{
	if(response == 0 || response == 1)
	{
		static dahla[1024], count;
		count = 0;
		format(dahla, sizeof(dahla), "Type\tPenerbit\tTanggal\tAlasan\n");
		for(new id; id < 100; ++id)
		{
			if(PlayerWarning[playerid][id][warnExists] && PlayerWarning[playerid][id][warnOwner] == AccountData[playerid][pID]) 
			{
				switch(PlayerWarning[playerid][id][warnType])
				{
					case 1:
					{
						format(dahla, sizeof(dahla), "%s"GREEN"[WARN]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[playerid][id][warnIssuer], PlayerWarning[playerid][id][warnDate], PlayerWarning[playerid][id][warnReason]);
					}
					case 2:
					{
						format(dahla, sizeof(dahla), "%s"YELLOW"[JAIL]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[playerid][id][warnIssuer], PlayerWarning[playerid][id][warnDate], PlayerWarning[playerid][id][warnReason]);
					}
					case 3:
					{
						format(dahla, sizeof(dahla), "%s"ORANGERED"[BAN]\t"WHITE"%s\t%s\t%s\n", dahla, PlayerWarning[playerid][id][warnIssuer], PlayerWarning[playerid][id][warnDate], PlayerWarning[playerid][id][warnReason]);
					}
				}
				if(count < (200)) PlayerListitem[playerid][count++] = id;
			}
		}

		if(count == 0)
		{
			Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX,""NEXVORIN"Nexvorin Roleplay "WHITE"- Riwayat Peringatan", "Anda tidak memiliki riwayat peringatan apapun!", "Tutup", "");
		}
		else
		{
			Dialog_Show(playerid, "CheckMyWarns", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Riwayat Peringatan", dahla, "Pilih", "Tutup");
		}
	}
	return 1;
}

Dialog:FactionConsficating(playerid, response, listitem, inputtext[])
{
	if (!response) return 1;
	if (listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih item apapun!");
	if(NearestSingle[playerid] == -1 || NearestSingle[playerid] == INVALID_PLAYER_ID) return 1;

	new targetid = NearestSingle[playerid];
	if (!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if (!IsPlayerNearPlayer(playerid, targetid, 3.0)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");
	if (AccountData[targetid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sedang melakukan sesuatu, mohon tunggu!");
	if (AccountData[targetid][pMenuShowed]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sedang akses penyimpanan, mohon tunggu!");

	if(!strcmp(InventoryData[targetid][PlayerListitem[playerid][listitem]][invQuantity], "Changename Card")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat mengambil changename card!");

	new Float:countingtotalweight;
	countingtotalweight = GetTotalWeightFloat(playerid) + float(InventoryData[targetid][PlayerListitem[playerid][listitem]][invQuantity] * GetItemWeight(InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem])) / 1000;
	if (countingtotalweight > GetPlayerInventoryWeight(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Inventory anda sudah penuh!");
	
	if(!strcmp(InventoryData[targetid][PlayerListitem[playerid][listitem]][invQuantity], "Hunt Ammo"))
	{
		if(IsPlayerHunting[targetid])
		{
			ResetWeapon(targetid, 34);
			if(PlayerHasItem(targetid, "Hunt Ammo"))
			{
				GivePlayerWeaponEx(targetid, 34, Inventory_Count(targetid, "Hunt Ammo"), WEAPON_TYPE_PLAYER);
			}
		}
	}

	SIM(targetid,"Seluruh %s milik anda telah disita oleh "RED"%s [%s] (ID: %d)", InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem], AccountData[playerid][pName], AccountData[playerid][pUCP], playerid);
	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda berhasil menyita seluruh %s milik Pemain tersebut", InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem]));
	ApplyAnimation(playerid, "BD_FIRE", "wash_up", 4.1, false, false, false, false, 0, SYNC_ALL);
	SendRPMeAboveHead(playerid, sprintf("Menyita semua %s dari orang di depannya.", InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem]));

	Inventory_Add(playerid, InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem], InventoryData[targetid][PlayerListitem[playerid][listitem]][invModel], InventoryData[targetid][PlayerListitem[playerid][listitem]][invQuantity]);
	Inventory_Remove(targetid, InventoryData[targetid][PlayerListitem[playerid][listitem]][invItem], InventoryData[targetid][PlayerListitem[playerid][listitem]][invQuantity]);
	
	Inventory_Close(targetid);
	NearestSingle[playerid] = INVALID_PLAYER_ID;
	return 1;
}

Dialog:ShowToIDCard(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	if(!AccountData[playerid][pHasKTP])
	{
		Dialog_Show(targetid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Kartu Tanda Penduduk", 
		"Orang ini tidak memiliki Kartu Tanda Penduduk/sudah expired.", "Tutup", "");
		return 1;
	}

	ShowDocument(playerid, targetid, DOC_KTP);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menunjukkan KTP kepada Pemain tersebut.");
	return 1;
}

Dialog:ShowToLicense(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_LICENSE);
	return 1;
}

Dialog:FactionPanel(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];
	NearestSingle[playerid] = targetid;

	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	Dialog_Show(playerid, "FactionSelectPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Select Panel", "Faction Panel\n"GRAY"Badside Panel\nWorkshop Panel", "Pilih", "Batal");
	return 1;
}

Dialog:FactionSelectPanel(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	
	switch(listitem)
	{
		case 0: //faction
		{
			if(AccountData[playerid][pFaction] < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan anggota dari faction manapuns!");

			switch(AccountData[playerid][pFaction])
			{
				case FACTION_LSPD:
				{
					Dialog_Show(playerid, "PolisiPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Faction Panel", 
					"Periksa Lisensi\n\
					"GRAY"Invoice Belum Terbayar\n\
					Kartu Identitas\n\
					"GRAY"Geledah\n\
					Borgol\n\
					"GRAY"Buka Borgol\n\
					Seret\n\
					"GRAY"Masukkan Mobil\n\
					Keluarkan Paksa\n\
					"GRAY"Invoice Manual\n\
					Penjarakan\n\
					"GRAY"Ambil Dirty Money\n\
					Cek Senjata\n\
					"GRAY"Sita Senjata", "Pilih", "Batal");
				}
				case FACTION_LSFD:
				{
					Dialog_Show(playerid, "ParamedisPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Faction Panel", 
					"Revive\n\
					"GRAY"Treatment\n\
					Seret\n\
					"GRAY"Borgol\n\
					Buka Borgol\n\
					"GRAY"Invoice Belum Terbayar\n\
					Invoice Manual\n\
					"GRAY"Periksa\n\
					Detain\n\
					"GRAY"Eject\n\
					Sita Senjata\n\
					"GRAY"Body Condition", "Pilih", "Batal");
				}
				case FACTION_SAGOV:
				{
					Dialog_Show(playerid, "PemerintahPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Faction Panel", 
					"Periksa Lisensi\n\
					"GRAY"Borgol\n\
					Buka Borgol\n\
					"GRAY"Invoice Belum Terbayar\n\
					Kartu Identitas\n\
					"GRAY"Geledah\n\
					Cek Senjata\n\
					"GRAY"Seret\n\
					Masukkan Mobil\n\
					"GRAY"Keluarkan Paksa\n\
					Invoice Manual\n\
					"GRAY"Menyita kendaraan ke asuransi\n\
					Sita Senjata", "Pilih", "Batal");
				}
				case FACTION_UBER:
				{
					Dialog_Show(playerid, "UberPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Faction Panel", 
					"Invoice Belum Terbayar\n\
					"GRAY"Invoice Manual\n\
					Seret", "Pilih", "Batal");
				}
				case FACTION_LOUNGE:
				{
					Dialog_Show(playerid, "TexasChickenPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Faction Panel", 
					"Invoice Belum Terbayar\n\
					"GRAY"Invoice Manual\n\
					Seret\n\
					"GRAY"Borgol\n\
					Buka Borgol\n\
					"GRAY"Geledah", "Pilih", "Batal");
				}
			}
			for(new x; x < 100; x++)
			{
				NearestUser[playerid][x] = INVALID_PLAYER_ID;
			}
		}
		case 1: //badside
		{
			if(AccountData[playerid][pFamily] == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan anggota dari badside/family manapun!");

			Dialog_Show(playerid, "BadsidePanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Badside Panel", 
			"Geledah\n\
			"GRAY"Ikat\n\
			Buka Ikatan\n\
			"GRAY"Seret\n\
			Masukkan Mobil\n\
			"GRAY"Keluarkan Paksa\n\
			Cek Senjata", "Pilih", "Batal");
		}
		case 2: //workshop
		{
			if(!IsWorkshopEmployeE(playerid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah ini hanya dapat diakses oleh pegawai workshop!");

			Dialog_Show(playerid, "WorkshopPanel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Workshop Panel", 
			"Invoice Belum Terbayar\n\
			"GRAY"Invoice Manual\n\
			Seret\n\
			"GRAY"Borgol\n\
			Buka Borgol\n\
			"GRAY"Geledah", "Pilih", "Batal");
		}
	}
	return 1;
}

Dialog:VoiceModeSet(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //teriak
		{
			pVoiceDistanceStatus[playerid] = 0;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 40.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~r~TERIAK");
		}
		case 1: //normal
		{
			pVoiceDistanceStatus[playerid] = 1;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 14.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~b~NORMAL");
		}
		case 2: //bisik
		{
			pVoiceDistanceStatus[playerid] = 2;
			CallRemoteFunction("UpdatePlayerVoiceDistance", "if", playerid, 6.7);
			PlayerTextDrawSetString(playerid, RadioVoiceInfoTD[playerid], "VOICE: ~y~BISIK");
		}
	}

	HudPushVitals(playerid);
	return 1;
}

Dialog:VoiceKeySet(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //Z
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol Z");
		}
		case 1: //M
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 1);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol M");
		}
		case 2: //L
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 2);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol L");
		}
		case 3: //B
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 3);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol B");
		}
		case 4: //X
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 4);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol X");
		}
		case 5: //R
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 5);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol R");
		}
		case 6: //P
		{
			CallRemoteFunction("UpdatePlayerVoiceKey", "id", playerid, 6);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Keybind push to talk voice berhasil diganti menjadi ~b~Tombol P");
		}
	}
	return 1;
}

//911 dispatch
Dialog:EmergencyChoose(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		CutCallingLine(playerid);
		return 1;
	}

	switch(listitem)
	{
		case 0: //lspd
		{
			Dialog_Show(playerid, "EmergencyChoosePolice", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- 110 Emergency Hotline", 
			"Dispatcher: Halo, apa yang sedang kamu alami?\n(Tuliskan masalah yang anda hadapi):", "Set", "Batal");
		}
		case 1: //lsfd
		{
			Dialog_Show(playerid, "EmergencyChooseFire", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- 110 Emergency Hotline", 
			"Dispatcher: Halo, apa yang sedang kamu alami?\n(Tuliskan masalah yang anda hadapi):", "Set", "Batal");
		}
	}
	return 1;
}

Dialog:EmergencyChoosePolice(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		CutCallingLine(playerid);
		return 1;
	}

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(strfind(inputtext, "%", true) != -1 || strfind(inputtext, "#", true) != -1)  return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat memasukkan tanda persen!");

	AccountData[playerid][p911Hotline] = gettime()+60;

	static Float:px, Float:py, Float:pz, string[144], frmt[144];
	strcopy(string, inputtext);
	GetPlayerPos(playerid, px, py, pz);

	foreach(new i : LSPDDuty)
	{
		SendClientMessage(i, X11_RED, "__________ [911 Emergency Dispatch] __________");
		format(frmt, sizeof(frmt), "Caller: %s | Ph: "YELLOW"%s "WHITE"| %s", GetPlayerRoleplayName(playerid), PlayerPhoneData[playerid][phoneNumber], (AccountData[playerid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
		SendClientMessage(i, X11_WHITE, frmt);
		format(frmt, sizeof(frmt), "Loc: %s", GetLocation(px, py, pz));
		SendClientMessage(i, X11_WHITE, frmt);
		format(frmt, sizeof(frmt), "~> %s", string);
		SendClientMessage(i, 0x0096FFFF, frmt);
		SendClientMessage(i, X11_RED, "___________________________________________");
	}

	ShowTDN(playerid, NOTIFICATION_INFO, "Pesan anda telah kami sampaikan kepada petugas.");

	CutCallingLine(playerid);
	return 1;
}

Dialog:EmergencyChooseFire(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		CutCallingLine(playerid);
		return 1;
	}

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(strfind(inputtext, "%", true) != -1 || strfind(inputtext, "#", true) != -1)  return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat memasukkan tanda persen!");

	AccountData[playerid][p911Hotline] = gettime()+60;

	static Float:px, Float:py, Float:pz, string[144], frmt[144];
	strcopy(string, inputtext);
	GetPlayerPos(playerid, px, py, pz);
	
	foreach(new i : LSFDDuty)
	{
		SendClientMessage(i, X11_RED, "__________ [911 Emergency Dispatch] __________");
		format(frmt, sizeof(frmt), "Caller: %s | Ph: "YELLOW"%s "WHITE"| %s", GetPlayerRoleplayName(playerid), PlayerPhoneData[playerid][phoneNumber], (AccountData[playerid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
		SendClientMessage(i, X11_WHITE, frmt);
		format(frmt, sizeof(frmt), "Loc: %s", GetLocation(px, py, pz));
		SendClientMessage(i, X11_WHITE, frmt);
		format(frmt, sizeof(frmt), "~> %s", string);
		SendClientMessage(i, 0xFF1A1AFF, frmt);
		SendClientMessage(i, X11_RED, "___________________________________________");
	}

	ShowTDN(playerid, NOTIFICATION_INFO, "Pesan anda telah kami sampaikan kepada petugas.");

	CutCallingLine(playerid);
	return 1;
}

//event
Dialog:EventTDMCreator(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //red skin
		{
			Dialog_Show(playerid, "EventTDMRedSkin", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team Skin", "Mohon masukkan skin id yang valid (1 - 311):",
			"Input", "Batal");
		}
		case 1: //red health
		{
			Dialog_Show(playerid, "EventTDMRedHealth", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team Health", "Mohon masukkan jumlah health yang valid (10 - 100):",
			"Input", "Batal");
		}
		case 2: //red armour
		{
			Dialog_Show(playerid, "EventTDMRedArmor", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team Armour", "Mohon masukkan jumlah armour yang valid (0 - 100):",
			"Input", "Batal");
		}
		case 3:
		{
			GetPlayerPos(playerid, EventInfo[redSpawn][0], EventInfo[redSpawn][1], EventInfo[redSpawn][2]);
			GetPlayerFacingAngle(playerid, EventInfo[redSpawn][3]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team spawn point berhasil ditetapkan!");
		}
		case 4: //red w1
		{
			Dialog_Show(playerid, "EventTDMRedW1", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team W1", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 5: //red w2
		{
			Dialog_Show(playerid, "EventTDMRedW2", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team W2", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 6: //red w3
		{
			Dialog_Show(playerid, "EventTDMRedW3", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Red Team W3", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 7: //blue skin
		{
			Dialog_Show(playerid, "EventTDMBlueSkin", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team Skin", "Mohon masukkan skin id yang valid (1 - 311):",
			"Input", "Batal");
		}
		case 8: //blue health
		{
			Dialog_Show(playerid, "EventTDMBlueHealth", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team Health", "Mohon masukkan jumlah health yang valid (10 - 100):",
			"Input", "Batal");
		}
		case 9: //blue armour
		{
			Dialog_Show(playerid, "EventTDMBlueArmor", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team Armour", "Mohon masukkan jumlah armour yang valid (0 - 100):",
			"Input", "Batal");
		}
		case 10:
		{
			GetPlayerPos(playerid, EventInfo[blueSpawn][0], EventInfo[blueSpawn][1], EventInfo[blueSpawn][2]);
			GetPlayerFacingAngle(playerid, EventInfo[blueSpawn][3]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team spawn point berhasil ditetapkan!");
		}
		case 11: //blue w1
		{
			Dialog_Show(playerid, "EventTDMBlueW1", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team W1", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 12: //blue w2
		{
			Dialog_Show(playerid, "EventTDMBlueW2", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team W2", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 13: //blue w3
		{
			Dialog_Show(playerid, "EventTDMBlueW3", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Blue Team W3", "Mohon masukkan weapon id yang valid (0 - 34):",
			"Input", "Batal");
		}
		case 14: //arena vwid
		{
			Dialog_Show(playerid, "EventTDMAVWID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Arena VWID", "Mohon masukkan virtual world ID yang valid untuk event team deathmatch tersebut:",
			"Input", "Batal");
		}
		case 15:
		{
			Dialog_Show(playerid, "EventTDMAINTID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Arena Interior ID", "Mohon masukkan interior ID yang valid untuk event team deathmatch tersebut:",
			"Input", "Batal");
		}
		case 16: //time limit
		{
			Dialog_Show(playerid, "EventTDMTime", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Time Limit", "Mohon masukkan rentang waktu event team deathmatch tersebut dalam satuan menit:",
			"Input", "Batal");
		}
		case 17: //target score
		{
			Dialog_Show(playerid, "EventTDMScore", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Target Score", "Mohon masukkan skor yang ingin dicapai dalam event team deathmatch tersebut:",
			"Input", "Batal");
		}
		case 18: //max player
		{
			Dialog_Show(playerid, "EventTDMMPLYR", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Max Players", "Mohon masukkan maksimum partisipan dalam event tersebut:",
			"Input", "Batal");
		}
		case 19: //participation price
		{
			Dialog_Show(playerid, "EventTDMPartPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Participation Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah partisipasi:",
			"Input", "Batal");
		}
		case 20: //Winner prize
		{
			Dialog_Show(playerid, "EventTDMWinPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- TDM Winner Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah pemenang event:",
			"Input", "Batal");
		}
	}
	return 1;
}

Dialog:EventTDMRedSkin(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 311) return ShowTDN(playerid, NOTIFICATION_ERROR, "Skin ID tidak valid (1 - 311)");

	EventInfo[redSkin] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team skin berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMRedHealth(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 10 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Health tidak valid (10 - 100)");

	EventInfo[redHealth] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team health berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMRedArmor(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Armour tidak valid (0 - 100)");

	EventInfo[redArmour] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team armour berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMRedW1(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[redWeapon][0] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team Weapon 1 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMRedW2(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[redWeapon][1] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team Weapon 2 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMRedW3(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[redWeapon][2] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Red Team Weapon 3 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueSkin(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 311) return ShowTDN(playerid, NOTIFICATION_ERROR, "Skin ID tidak valid (1 - 311)");

	EventInfo[blueSkin] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team skin berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueHealth(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 10 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Health tidak valid (10 - 100)");

	EventInfo[blueHealth] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team health berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueArmor(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Armour tidak valid (0 - 100)");

	EventInfo[blueArmour] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team armour berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueW1(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[blueWeapon][0] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team Weapon 1 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueW2(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[blueWeapon][1] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team Weapon 2 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMBlueW3(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 34) return ShowTDN(playerid, NOTIFICATION_ERROR, "Weapon ID tidak valid (0 - 34)");

	EventInfo[blueWeapon][2] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Blue Team Weapon 3 berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMAVWID(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Virtual World ID tidak valid (0 - 100)");

	EventInfo[arenaVWID] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Arena VWID berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMAINTID(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 0 || strval(inputtext) > 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Interior ID tidak valid (0 - 100)");

	EventInfo[arenaIntid] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Arena Interior ID berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMTime(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");
	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 30) return ShowTDN(playerid, NOTIFICATION_ERROR, "Time limit tidak valid (1 - 30)");

	EventInfo[timeLimit] = strval(inputtext)*60;

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Time limitation berhasil ditetapkan!");
	return 1;

}
Dialog:EventTDMScore(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");
	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 500) return ShowTDN(playerid, NOTIFICATION_ERROR, "Target score tidak valid (1 - 500)");

	EventInfo[targetScore] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Target score berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMMPLYR(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");
	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 50 || strval(inputtext) > 300) return ShowTDN(playerid, NOTIFICATION_ERROR, "Max Players tidak valid (50 - 250)");

	EventInfo[maxPlayer] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Max player berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMPartPrize(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");
	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 500) return ShowTDN(playerid, NOTIFICATION_ERROR, "Participation prize tidak valid (1 - 500)");

	EventInfo[partPrize] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Participation prize berhasil ditetapkan!");
	return 1;
}
Dialog:EventTDMWinPrize(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");
	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	if(strval(inputtext) < 1 || strval(inputtext) > 1000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Winner prize tidak valid (1 - 1000)");

	EventInfo[winnerPrize] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Winner prize berhasil ditetapkan!");
	return 1;
}

Dialog:EventRace(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //race spawn
		{
			GetPlayerPos(playerid, EventInfo[raceSpawn][0], EventInfo[raceSpawn][1], EventInfo[raceSpawn][2]);
			GetPlayerFacingAngle(playerid, EventInfo[raceSpawn][3]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Racing spawn point berhasil ditetapkan!");
		}
		case 1: //race vehicle
		{
			Dialog_Show(playerid, "EventRaceVID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Vehicel Model ID", "Mohon masukkan vehicle id yang valid:",
			"Input", "Batal");
		}
		case 2: //race vehicle
		{
			Dialog_Show(playerid, "EventRaceMusic", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Event Music", "Please insert the music URL (mp3):",
			"Input", "Batal");
		}
		case 3:
		{
			new rcpid = Iter_Free(EvRaceCP);
			if(rcpid <= -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "CP Balap telah mencapai batas maksimal!");

			GetPlayerPos(playerid, EventRaceCP[rcpid][raceCPCoord][0], EventRaceCP[rcpid][raceCPCoord][1], EventRaceCP[rcpid][raceCPCoord][2]);
			Iter_Add(EvRaceCP, rcpid);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Racing checkpoint berhasil ditetapkan (%d/30).", Iter_Count(EvRaceCP)));
		}
		case 4:
		{
			foreach(new rcpid : EvRaceCP)
			{
				EventRaceCP[rcpid][raceCPCoord][0] = 0.0;
				EventRaceCP[rcpid][raceCPCoord][1] = 0.0;
				EventRaceCP[rcpid][raceCPCoord][2] = 0.0;
			}

			Iter_Clear(EvRaceCP);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Seluruh checkpoint race berhasil direset!");
		}
		case 5: //arena vwid
		{
			Dialog_Show(playerid, "EventTDMAVWID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Arena VWID", "Mohon masukkan virtual world ID yang valid untuk event racing tersebut:",
			"Input", "Batal");
		}
		case 6:
		{
			Dialog_Show(playerid, "EventTDMAINTID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Arena Interior ID", "Mohon masukkan interior ID yang valid untuk event racing tersebut:",
			"Input", "Batal");
		}
		case 7: //max player
		{
			Dialog_Show(playerid, "EventTDMMPLYR", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Max Players", "Mohon masukkan maksimum partisipan dalam event tersebut:",
			"Input", "Batal");
		}
		case 8: //participation price
		{
			Dialog_Show(playerid, "EventTDMPartPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Participation Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah partisipasi:",
			"Input", "Batal");
		}
		case 9: //Winner prize
		{
			Dialog_Show(playerid, "EventTDMWinPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Race Winner Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah pemenang event:",
			"Input", "Batal");
		}
	}
	return 1;
}

Dialog:EventRaceVID(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	if(!IsNumericEx(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Hanya angka yang dapat dimasukkan!");
	
	if (strval(inputtext) < 400 || strval(inputtext) > 611)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan model kendaraan antara 400 - 611!");

	EventInfo[raceVehicle] = strval(inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Race vehicle model id berhasil ditetapkan!");
	return 1;
}

Dialog:EventRaceMusic(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pAdmin] < 3) return PermissionError(playerid);

	if(EventInfo[eventOpened] || EventInfo[eventStarted]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Sedang ada event yang berlangsung!");

	if(isnull(inputtext)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");

	strcopy(EventInfo[eventMusic], inputtext);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Race music berhasil ditetapkan!");
	return 1;
}

//event ZOMBIE
Dialog:EventZombie(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0:
		{
			GetPlayerPos(playerid, EventInfo[zombieSpawn][0], EventInfo[zombieSpawn][1], EventInfo[zombieSpawn][2]);
			GetPlayerFacingAngle(playerid, EventInfo[zombieSpawn][3]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Zombie spawn point berhasil ditetapkan!");
		}
		case 1:
		{
			GetPlayerPos(playerid, EventInfo[humanSpawn][0], EventInfo[humanSpawn][1], EventInfo[humanSpawn][2]);
			GetPlayerFacingAngle(playerid, EventInfo[humanSpawn][3]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Survivor spawn point berhasil ditetapkan!");
		}
		case 2:
		{
			GetPlayerPos(playerid, EventInfo[boundPoint1][0], EventInfo[boundPoint1][1], EventInfo[boundPoint1][2]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Bound point 1 berhasil ditetapkan!");
		}
		case 3:
		{
			GetPlayerPos(playerid, EventInfo[boundPoint2][0], EventInfo[boundPoint2][1], EventInfo[boundPoint2][2]);

			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Bound point 2 berhasil ditetapkan!");
		}
		case 4: //arena vwid
		{
			Dialog_Show(playerid, "EventTDMAVWID", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Arena VWID", "Mohon masukkan virtual world ID yang valid untuk event tersebut:",
			"Input", "Batal");
		}
		case 5: //max player
		{
			Dialog_Show(playerid, "EventTDMMPLYR", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Max Players", "Mohon masukkan maksimum partisipan dalam event tersebut:",
			"Input", "Batal");
		}
		case 6: //participation price
		{
			Dialog_Show(playerid, "EventTDMPartPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Participation Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah partisipasi:",
			"Input", "Batal");
		}
		case 7: //Winner prize
		{
			Dialog_Show(playerid, "EventTDMWinPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Winner Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah pemenang event:",
			"Input", "Batal");
		}
	}
	return 1;
}

//fallout
Dialog:EventFallout(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //max player
		{
			Dialog_Show(playerid, "EventTDMMPLYR", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Max Players", "Mohon masukkan maksimum partisipan dalam event tersebut:",
			"Input", "Batal");
		}
		case 1: //participation price
		{
			Dialog_Show(playerid, "EventTDMPartPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Participation Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah partisipasi:",
			"Input", "Batal");
		}
		case 2: //Winner prize
		{
			Dialog_Show(playerid, "EventTDMWinPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Winner Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah pemenang event:",
			"Input", "Batal");
		}
	}
	return 1;
}

//squid game
Dialog:EventSquidGame(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	switch(listitem)
	{
		case 0: //max player
		{
			Dialog_Show(playerid, "EventTDMMPLYR", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Max Players", "Mohon masukkan maksimum partisipan dalam event tersebut:",
			"Input", "Batal");
		}
		case 1: //participation price
		{
			Dialog_Show(playerid, "EventTDMPartPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Participation Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah partisipasi:",
			"Input", "Batal");
		}
		case 2: //Winner prize
		{
			Dialog_Show(playerid, "EventTDMWinPrize", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Winner Prize", "Mohon masukkan nominal uang yang akan diberikan sebagai hadiah pemenang event:",
			"Input", "Batal");
		}
	}
	return 1;
}


Dialog:InteriorFall(playerid, response, listitem, inputtext[])
{
	new did = AccountData[playerid][pInDoor];
	if(did == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah tidak berada di interior manapun!");
	
	if(!response)
	{
		SetPlayerPositionEx(playerid, DoorData[did][dExtposX], DoorData[did][dExtposY], DoorData[did][dExtposZ], DoorData[did][dExtposA], 6500);
		AccountData[playerid][pInDoor] = -1;
		AccountData[playerid][pIsFallFromInterior] = false;
		SetPlayerInteriorEx(playerid, DoorData[did][dExtint]);
		SetPlayerVirtualWorldEx(playerid, DoorData[did][dExtvw]);
		SetCameraBehindPlayer(playerid);
		SetPlayerWeather(playerid, WorldWeather);
		GameTextForPlayer(playerid, "Loading Object...", 6500, 3);
		return 1;
	}
	SetPlayerPositionEx(playerid, DoorData[did][dIntposX], DoorData[did][dIntposY], DoorData[did][dIntposZ], DoorData[did][dIntposA], 6500);
	AccountData[playerid][pInDoor] = did;
	AccountData[playerid][pIsFallFromInterior] = false;
	SetPlayerInteriorEx(playerid, DoorData[did][dIntint]);
	SetPlayerVirtualWorldEx(playerid, DoorData[did][dIntvw]);
	SetCameraBehindPlayer(playerid);
	SetPlayerWeather(playerid, 0);
	GameTextForPlayer(playerid, "Loading Object...", 6500, 3);
	return 1;
}

Dialog:MyDocuments(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	CancelSelectTextDraw(playerid);
	switch(listitem)
	{
		case 0: //lihat KTA
		{
			if(AccountData[playerid][pFaction] == FACTION_NONE) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari any faction!");

			ShowDocument(playerid, playerid, DOC_KTA);
			SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Tekan ESC atau tombol X untuk menutup dokumen.");
		}
		case 1: //tunjukkan KTA
		{
			if(AccountData[playerid][pFaction] == FACTION_NONE) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda bukan bagian dari any faction!");

			foreach(new i : Player) if(AccountData[i][pSpawned])
			{
				if(IsPlayerNearPlayer(playerid, i, 6.5)) 
				{
					ShowDocument(playerid, i, DOC_KTA);
					SendClientMessage(i, Y_SERVER, "(Server) "WHITE"Tekan ESC atau tombol X untuk menutup dokumen.");
				}
			}
		}
		case 2: //Lihat BPJS
		{
			if(!DocumentInfo[playerid][BPJS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki BPJS!");
			ShowDocument(playerid, playerid, DOC_BPJS);
			SendClientMessage(playerid, Y_SERVER, "(Server) "WHITE"Tekan ESC atau tombol X untuk menutup dokumen.");
		}
		case 3: //Tunjukkan BPJS
		{
			if(!DocumentInfo[playerid][BPJS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki BPJS!");

			new count = 0, frmxt[522];
			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
			{
				if (i % 2 == 0) {
				format(frmxt, sizeof(frmxt), "%s"WHITE"Kantong - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Kantong - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count > 0)
			{
				RadialDialogShow(playerid, "ShowToBPJS", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan BPJS", 
				frmxt, "Pilih", "Batal");
			}
		}
		case 4: //lihat SKS
		{
			if(!DocumentInfo[playerid][SKS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKS!");
			ShowDocument(playerid, playerid, DOC_SKS);

		}
		case 5: //Tunjukkan SKS
		{
			if(!DocumentInfo[playerid][SKS]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKS!");

			new count = 0, frmxt[522];
			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
			{
				if (i % 2 == 0) {
				format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count > 0)
			{
				RadialDialogShow(playerid, "ShowToSKS", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan SKS", 
				frmxt, "Pilih", "Batal");
			}
		}
		case 6: //lihat SKCK
		{
			if(!DocumentInfo[playerid][SKCK]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKCK!");
			ShowDocument(playerid, playerid, DOC_SKCK);

		}
		case 7: //Tunjukkan SKCK
		{
			if(!DocumentInfo[playerid][SKCK]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKCK!");

			new count = 0, frmxt[522];
			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
			{
				if (i % 2 == 0) {
				format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count > 0)
			{
				RadialDialogShow(playerid, "ShowToSKCK", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- SKCK", 
				frmxt, "Pilih", "Batal");
			}
		}
		case 8: //lihat SKWB
		{
			if(!DocumentInfo[playerid][SKWB]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKWB/Expired!");
			ShowDocument(playerid, playerid, DOC_SKWB);
		}
		case 9: //Tunjukkan SKWB
		{
			if(!DocumentInfo[playerid][SKWB]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki SKWB/Expired!");

			new count = 0, frmxt[522];
			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
			{
				if (i % 2 == 0) {
				format(frmxt, sizeof(frmxt), "%s"WHITE"Kantong - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Kantong - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count > 0)
			{
				RadialDialogShow(playerid, "ShowToSKWB", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan SKWB", 
				frmxt, "Pilih", "Batal");
			}
		}
		case 10:
		{
			if(!DocumentInfo[playerid][SP]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Surat Psikologi!");
			ShowDocument(playerid, playerid, DOC_SP);

		}
		case 11: //Tunjukkan SP
		{
			if(!DocumentInfo[playerid][SP]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Surat Psikologi!");

			new count = 0, frmxt[522];
			foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
			{
				if (i % 2 == 0) {
				format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
				}
				else {
					format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
				}
				if(count < (100)) NearestUser[playerid][count++] = i;
			}

			if(count > 0)
			{
				RadialDialogShow(playerid, "ShowToSP", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan Surat Psikologi", 
				frmxt, "Pilih", "Batal");
			}
		}
	}
	return 1;
}

Dialog:ShowToBPJS(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_BPJS);
	SendClientMessage(targetid, Y_SERVER, "(Server) "WHITE"Tekan ESC atau tombol X untuk menutup dokumen.");
	return 1;
}

Dialog:ShowToSKS(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_SKS);
	return 1;
}

Dialog:ShowToSP(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_SP);
	return 1;
}

Dialog:ShowToSKCK(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_SKCK);
	return 1;
}

Dialog:ShowToSKWB(playerid, response, listitem, inputtext[])
{
	if(!response) 
	{
		for(new x; x < 100; x++)
		{
			NearestUser[playerid][x] = INVALID_PLAYER_ID;
		}
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}
	if(listitem == -1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda belum memilih apapun!");

	static targetid;
	targetid = NearestUser[playerid][listitem];

	if(!IsPlayerConnected(targetid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
	if(!IsPlayerNearPlayer(playerid, targetid, 3.5)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak dekat dengan anda!");

	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	ShowDocument(playerid, targetid, DOC_SKWB);
	return 1;
}

Dialog:MySlipSalary(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(AccountData[playerid][pSlipSalary] < 1000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimal nilai total slip gaji yang dapat dicairkan adalah $10.00!");

	GivePlayerMoneyEx(playerid, AccountData[playerid][pSlipSalary]);
	ShowItemBox(playerid, "Cash", sprintf("Received $%sx", FormatMoney(AccountData[playerid][pSlipSalary])), 1212, 4);
	AccountData[playerid][pSlipSalary] = 0;
	PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
	return 1;
}

Dialog:MyAVTreasure(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

	if(listitem < 4 || listitem > 7) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat memilih pilihan tersebut!");

	// 	case 4: //intero chest
	// 		"YELLOW"(Apakah anda ingin membukanya?)", "Buka", "Batal");
	// 	case 5: //flagtuf chest
	// 		"YELLOW"(Apakah anda ingin membukanya?)", "Buka", "Batal");
	// 	case 6: //Fancious chest
	// 		"YELLOW"(Apakah anda ingin membukanya?)", "Buka", "Batal");
	// 	case 7: //Rareous chest
	// 		"YELLOW"(Apakah anda ingin membukanya?)", "Buka", "Batal");
	return 1;
}


Dialog:MechanicRespray(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(AccountData[playerid][pTempVehID] == INVALID_VEHICLE_ID)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");
	}

	if(!IsPlayerNearVehicle(playerid, AccountData[playerid][pTempVehID], 4.0))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");
	}

	static color1, color2;
	if(sscanf(inputtext, "dd", color1, color2))
	{
		Dialog_Show(playerid, "MechanicRespray", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Repaint", 
		""WHITE"Mohon masukkan warna primary dan warna secondary untuk kendaraan ini\n\
		Format: "YELLOW"[color 1] [color 2]\n\
		"WHITE"Contoh: "YELLOW"255 42", "Input", "Batal");
		return 1;
	}

	if(color1 > 255 || color1 < 0)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid color id! (0 - 255)");
	}

	if(color2 > 255 || color2 < 0)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid color id! (0 - 255)");
	}

	new vehicleid = AccountData[playerid][pTempVehID];
	AccountData[playerid][pMechTempComp1] = color1;
	AccountData[playerid][pMechTempComp2] = color2;

	ChangeVehicleColours(vehicleid, AccountData[playerid][pMechTempComp1], AccountData[playerid][pMechTempComp2]);
	foreach(new ii : PvtVehicles)
	{
		if(vehicleid == PlayerVehicle[ii][pVehPhysic])
		{
			PlayerVehicle[ii][pVehColor1] = AccountData[playerid][pMechTempComp1];
			PlayerVehicle[ii][pVehColor2] = AccountData[playerid][pMechTempComp2];
		}
	}
	PlayerPlaySound(playerid, 5201, 0.0, 0.0, 0.0);

	Inventory_Remove(playerid, "Komponen", 75);

	ShowItemBox(playerid, "Komponen", "Removed 75x", 2040, 5);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengganti warna kendaraan ini.");
	AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
	AccountData[playerid][pMechTempComp1] = 0;
	AccountData[playerid][pMechTempComp2] = 0;
	return 1;
}
Dialog:MechanicPaintjob(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(AccountData[playerid][pTempVehID] == INVALID_VEHICLE_ID)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");
	}

	if(!IsPlayerNearVehicle(playerid, AccountData[playerid][pTempVehID], 4.0))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");
	}

	if(isnull(inputtext))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak dapat dikosongkan!");
	}

	if(!IsNumericEx(inputtext))
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya angka!");
	}
	
	AccountData[playerid][pMechTempComp1] = strval(inputtext);

	if(AccountData[playerid][pMechTempComp1] < 0 || AccountData[playerid][pMechTempComp1] > 3)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Masukkan hanya 0 - 3!");
	}

	new vehicleid = AccountData[playerid][pTempVehID];
	ChangeVehiclePaintjob(vehicleid, AccountData[playerid][pMechTempComp1]);
	foreach(new ii : PvtVehicles)
	{
		if(vehicleid == PlayerVehicle[ii][pVehPhysic])
		{
			PlayerVehicle[ii][pVehPaintjob] = AccountData[playerid][pMechTempComp1];
		}
	}
	
	Inventory_Remove(playerid, "Komponen", 100);

	ShowItemBox(playerid, "Komponen", "Removed 100x", 2040, 5);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah paintjob kendaraan ini.");
	AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
	AccountData[playerid][pMechTempComp1] = 0;
	AccountData[playerid][pMechTempComp2] = 0;
	return 1;
}

Dialog:MechanicModWheel(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = 1025;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = 1074;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			AccountData[playerid][pMechTempComp1] = 1076;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = 1078;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = 1081;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 5:
		{
			AccountData[playerid][pMechTempComp1] = 1082;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 6:
		{
			AccountData[playerid][pMechTempComp1] = 1085;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 7:
		{
			AccountData[playerid][pMechTempComp1] = 1096;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 8:
		{
			AccountData[playerid][pMechTempComp1] = 1097;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 9:
		{
			AccountData[playerid][pMechTempComp1] = 1098;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 10:
		{
			AccountData[playerid][pMechTempComp1] = 1084;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 11:
		{
			AccountData[playerid][pMechTempComp1] = 1073;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 12:
		{
			AccountData[playerid][pMechTempComp1] = 1075;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 13:
		{
			AccountData[playerid][pMechTempComp1] = 1077;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 14:
		{
			AccountData[playerid][pMechTempComp1] = 1079;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 15:
		{
			AccountData[playerid][pMechTempComp1] = 1080;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 16:
		{
			AccountData[playerid][pMechTempComp1] = 1083;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
	
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah ban kendaraan ini 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModSpoiler(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1147;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1049;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1162;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1058;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1164;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1138;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1146;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1050;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1158;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1060;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1163;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1139;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			AccountData[playerid][pMechTempComp1] = 1001;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = 1023;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}

			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = 1003;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 5:
		{
			AccountData[playerid][pMechTempComp1] = 1000;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 6:
		{
			AccountData[playerid][pMechTempComp1] = 1014;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 7:
		{
			AccountData[playerid][pMechTempComp1] = 1015;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 8:
		{
			AccountData[playerid][pMechTempComp1] = 1002;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang spoiler seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModHood(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = 1005;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang hood kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = 1004;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang hood kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			AccountData[playerid][pMechTempComp1] = 1011;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang hood kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = 1012;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang hood kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModVent(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = 1142;
			AccountData[playerid][pMechTempComp2] = 1143;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang vent kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = 1144;
			AccountData[playerid][pMechTempComp2] = 1145;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang vent kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModLight(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = 1013;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang lights kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = 1024;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang lights kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModExhaust(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1034;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1046;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1065;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1064;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1028;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1089;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1037;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1045;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1066;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1059;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1029;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1092;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1044;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1126;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1129;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1104;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1113;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1136;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1043;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1127;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1132;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1105;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1135;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1114;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = 1020;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 5:
		{
			AccountData[playerid][pMechTempComp1] = 1021;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 6:
		{
			AccountData[playerid][pMechTempComp1] = 1022;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 7:
		{
			AccountData[playerid][pMechTempComp1] = 1019;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 8:
		{
			AccountData[playerid][pMechTempComp1] = 1018;
			AccountData[playerid][pMechTempComp2] = 0;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang exhaust kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModFrontBump(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);
	
	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1171;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1153;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1160;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1155;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1166;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1169;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper depan kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1172;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1152;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1173;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1157;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1165;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1170;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper depan kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1174;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1179;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1189;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1182;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1191;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1115;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper depan kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1175;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1185;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1188;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1181;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1190;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1116;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper depan kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModRearBump(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1149;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1150;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1159;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1154;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1168;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1141;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper belakang kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1148;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1151;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1161;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1156;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1167;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1140;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper belakang kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1176;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1180;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1187;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1184;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1192;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1109;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper belakang kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1177;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 534)
			{
				AccountData[playerid][pMechTempComp1] = 1178;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1186;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1183;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1193;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 535)
			{
				AccountData[playerid][pMechTempComp1] = 1110;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bumper belakang kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModRoofs(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);
	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1038;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1054;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1067;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1055;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1088;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1032;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang roof kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1038;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1053;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1068;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1061;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1091;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1033;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang roof kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1130;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1128;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang roof kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1131;
				AccountData[playerid][pMechTempComp2] = 0;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1103;
				AccountData[playerid][pMechTempComp2] = 0;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang roof kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = 1006;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang roof kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModSideskirt(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);
	switch(listitem)
	{
		case 0:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1036;
				AccountData[playerid][pMechTempComp2] = 1040;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1047;
				AccountData[playerid][pMechTempComp2] = 1051;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1069;
				AccountData[playerid][pMechTempComp2] = 1071;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1056;
				AccountData[playerid][pMechTempComp2] = 1062;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1090;
				AccountData[playerid][pMechTempComp2] = 1094;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1026;
				AccountData[playerid][pMechTempComp2] = 1027;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			if(GetVehicleModel(vehicleid) == 562)
			{
				AccountData[playerid][pMechTempComp1] = 1039;
				AccountData[playerid][pMechTempComp2] = 1041;
			}
			if(GetVehicleModel(vehicleid) == 565)
			{
				AccountData[playerid][pMechTempComp1] = 1048;
				AccountData[playerid][pMechTempComp2] = 1052;
			}
			if(GetVehicleModel(vehicleid) == 559)
			{
				AccountData[playerid][pMechTempComp1] = 1070;
				AccountData[playerid][pMechTempComp2] = 1072;
			}
			if(GetVehicleModel(vehicleid) == 561)
			{
				AccountData[playerid][pMechTempComp1] = 1057;
				AccountData[playerid][pMechTempComp2] = 1063;
			}
			if(GetVehicleModel(vehicleid) == 558)
			{
				AccountData[playerid][pMechTempComp1] = 1093;
				AccountData[playerid][pMechTempComp2] = 1095;
			}
			if(GetVehicleModel(vehicleid) == 560)
			{
				AccountData[playerid][pMechTempComp1] = 1031;
				AccountData[playerid][pMechTempComp2] = 1030;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			if(GetVehicleModel(vehicleid) == 575)
			{
				AccountData[playerid][pMechTempComp1] = 1042;
				AccountData[playerid][pMechTempComp2] = 1099;
			}
			if(GetVehicleModel(vehicleid) == 536)
			{
				AccountData[playerid][pMechTempComp1] = 1108;
				AccountData[playerid][pMechTempComp2] = 1107;
			}
			if(GetVehicleModel(vehicleid) == 576)
			{
				AccountData[playerid][pMechTempComp1] = 1134;
				AccountData[playerid][pMechTempComp2] = 1137;
			}
			if(GetVehicleModel(vehicleid) == 567)
			{
				AccountData[playerid][pMechTempComp1] = 1102;
				AccountData[playerid][pMechTempComp2] = 1133;
			}

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = 1102;
			AccountData[playerid][pMechTempComp2] = 1101;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = 1106;
			AccountData[playerid][pMechTempComp2] = 1124;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 5:
		{
			AccountData[playerid][pMechTempComp1] = 1118;
			AccountData[playerid][pMechTempComp2] = 1120;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 6:
		{
			AccountData[playerid][pMechTempComp1] = 1119;
			AccountData[playerid][pMechTempComp2] = 1121;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 7:
		{
			AccountData[playerid][pMechTempComp1] = 1007;
			AccountData[playerid][pMechTempComp2] = 1017;
			
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");

			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang sideskirts kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModBullbar(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = 1100;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bullbars kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = 1123;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bullbars kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			AccountData[playerid][pMechTempComp1] = 1125;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bullbars kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = 1117;
			AccountData[playerid][pMechTempComp2] = 0;

			if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
			
			
			AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
			SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
			if(AccountData[playerid][pMechTempComp2] != 0)
			{
				if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
				AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
				SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
			}
	
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang bullbars kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}
Dialog:MechanicModNeon(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
		AccountData[playerid][pMechTempComp1] = 0;
		AccountData[playerid][pMechTempComp2] = 0;
		ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
		return 1;
	}

	if(!IsValidVehicle(AccountData[playerid][pTempVehID]))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Invalid vehicle!");

	static Float:vX, Float:vY, Float:vZ;
	GetVehiclePos(AccountData[playerid][pTempVehID], vX, vY, vZ);
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, vX, vY, vZ))
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dekat dengan kendaraan tersebut!");

	new vehicleid = AccountData[playerid][pTempVehID];

	Inventory_Remove(playerid, "Komponen", 50);

	switch(listitem)
	{
		case 0:
		{
			AccountData[playerid][pMechTempComp1] = RED_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 1:
		{
			AccountData[playerid][pMechTempComp1] = BLUE_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 2:
		{
			AccountData[playerid][pMechTempComp1] = GREEN_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 3:
		{
			AccountData[playerid][pMechTempComp1] = YELLOW_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 4:
		{
			AccountData[playerid][pMechTempComp1] = PINK_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 5:
		{
			AccountData[playerid][pMechTempComp1] = WHITE_NEON;

			if(AccountData[playerid][pMechTempComp1] == 0)
			{
				SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);
			}
			else
			{
				SetVehicleNeonLights(vehicleid, true, AccountData[playerid][pMechTempComp1], 0);
			}

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil mengubah neon kendaraan seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
		case 6:
		{
			AccountData[playerid][pMechTempComp1] = 0;
			SetVehicleNeonLights(vehicleid, false, AccountData[playerid][pMechTempComp1], 0);

			foreach(new ii : PvtVehicles)
			{
				if(vehicleid == PlayerVehicle[ii][pVehPhysic])
				{
					PlayerVehicle[ii][pVehNeon] = AccountData[playerid][pMechTempComp1];
				}
			}
			
			PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membongkar neon kendaraan ini seharga 50 Komponen.");
			AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
			AccountData[playerid][pMechTempComp1] = 0;
			AccountData[playerid][pMechTempComp2] = 0;
		}
	}
	return 1;
}

Dialog:GiveLic(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

    new otherid = AccountData[playerid][pTempValue2];

    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    
    switch(listitem)
    {
        case 0:
        {
            if (AccountData[otherid][pBLic])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah memiliki Surat Izin Berlayar!");

            AccountData[otherid][pBLic] = true;
            AccountData[otherid][pBLicTime] = gettime() + (30 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda Surat Izin Berlayar.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat Surat Izin Berlayar kepada orang tersebut.");
        }
        case 1:
        {
            if (AccountData[otherid][pAir1Lic])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah memiliki Surat Izin Helikopter!");

            AccountData[otherid][pAir1Lic] = true;
            AccountData[otherid][pAir1LicTime] = gettime() + (30 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda Surat Izin Helikopter.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat Surat Izin Helikopter kepada orang tersebut.");
        }
        case 2:
        {
            if (AccountData[otherid][pAir2Lic])
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut sudah memiliki Surat Izin Pesawat!");

            AccountData[otherid][pAir2Lic] = true;
            AccountData[otherid][pAir2LicTime] = gettime() + (30 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda Surat Izin Pesawat.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat Surat Izin Pesawat kepada orang tersebut.");
        }
    }
    return 1;
}

Dialog:GiveLic2(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

    new otherid = AccountData[playerid][pTempValue2];

    if(!IsPlayerConnected(otherid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    
    switch(listitem)
    {
        case 0:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Lisensi ini hanya dapat dirilis oleh kepolisian!");
            if(AccountData[otherid][pGVL1LicTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "SIM A belum expired!");

            AccountData[otherid][pGVL1Lic] = true;
            AccountData[otherid][pGVL1LicTime] = gettime() + (20 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda SIM A.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat SIM A kepada orang tersebut.");
        }
        case 1:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Lisensi ini hanya dapat dirilis oleh kepolisian!");
            if(AccountData[otherid][pGVL2LicTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "SIM B belum expired!");

            AccountData[otherid][pGVL2Lic] = true;
            AccountData[otherid][pGVL2LicTime] = gettime() + (20 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda SIM B.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat SIM B kepada orang tersebut.");
        }
        case 2:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Lisensi ini hanya dapat dirilis oleh kepolisian!");
            if(AccountData[otherid][pMBLicTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "SIM C belum expired!");

            AccountData[otherid][pMBLic] = true;
            AccountData[otherid][pMBLicTime] = gettime() + (20 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda SIM C.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat SIM C kepada orang tersebut.");
        }
        case 3:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Lisensi ini hanya dapat dirilis oleh kepolisian!");
            if(AccountData[playerid][pFactionRank] < 2) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimal rank KOPDA untuk akses ini!");

            if (AccountData[otherid][pHuntingLicTime] != 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kartu Izin Berburu belum expired!");

            AccountData[otherid][pHuntingLic] = true;
            AccountData[otherid][pHuntingLicTime] = gettime() + (20 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda Kartu Izin Berburu.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat Kartu Izin Berburu kepada orang tersebut.");
        }
        case 4:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD) return ShowTDN(playerid, NOTIFICATION_ERROR, "Lisensi ini hanya dapat dirilis oleh kepolisian!");
            if(AccountData[playerid][pFactionRank] < 14) return ShowTDN(playerid, NOTIFICATION_ERROR, "Minimal rank BRIGJEN untuk akses ini!");

            if (AccountData[otherid][pFirearmLicTime] != 0)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Kartu Izin Senjata Api belum expired!");
            
            AccountData[otherid][pFirearmLic] = true;
            AccountData[otherid][pFirearmLicTime] = gettime() + (30 * 86400);
            ShowTDN(otherid, NOTIFICATION_INFO, "Seorang petugas telah memberikan anda Kartu Izin Senjata Api.");
            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil membuat Kartu Izin Senjata Api kepada orang tersebut.");
        }
    }
    return 1;
}

Dialog:FightStyle(playerid, response, listitem, inputtext[])
{
	if(!response) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda telah membatalkan pilihan!"); 

	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 767.2671,-22.9374,1000.5859) && GetPlayerVirtualWorld(playerid) != 2001 && GetPlayerInterior(playerid) != 6)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak berada di Cobra GYM");

	if(AccountData[playerid][pMoney] < 5000)
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda membutuhkan uang $5,000!");

	switch(listitem)
	{
		case 0:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Normal.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Normal!", 3500, 3);
		}
		case 1:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Boxing.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Boxing!", 3500, 3);
		}
		case 2:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Kungfu.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Kungfu!", 3500, 3);
		}
		case 3:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Kneehead.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Kneehead!", 3500, 3);
		}
		case 4:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Grab Kick.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_GRABKICK);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Grab Kick!", 3500, 3);
		}
		case 5:
		{
			ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil menggantinya ke Fighting Style Elbow.");
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_ELBOW);
			GameTextForPlayer(playerid, "~p~Fighting Style~n~~w~Elbow!", 3500, 3);
		}
	}
	TakePlayerMoneyEx(playerid, 5000);
	AccountData[playerid][pFightingStyle] = _:GetPlayerFightingStyle(playerid);
	ShowItemBox(playerid, "Cash", "Removed $5,000x", 1212, 5);
	return 1;
}

Dialog:DIALOG_FASHION(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

    if(listitem == 0)
    {
		if(pToys[playerid][0][toy_model] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki hat/helmet!");

		AccountData[playerid][pToySelected] = 0;

		new string[666];
		format(string, sizeof(string), "Pengaturan\tParameter\n\
		Edit Posisi\t(Khusus PC)\n\
		"GRAY"Ubah Tulang (Bone)\n\
		Sumbu X:\t%f\n\
		"GRAY"Sumbu Y:\t"GRAY"%f\n\
		Sumbu Z:\t%f\n\
		"GRAY"Rotasi X:\t"GRAY"%f\n\
		Rotasi Y:\t%f\n\
		"GRAY"Rotasi Z:\t"GRAY"%f\n\
		Skala X:\t%f\n\
		"GRAY"Skala Y:\t"GRAY"%f\n\
		Skala Z:\t%f\n\
		"GRAY"Color 1:\t"GRAY"%08x\n\
		Color 2:\t%08x\n\
		"GRAY"Hapus\t"GRAY"(Pilih ini jika ingin menghapus permanen)\n\
		Sembunyikan\t(Jika ingin disembunyikan)\n\
		"GRAY"Bagikan Koordinat\t"GRAY"(Jika ingin membagikan koordinat)\n\
		Template Fashion\t(Untuk Mengatur Template)",
		pToys[playerid][0][toy_x], pToys[playerid][0][toy_y], pToys[playerid][0][toy_z],
		pToys[playerid][0][toy_rx], pToys[playerid][0][toy_ry], pToys[playerid][0][toy_rz],
		pToys[playerid][0][toy_sx], pToys[playerid][0][toy_sy], pToys[playerid][0][toy_sz],
		pToys[playerid][0][matcolor1][4], pToys[playerid][0][matcolor2][4]);
		RadialDialogShow(playerid, "ToysEdit", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Edit Fashion (Hat/Helmet)", string, "Pilih", "Kembali");
	}
	if(listitem == 1)
    {
		if(pToys[playerid][1][toy_model] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki kacamata!");

		AccountData[playerid][pToySelected] = 1;

		new string[666];
		format(string, sizeof(string), "Pengaturan\tParameter\n\
		Edit Posisi\t(Khusus PC)\n\
		"GRAY"Ubah Tulang (Bone)\n\
		Sumbu X:\t%f\n\
		"GRAY"Sumbu Y:\t"GRAY"%f\n\
		Sumbu Z:\t%f\n\
		"GRAY"Rotasi X:\t"GRAY"%f\n\
		Rotasi Y:\t%f\n\
		"GRAY"Rotasi Z:\t"GRAY"%f\n\
		Skala X:\t%f\n\
		"GRAY"Skala Y:\t"GRAY"%f\n\
		Skala Z:\t%f\n\
		"GRAY"Color 1:\t"GRAY"%08x\n\
		Color 2:\t%08x\n\
		"GRAY"Hapus\t"GRAY"(Pilih ini jika ingin menghapus permanen)\n\
		Sembunyikan\t(Jika ingin disembunyikan)\n\
		"GRAY"Bagikan Koordinat\t"GRAY"(Jika ingin membagikan koordinat)\n\
		Template Fashion\t(Untuk Mengatur Template)",
		pToys[playerid][1][toy_x], pToys[playerid][1][toy_y], pToys[playerid][1][toy_z],
		pToys[playerid][1][toy_rx], pToys[playerid][1][toy_ry], pToys[playerid][1][toy_rz],
		pToys[playerid][1][toy_sx], pToys[playerid][1][toy_sy], pToys[playerid][1][toy_sz],
		pToys[playerid][1][matcolor1][4], pToys[playerid][1][matcolor2][4]);
		RadialDialogShow(playerid, "ToysEdit", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Edit Fashion (Kacamata)", string, "Pilih", "Kembali");
	}
	if(listitem == 2)
    {
		if(pToys[playerid][2][toy_model] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki accessories!");

		AccountData[playerid][pToySelected] = 2;

		new string[666];
		format(string, sizeof(string), "Pengaturan\tParameter\n\
		Edit Posisi\t(Khusus PC)\n\
		"GRAY"Ubah Tulang (Bone)\n\
		Sumbu X:\t%f\n\
		"GRAY"Sumbu Y:\t"GRAY"%f\n\
		Sumbu Z:\t%f\n\
		"GRAY"Rotasi X:\t"GRAY"%f\n\
		Rotasi Y:\t%f\n\
		"GRAY"Rotasi Z:\t"GRAY"%f\n\
		Skala X:\t%f\n\
		"GRAY"Skala Y:\t"GRAY"%f\n\
		Skala Z:\t%f\n\
		"GRAY"Color 1:\t"GRAY"%08x\n\
		Color 2:\t%08x\n\
		"GRAY"Hapus\t"GRAY"(Pilih ini jika ingin menghapus permanen)\n\
		Sembunyikan\t(Jika ingin disembunyikan)\n\
		"GRAY"Bagikan Koordinat\t"GRAY"(Jika ingin membagikan koordinat)\n\
		Template Fashion\t(Untuk Mengatur Template)",
		pToys[playerid][2][toy_x], pToys[playerid][2][toy_y], pToys[playerid][2][toy_z],
		pToys[playerid][2][toy_rx], pToys[playerid][2][toy_ry], pToys[playerid][2][toy_rz],
		pToys[playerid][2][toy_sx], pToys[playerid][2][toy_sy], pToys[playerid][2][toy_sz],
		pToys[playerid][2][matcolor1][4], pToys[playerid][2][matcolor2][4]);
		RadialDialogShow(playerid, "ToysEdit", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Edit Fashion (Aksesoris)", string, "Pilih", "Kembali");
	}
	if(listitem == 3)
    {
		if(pToys[playerid][3][toy_model] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki bag/suitcase!");

		AccountData[playerid][pToySelected] = 3;

		new string[666];
		format(string, sizeof(string), "Pengaturan\tParameter\n\
		Edit Posisi\t(Khusus PC)\n\
		"GRAY"Ubah Tulang (Bone)\n\
		Sumbu X:\t%f\n\
		"GRAY"Sumbu Y:\t"GRAY"%f\n\
		Sumbu Z:\t%f\n\
		"GRAY"Rotasi X:\t"GRAY"%f\n\
		Rotasi Y:\t%f\n\
		"GRAY"Rotasi Z:\t"GRAY"%f\n\
		Skala X:\t%f\n\
		"GRAY"Skala Y:\t"GRAY"%f\n\
		Skala Z:\t%f\n\
		"GRAY"Color 1:\t"GRAY"%08x\n\
		Color 2:\t%08x\n\
		"GRAY"Hapus\t"GRAY"(Pilih ini jika ingin menghapus permanen)\n\
		Sembunyikan\t(Jika ingin disembunyikan)\n\
		"GRAY"Bagikan Koordinat\t"GRAY"(Jika ingin membagikan koordinat)\n\
		Template Fashion\t(Untuk Mengatur Template)",
		pToys[playerid][3][toy_x], pToys[playerid][3][toy_y], pToys[playerid][3][toy_z],
		pToys[playerid][3][toy_rx], pToys[playerid][3][toy_ry], pToys[playerid][3][toy_rz],
		pToys[playerid][3][toy_sx], pToys[playerid][3][toy_sy], pToys[playerid][3][toy_sz],
		pToys[playerid][3][matcolor1][4], pToys[playerid][3][matcolor2][4]);
		RadialDialogShow(playerid, "ToysEdit", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Edit Fashion (Tas/Koper)", string, "Pilih", "Kembali");
	}
	return 1;
}

Dialog:DialogCard(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    if(listitem == 0)
    {
        PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
		CancelSelectTextDraw(playerid);

		if(!AccountData[playerid][pHasKTP])
		{
			RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Kartu Tanda Penduduk", 
			"Anda tidak memiliki Kartu Tanda Penduduk/sudah expired.", "Tutup", "");
			return 1;
		}

		ShowDocument(playerid, playerid, DOC_KTP);
    } 
    if(listitem == 1)
    {
        PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
		CancelSelectTextDraw(playerid);

		new count = 0, frmxt[522];
        foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
		{
			if (i % 2 == 0) {
            format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
            }
            else {
                format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
            }
			if(count < (100)) NearestUser[playerid][count++] = i;
		}

        if(count > 0)
		{
            RadialDialogShow(playerid, "ShowToIDCard", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan KTP", 
			frmxt, "Pilih", "Batal");
		}
    }
    if(listitem == 2)
    {
        PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
		CancelSelectTextDraw(playerid);

		if(!CheckPlayerLicense(playerid))
		{
			RadialDialogShow(playerid, "UnusedDialog", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Licenses", 
			"Anda tidak memiliki lisensi.", "Tutup", "");
			return 1;
		}

		ShowDocument(playerid, playerid, DOC_LICENSE);
    }
    if(listitem == 3)
    {
        PlayerPlaySound(playerid, 21000, 0.0, 0.0, 0.0);
		CancelSelectTextDraw(playerid);
		
		new count = 0, frmxt[522];
        foreach(new i : Player) if(i != playerid) if(IsPlayerNearPlayer(playerid, i, 2.5)) 
		{
			if (i % 2 == 0) {
            format(frmxt, sizeof(frmxt), "%s"WHITE"Player ID - (%d)\n", frmxt, i);
            }
            else {
                format(frmxt, sizeof(frmxt), "%s"GRAY"Player ID - (%d)\n", frmxt, i);
            }
			if(count < (100)) NearestUser[playerid][count++] = i;
		}

        if(count > 0)
		{
            RadialDialogShow(playerid, "ShowToLicense", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Tunjukkan Lisensi", 
			frmxt, "Pilih", "Batal");
		}
    }
    return 1;
}

Dialog:MenuPemerintah(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

	if(listitem == 0)
	{
		if(Iter_Count(PemerDuty) > 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemerintah sedang anda yang online!");
		if(AccountData[playerid][pHasKTP]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu sudah memiliki KTP!");

		AccountData[playerid][pHasKTP] = true;
		AccountData[playerid][pKTPTime] = gettime() + (7 * 86400);
		ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan KTP berhasil dilakukan.");
	}
	if(listitem == 1)
	{
		if(!AccountData[playerid][pKnockdown])
		{
			if(!AccountData[playerid][pHasKTP]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Kartu Tanda Penduduk/sudah expired!");

			ShowJobCenterTD(playerid);
			SelectTextDraw(playerid, X11_LIGHTGREEN);
		}
	}
	return 1;
}

Dialog:CreateSKS(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

	new targetid, duration, text[64], esxs[512];

    if(sscanf(inputtext, "ids[64]", targetid, duration, text))
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
	}
    
    if(!IsPlayerConnected(targetid))
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut tidak terkoneksi ke server!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
		return 1;
	}

    if(!AccountData[targetid][pSpawned])
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut belum spawn!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
		return 1;
	}

    if(!IsPlayerNearPlayer(playerid, targetid, 2.5)) 
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Anda tidak berada dekat dengan pemain tersebut!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
		return 1;
	}

    if(DocumentInfo[targetid][SKS])
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut sudah memiliki SKS!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
		return 1;
	}

    if(duration < 1 || duration > 24)
	{
		Dialog_Show(playerid, "CreateSKS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Expired SKS tidak valid (1 - 24 hari)!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Layak bekerja tanpa batasan medis",
		"Masukan", "Batal");
		return 1;
	}
    
    DocumentInfo[targetid][SKS] = true;
    DocumentInfo[targetid][SKSDur] = gettime() + (duration * 86400);
    strcopy(DocumentInfo[targetid][SKSText], text);
    strcopy(DocumentInfo[targetid][SKSIssuer], GetPlayerRoleplayName(playerid));
    strcopy(DocumentInfo[targetid][SKSIssuerRank], GetRankName(playerid));
    strcopy(DocumentInfo[targetid][SKSIssueDate], GetAdvTime());

    mysql_format(g_SQL, esxs, sizeof(esxs), "INSERT INTO `documents` SET `Owner_ID` = %d, `Type` = 2, `SKS_Dur` = %d, `SKS_Text` = '%e', `SKS_Issuer` = '%e', `SKS_IssuerRank` = '%e', `SKS_IssueDate` = '%e'",
    AccountData[targetid][pID], DocumentInfo[targetid][SKSDur], DocumentInfo[targetid][SKSText], DocumentInfo[targetid][SKSIssuer], DocumentInfo[targetid][SKSIssuerRank], DocumentInfo[targetid][SKSIssueDate]);
    mysql_pquery(g_SQL, esxs);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan SKS berhasil dilakukan.");
    ShowTDN(targetid, NOTIFICATION_INFO, "Anda telah diberikan SKS dari petugas.");
	return 1;
}

Dialog:CreateSP(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

	new targetid, duration, text[64], esxs[512];

    if(sscanf(inputtext, "ids[64]", targetid, duration, text))
    {
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat Surat Psikologi\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}
    
    if(!IsPlayerConnected(targetid))
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut tidak terkoneksi ke server!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}

    if(!AccountData[targetid][pSpawned])
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut belum spawn!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}

    if(!IsPlayerNearPlayer(playerid, targetid, 2.5)) 
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Anda tidak berada dekat dengan pemain tersebut!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}

    if(DocumentInfo[targetid][SP])
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut sudah memiliki Surat Psikologi!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}

    if(duration < 1 || duration > 24)
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Expired SKS tidak valid (1 - 24 hari)!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 24 Lulus tes psikologi dan dinyatakan layak",
		"Masukan", "Batal");
		return 1;
	}
    
    DocumentInfo[targetid][SP] = true;
    DocumentInfo[targetid][SPDur] = gettime() + (duration * 86400);
    strcopy(DocumentInfo[targetid][SPText], text);
    strcopy(DocumentInfo[targetid][SPIssuer], GetPlayerRoleplayName(playerid));
    strcopy(DocumentInfo[targetid][SPIssuerRank], GetRankName(playerid));
    strcopy(DocumentInfo[targetid][SPIssueDate], GetAdvTime());

    mysql_format(g_SQL, esxs, sizeof(esxs), "INSERT INTO `documents` SET `Owner_ID` = %d, `Type` = 5, `SP_Dur` = %d, `SP_Text` = '%e', `SP_Issuer` = '%e', `SP_IssuerRank` = '%e', `SP_IssueDate` = '%e'",
    AccountData[targetid][pID], DocumentInfo[targetid][SPDur], DocumentInfo[targetid][SPText], DocumentInfo[targetid][SPIssuer], DocumentInfo[targetid][SPIssuerRank], DocumentInfo[targetid][SPIssueDate]);
    mysql_pquery(g_SQL, esxs);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan Surat Psikologi (SP) berhasil dilakukan.");
    ShowTDN(targetid, NOTIFICATION_INFO, "Anda telah diberikan Surat Psikologi (SP) dari petugas.");
	return 1;
}

Dialog:CreateBPJS(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new targetid, bpjstype, duration, esxs[512];
	
    if(sscanf(inputtext, "idd", targetid, bpjstype, duration))
	{
		Dialog_Show(playerid, "CreateBPJS", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SP", 
		""WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat BPJS\n"GOLD"[playerid] [class (1-3)] [expired(hari)]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}
    
    if(!IsPlayerConnected(targetid))
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut tidak terkoneksi ke server!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}

    if(!AccountData[targetid][pSpawned])
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut belum spawn!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}

    if(!IsPlayerNearPlayer(playerid, targetid, 2.5)) 
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Anda tidak berada dekat dengan pemain tersebut!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}

    if(DocumentInfo[targetid][BPJS])
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Pemain tersebut sudah memiliki Surat BPJS!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}

	if(bpjstype < 1 || bpjstype > 3)
        {
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Class BPJS hanya sampai 1-3!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}

    if(duration < 1 || duration > 24)
	{
		Dialog_Show(playerid, "CreateSP", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Membuat SKS", 
		""TOMATO"Expired SKS tidak valid (1 - 24 hari)!\n\n"WHITE"Mohon Masukan Format Di Bawah Ini Untuk Membuat SKS\n"GOLD"[playerid] [expired(hari)] [note]\n\n"WHITE"Example:\n"GOLD"20 3 14",
		"Masukan", "Batal");
		return 1;
	}
    
    DocumentInfo[targetid][BPJS] = true;
    DocumentInfo[targetid][BPJSClass] = bpjstype;
    DocumentInfo[targetid][BPJSDur] = gettime() + (duration * 86400);
    strcopy(DocumentInfo[targetid][BPJSIssuer], GetPlayerRoleplayName(playerid));
    strcopy(DocumentInfo[targetid][BPJSIssuerRank], GetRankName(playerid));
    strcopy(DocumentInfo[targetid][BPJSIssueDate], GetAdvTime());

    mysql_format(g_SQL, esxs, sizeof(esxs), "INSERT INTO `documents` SET `Owner_ID` = %d, `Type` = 1, `BPJS_Class` = %d, `BPJS_Dur` = %d, `BPJS_Issuer` = '%e', `BPJS_IssuerRank` = '%e', `BPJS_IssueDate` = '%e'",
    AccountData[targetid][pID], DocumentInfo[targetid][BPJSClass], DocumentInfo[targetid][BPJSDur], DocumentInfo[targetid][BPJSIssuer], DocumentInfo[targetid][BPJSIssuerRank], DocumentInfo[targetid][BPJSIssueDate]);
    mysql_pquery(g_SQL, esxs);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembuatan BPJS berhasil dilakukan.");
    ShowTDN(targetid, NOTIFICATION_INFO, "Anda telah diberikan BPJS dari petugas.");
	return 1;
}

Dialog:EtollCatalog(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new saldo = strval(inputtext);

	if(isnull(inputtext))
	{
		Dialog_Show(playerid, "EtollCatalog", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- e-Toll",
		""WHITE"(Masukan jumlah yang ingin anda beli "CYAN"$1/saldo"WHITE", Minimal 500)", "Input", "Cancel");
		return 1;
	}
	if(!IsNumericEx(inputtext))
	{
		Dialog_Show(playerid, "EtollCatalog", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- e-Toll",
		""TOMATO"ERROR: Masukan angka untuk menginput jumlah\n"WHITE"(Masukan jumlah yang ingin anda beli "CYAN"$1/saldo"WHITE", Minimal 500)", "Input", "Cancel");
		return 1;
	}
	if(saldo < 0 || saldo > 7000)
	{
		Dialog_Show(playerid, "EtollCatalog", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- e-Toll",
		""TOMATO"ERROR: Anda harus memasukan lebih dari 1 dan kurang dari 7000\n"WHITE"(Masukan jumlah yang ingin anda beli "CYAN"$1/saldo"WHITE", Minimal 500)", "Input", "Cancel");
		return 1;
	}
	if(AccountData[playerid][pMoney] < saldo)
	{
		Dialog_Show(playerid, "EtollCatalog", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- e-Toll",
		""TOMATO"ERROR: Uang anda tidak cukup\n"WHITE"(Masukan jumlah yang ingin anda beli "CYAN"$1/saldo"WHITE", Minimal 500)", "Input", "Cancel");
		return 1;
	}

	if(!PlayerHasItem(playerid,"Toll Card")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Toll Card!");
	
	TakePlayerMoneyEx(playerid, saldo);
	AccountData[playerid][pSaldoEToll] += saldo;
	ShowItemBox(playerid, "Cash", sprintf("Removed %s", FormatMoney(saldo)), 1212, 4);

	ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Saldo e-Toll anda sekarang %s.", FormatMoney(AccountData[playerid][pSaldoEToll])));
	return 1;
}

Dialog:SelfTreatment(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	if(AccountData[playerid][pHealth] > 50.0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Darah anda harus di bawah 50!");
	if(AccountData[playerid][pMoney] < 10000) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus punya biaya~g~$10,000 ~w~untuk treatment!");
	if(AccountData[playerid][pActivityTime] != 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");
	if(AccountData[playerid][pKnockdown]) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda sedang knockdown!");
	if(Iter_Count(LSFDDuty) > 0) ShowTDN(playerid, NOTIFICATION_INFO, "Sedang ada anggota medis yang bertugas!");

	SetPlayerPos(playerid, 1307.8403,761.5430,11.3724);
	SetPlayerFacingAngle(playerid, 175.6335);
	TogglePlayerControllable(playerid, false);
	ApplyAnimation(playerid, "CRACK", "crckidle2", 4.1, true, true, true, true, 0, SYNC_ALL);

	SetPlayerVirtualWorldEx(playerid, playerid+5);

	SetPlayerCameraPos(playerid, 1315.64, 761.39, 12.88);
	SetPlayerCameraLookAt(playerid, 1314.67, 761.42, 12.64);

	if(AccountData[playerid][pGender] == 1) 
	{
		AccountData[playerid][pTreatActor] = CreateDynamicActor(276, 1308.1525,760.3638,10.8714,0.2925, 1, 100.0, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), -1);
	}
	else if(AccountData[playerid][pGender] == 2) 
	{
		AccountData[playerid][pTreatActor] = CreateDynamicActor(150, 1308.1525,760.3638,10.8714,0.2925, 1, 100.0, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), -1);
	}

	AccountData[playerid][pActivityTime] = 1;
	pTreatmentTimer[playerid] = true;
	PB_SetLabel(playerid, "TREATMENT");
	ShowProgressBar(playerid);

	AC_LastStateTime[playerid] = GetTickCount() - 9999;
	Anticheat[playerid][acImmunity] = gettime() + 5;

	return 1;
}


