
#include "core/cef/cef_api"

#if defined _UI_AUTH_CEF_INC
	#endinput
#endif
#define _UI_AUTH_CEF_INC

#define AUTH_LOADING_MS         10000
#define AUTH_PACK_CELLS         8
#define AUTH_TEXT_MAX           32
#define AUTH_ARG_INT            1
#define AUTH_EMIT_INT(%0)       1, %0
//#define AUTH_MUSIC_URL          "https://files.catbox.moe/t0cbvm.mp3"

#define AUTH_MODE_LOGIN         0
#define AUTH_MODE_REGISTER      1
#define AUTH_MODE_RECPASS       2
#define AUTH_MODE_VERIFY        3
#define AUTH_MODE_VERIFY_LOGIN  4
#define AUTH_MODE_RECOVERY      5

#define AUTH_ERR_NONE           0
#define AUTH_ERR_NUMERIC        1
#define AUTH_ERR_LENGTH         2
#define AUTH_ERR_CHARS          3

new bool:AuthCefReady[MAX_PLAYERS],
	bool:AuthLoadActive[MAX_PLAYERS],
	bool:AuthPending[MAX_PLAYERS],
	bool:AuthFormOpen[MAX_PLAYERS],
	AuthLoadTimer[MAX_PLAYERS],
	AuthLoadStart[MAX_PLAYERS],
	AuthCurMode[MAX_PLAYERS],
	AuthCurErr[MAX_PLAYERS],
	AuthCurTimeout[MAX_PLAYERS];
new bool:AuthWantLoad[MAX_PLAYERS],
	bool:AuthLoadShown[MAX_PLAYERS];

forward AuthLoadFinish(playerid);
forward OnAuthReady(playerid, browserid);
forward OnAuthSubmit(playerid, browserid, c0, c1, c2, c3, c4, c5, c6, c7);
forward OnAuthPin(playerid, browserid, pin);
forward OnAuthCancel(playerid, browserid);
forward OnAuthRequestName(playerid, browserid);
forward Auth_Dispatch(playerid, const inputtext[]);
forward Auth_Cancel(playerid);


stock AuthPackText(const source[], packed[AUTH_PACK_CELLS])
{
	new len = strlen(source), index, value, character;

	for(new cell = 0; cell < AUTH_PACK_CELLS; cell++)
	{
		value = 0;
		for(new byte = 0; byte < 4; byte++)
		{
			character = 0;
			if(index < len) character = source[index] & 0xFF;
			value |= (character << (byte * 8));
			index++;
		}
		packed[cell] = value;
	}
	return 1;
}

stock AuthUnpackText(const packed[AUTH_PACK_CELLS], dest[], size)
{
	new index;

	for(new cell = 0; cell < AUTH_PACK_CELLS; cell++)
	{
		for(new byte = 0; byte < 4; byte++)
		{
			new character = (packed[cell] >> (byte * 8)) & 0xFF;
			if(character == 0) continue;
			if(index >= size - 1) break;
			dest[index++] = character;
		}
	}
	dest[index] = 0;
	return index;
}


stock AuthErrorText(err, text[], size)
{
	switch(err)
	{
		case AUTH_ERR_NUMERIC: format(text, size, ""RED"<!> Kode hanya boleh berisi angka!\n\n");
		case AUTH_ERR_LENGTH:  format(text, size, ""RED"<!> Panjang sandi harus 7 hingga 32 karakter!\n\n");
		case AUTH_ERR_CHARS:   format(text, size, ""RED"<!> Sandi hanya boleh berisi A-Z, a-z, 0-9, _, [ ], ( ), ., @ dan #!\n\n");
		default: text[0] = EOS;
	}
	return 1;
}

stock AuthStopLoginTimer(playerid)
{
	if(pLoginTimer[playerid] > 0) KillTimer(pLoginTimer[playerid]);
	pLoginTimer[playerid] = -1;
	return 1;
}

stock AuthStartLoginTimer(playerid)
{
	if(AuthCurMode[playerid] != AUTH_MODE_LOGIN || AuthCurTimeout[playerid] <= 0) return 0;

	if(pLoginTimer[playerid] > 0) KillTimer(pLoginTimer[playerid]);
	pLoginTimer[playerid] = SetTimerEx("OnPlayerNotLogin", AuthCurTimeout[playerid], false, "i", playerid);
	return 1;
}


stock AuthEmitName(playerid)
{
	new name[MAX_PLAYER_NAME], len;
	format(name, sizeof(name), "%s", AccountData[playerid][pUCP]);
	len = strlen(name);

	for(new i = 0; i < len && i < AUTH_TEXT_MAX; i++)
	{
		CEF_EmitEvent(playerid, AUTH_CEF_BROWSER, "auth:namechar", AUTH_EMIT_INT(i), AUTH_EMIT_INT(name[i] & 0xFF));
	}
	CEF_EmitEvent(playerid, AUTH_CEF_BROWSER, "auth:namelen", AUTH_EMIT_INT(len));
	return 1;
}

stock AuthReveal(playerid)
{
	AuthPending[playerid] = false;

	if(!AuthCefReady[playerid])
	{
		AuthPending[playerid] = true;
		return 1;
	}

	CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, AUTH_CEF_BROWSER, true);

	AuthEmitName(playerid);
	CEF_EmitEvent(playerid, AUTH_CEF_BROWSER, "auth:show", AUTH_EMIT_INT(AuthCurMode[playerid]), AUTH_EMIT_INT(AuthCurErr[playerid]));

	AuthFormOpen[playerid] = true;
	AuthStartLoginTimer(playerid);
	return 1;
}

stock Auth_Prompt(playerid, mode, err = AUTH_ERR_NONE, timeout = 0)
{
	AuthCurMode[playerid] = mode;
	AuthCurErr[playerid] = err;
	AuthCurTimeout[playerid] = timeout;

	if(AuthLoadActive[playerid])
	{
		AuthPending[playerid] = true;
		return 1;
	}
	return AuthReveal(playerid);
}

stock AuthResetSession(playerid)
{
	if(AuthLoadTimer[playerid] > 0) KillTimer(AuthLoadTimer[playerid]);
	AuthLoadTimer[playerid] = -1;
	AuthLoadActive[playerid] = false;
	AuthLoadShown[playerid] = false;
	AuthPending[playerid] = false;
	AuthFormOpen[playerid] = false;
	AuthCefReady[playerid] = false;
	AuthWantLoad[playerid] = false;
	return 1;
}

stock AuthHideUI(playerid)
{
	AuthWantLoad[playerid] = false;
	AuthFormOpen[playerid] = false;
	AuthLoadActive[playerid] = false;
	AuthPending[playerid] = false;
	if(AuthLoadTimer[playerid] > 0) KillTimer(AuthLoadTimer[playerid]);
	AuthLoadTimer[playerid] = -1;
	StopAudioStreamForPlayer(playerid);

	if(!AuthCefReady[playerid]) return 0;

	CEF_FocusBrowser(playerid, AUTH_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, false);
	return 1;
}


stock AuthLoadingStart(playerid)
{
	if(AuthLoadTimer[playerid] > 0) KillTimer(AuthLoadTimer[playerid]);

	AuthLoadActive[playerid] = true;
	AuthFormOpen[playerid] = false;
	AuthLoadStart[playerid] = GetTickCount();

	//PlayAudioStreamForPlayer(playerid, AUTH_MUSIC_URL);

	CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, true);
	AuthEmitName(playerid);
	CEF_EmitEvent(playerid, AUTH_CEF_BROWSER, "loading:start", AUTH_EMIT_INT(0));

	AuthLoadTimer[playerid] = SetTimerEx("AuthLoadFinish", AUTH_LOADING_MS, false, "i", playerid);
	return 1;
}

public AuthLoadFinish(playerid)
{
	AuthLoadTimer[playerid] = -1;
	AuthLoadActive[playerid] = false;

	if(!IsPlayerConnected(playerid) || !AuthWantLoad[playerid]) return 1;

	if(AuthCefReady[playerid])
	{
		CEF_EmitEvent(playerid, AUTH_CEF_BROWSER, "loading:done");
		CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, true);
		CEF_FocusBrowser(playerid, AUTH_CEF_BROWSER, true);
	}

	if(AuthPending[playerid]) return AuthReveal(playerid);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	AuthResetSession(playerid);
	AuthWantLoad[playerid] = true;
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	#pragma unused reason
	AuthStopLoginTimer(playerid);
	AuthResetSession(playerid);
	return 1;
}


stock AuthCefOnCefInitialize(playerid, success)
{
	AuthCefReady[playerid] = false;
	AuthFormOpen[playerid] = false;
	AuthLoadShown[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, AUTH_CEF_BROWSER, CEF_URL_AUTH, false, true);
	CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, false);
	return 1;
}

stock AuthBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, AUTH_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, AUTH_CEF_BROWSER, false);
	return 1;
}

public OnAuthReady(playerid, browserid)
{
	#pragma unused browserid
	AuthCefReady[playerid] = true;

	if(AuthWantLoad[playerid] && !AuthLoadShown[playerid] && IsPlayerConnected(playerid))
	{
		AuthLoadShown[playerid] = true;
		return AuthLoadingStart(playerid);
	}

	if(AuthPending[playerid]) return AuthReveal(playerid);
	return 1;
}


public OnAuthSubmit(playerid, browserid, c0, c1, c2, c3, c4, c5, c6, c7)
{
	#pragma unused browserid
	if(!AuthFormOpen[playerid]) return 1;
	AuthFormOpen[playerid] = false;
	AuthStopLoginTimer(playerid);
	StopAudioStreamForPlayer(playerid);

	new packed[AUTH_PACK_CELLS], text[AUTH_TEXT_MAX + 1];
	packed[0] = c0; packed[1] = c1; packed[2] = c2; packed[3] = c3;
	packed[4] = c4; packed[5] = c5; packed[6] = c6; packed[7] = c7;

	AuthUnpackText(packed, text, sizeof(text));
	return Auth_Dispatch(playerid, text);
}

public OnAuthPin(playerid, browserid, pin)
{
	#pragma unused browserid
	if(!AuthFormOpen[playerid]) return 1;
	AuthFormOpen[playerid] = false;
	AuthStopLoginTimer(playerid);
	StopAudioStreamForPlayer(playerid);

	new text[16];
	valstr(text, pin);
	return Auth_Dispatch(playerid, text);
}

public OnAuthRequestName(playerid, browserid)
{
	#pragma unused browserid
	AuthEmitName(playerid);
	return 1;
}

public OnAuthCancel(playerid, browserid)
{
	#pragma unused browserid
	if(!AuthFormOpen[playerid]) return 1;
	AuthFormOpen[playerid] = false;
	StopAudioStreamForPlayer(playerid);
	return Auth_Cancel(playerid);
}

CreateAuthUI()
{
	CEF_AddResource(CEF_RESOURCE_AUTH);

	CEF_RegisterEvent("auth:ready", "OnAuthReady");
	CEF_RegisterEvent("auth:submit", "OnAuthSubmit", AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT, AUTH_ARG_INT);
	CEF_RegisterEvent("auth:pin", "OnAuthPin", AUTH_ARG_INT);
	CEF_RegisterEvent("auth:cancel", "OnAuthCancel");
	CEF_RegisterEvent("auth:requestname", "OnAuthRequestName");
	return 1;
}
