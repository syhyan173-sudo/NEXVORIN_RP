
#include "core/cef/cef_api"

#if defined _UI_CHARSPAWN_INC
	#endinput
#endif
#define _UI_CHARSPAWN_INC

#define CEF_RESOURCE_CHARSPAWN	"ui_charspawn"
#define CEF_URL_CHARSPAWN		"http://cef/ui_charspawn/index.html"
#define CS_ARG_INT				1
#define CS_DEBUG_HIDE_OVERLAYS		0

#define CS_CHAR_X				-1802.8550
#define CS_CHAR_Y				581.7987
#define CS_CHAR_Z				35.1668
#define CS_CHAR_ANGLE			338.2871
#define CS_CAM_TIME				9000
#define CS_CAM_SWITCH			4000

#define CS_FIELD_NAME			0
#define CS_FIELD_JOB			1
#define CS_FIELD_ORIGIN			2
#define CS_FIELD_BIRTHDAY		3
#define CS_FIELD_LOCATION		4

#define CS_VW_BASE				20000

new bool:CSReady[MAX_PLAYERS],
	bool:CSCharOpen[MAX_PLAYERS],
	bool:CSSpawnOpen[MAX_PLAYERS];

new CSPreviewActor[MAX_PLAYERS],
	bool:CSPreviewOn[MAX_PLAYERS];

forward CharacterListHandle(playerid, response, listitem);
forward SpawnSelectionHandle(playerid, response, listitem);
forward GetJobNameByID(job);
forward GetLocation(Float:fX, Float:fY, Float:fZ);

forward CSOnCefInitialize(playerid, success);
forward CSOnBrowserCreated(playerid);
forward OnCSReady(playerid, browserid);
forward OnCSPick(playerid, browserid, slot);
forward OnCSSpawn(playerid, browserid, index);
forward OnCSPreview(playerid, browserid, index);
forward OnCSSelect(playerid, browserid, slot);
forward CSPreviewSpawnCamera(playerid, idx, dur);

CharSpawnIsReady(playerid)
{
	return CSReady[playerid];
}

CSEmitText(playerid, slot, field, const text[])
{
	new cells[6], len = strlen(text), idx, ch, v;

	for(new k; k < 6; k++)
	{
		v = 0;
		for(new b; b < 4; b++)
		{
			idx = k * 4 + b;
			ch = 0;
			if(idx < len && idx < 24) ch = text[idx] & 0x7F;
			v |= (ch << (8 * b));
		}
		cells[k] = v;
	}

	CEF_EmitEvent(playerid, CS_CEF_BROWSER, "cs:text",
		1, slot, 1, field,
		1, cells[0], 1, cells[1], 1, cells[2], 1, cells[3], 1, cells[4], 1, cells[5]);
	return 1;
}

HideCharSelectUI(playerid)
{
	if(!CSCharOpen[playerid]) return 1;
	CSCharOpen[playerid] = false;

	if(IsPlayerConnected(playerid))
	{
		CEF_FocusBrowser(playerid, CS_CEF_BROWSER, false);
		CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, false);
	}
	return 1;
}

HideSpawnSelectUI(playerid)
{
	if(!CSSpawnOpen[playerid]) return 1;
	CSSpawnOpen[playerid] = false;

	if(IsPlayerConnected(playerid))
	{
		CEF_FocusBrowser(playerid, CS_CEF_BROWSER, false);
		CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, false);
	}
	return 1;
}

stock CSDebugHideOverlays(playerid)
{
	new browsers[] = {RADIAL_CEF_BROWSER, PHONE_CEF_BROWSER, INV_CEF_BROWSER, TARGET_CEF_BROWSER,
		ATMCEF_BROWSER, GARAGE_CEF_BROWSER, CARDEALER_CEF_BROWSER, GAS_CEF_BROWSER, TOLL_CEF_BROWSER,
		DOCS_CEF_BROWSER, DIALOG_CEF_BROWSER, AUTH_CEF_BROWSER, PB_CEF_BROWSER, ELECTRONIC_SHOP_BROWSER};
	for(new i; i < sizeof(browsers); i++)
	{
		CEF_FocusBrowser(playerid, browsers[i], false);
		CEF_SetBrowserVisible(playerid, browsers[i], false);
	}
	return 1;
}

ShowCharSelectUI(playerid)
{
	if(!IsPlayerConnected(playerid) || !CSReady[playerid]) return 0;

	new count, exists, loc[32], jobname[32];
	for(new i; i < MAX_CHARS; i++) if(!isnull(PlayerChar[playerid][i])) count++;

	CSSpawnOpen[playerid] = false;
	CSCharOpen[playerid] = true;
#if CS_DEBUG_HIDE_OVERLAYS
	CSDebugHideOverlays(playerid);
#endif
	CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, CS_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, CS_CEF_BROWSER, "cs:show", 1, count, 1, MAX_CHARS);

	for(new i; i < MAX_CHARS; i++)
	{
		exists = !isnull(PlayerChar[playerid][i]);
		CEF_EmitEvent(playerid, CS_CEF_BROWSER, "cs:slot",
			1, i, 1, exists,
			1, PlayerCharCash[playerid][i], 1, PlayerCharBank[playerid][i],
			1, PlayerCharBankNo[playerid][i], 1, PlayerCharGender[playerid][i],
			1, PlayerCharJob[playerid][i], 1, PlayerCharLevel[playerid][i]);

		if(!exists) continue;

		format(loc, sizeof(loc), "%s", GetLocation(PlayerCharPos[playerid][i][0], PlayerCharPos[playerid][i][1], PlayerCharPos[playerid][i][2]));
		format(jobname, sizeof(jobname), "%s", GetJobNameByID(PlayerCharJob[playerid][i]));

		CSEmitText(playerid, i, CS_FIELD_NAME, PlayerChar[playerid][i]);
		CSEmitText(playerid, i, CS_FIELD_JOB, jobname);
		CSEmitText(playerid, i, CS_FIELD_ORIGIN, PlayerCharOrigin[playerid][i]);
		CSEmitText(playerid, i, CS_FIELD_BIRTHDAY, PlayerCharBirthday[playerid][i]);
		CSEmitText(playerid, i, CS_FIELD_LOCATION, loc);
	}
	return 1;
}

ShowSpawnSelectUI(playerid)
{
	if(!IsPlayerConnected(playerid) || !CSReady[playerid]) return 0;

	HideCharSelectUI(playerid);
	CSSpawnOpen[playerid] = true;
	CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, CS_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, CS_CEF_BROWSER, "cs:spawnshow");
	return 1;
}

CSDestroyCharPreview(playerid)
{
	if(CSPreviewOn[playerid])
	{
		DestroyActor(CSPreviewActor[playerid]);
		CSPreviewOn[playerid] = false;
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	CSDestroyCharPreview(playerid);
	return 1;
}

CSShowCharPreview(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	CSDestroyCharPreview(playerid);
	SetPlayerVirtualWorld(playerid, CS_VW_BASE + playerid);
	TogglePlayerSpectating(playerid, true);

	new Float:fx = floatsin(-CS_CHAR_ANGLE, degrees);
	new Float:fy = floatcos(CS_CHAR_ANGLE, degrees);
	SetPlayerCameraPos(playerid, CS_CHAR_X + fx * 4.0, CS_CHAR_Y + fy * 4.0, CS_CHAR_Z + 1.0);
	SetPlayerCameraLookAt(playerid, CS_CHAR_X, CS_CHAR_Y, CS_CHAR_Z + 0.6);
	return 1;
}

CSUpdateCharPreview(playerid, slot)
{
	CSDestroyCharPreview(playerid);
	if(slot < 0 || slot >= MAX_CHARS) return 0;
	if(isnull(PlayerChar[playerid][slot])) return 0;

	CSPreviewActor[playerid] = CreateActor(PlayerCharSkin[playerid][slot], CS_CHAR_X, CS_CHAR_Y, CS_CHAR_Z, CS_CHAR_ANGLE);
	if(CSPreviewActor[playerid] == INVALID_ACTOR_ID) return 0;

	CSPreviewOn[playerid] = true;
	SetActorVirtualWorld(CSPreviewActor[playerid], CS_VW_BASE + playerid);
	ApplyActorAnimation(CSPreviewActor[playerid], "PED", "IDLE_stance", 4.1, true, false, false, false, 0);
	return 1;
}

public OnCSSelect(playerid, browserid, slot)
{
	CSUpdateCharPreview(playerid, slot);
	return 1;
}

CSEnterSpawnSelector(playerid)
{
	CSDestroyCharPreview(playerid);
	TogglePlayerSpectating(playerid, true);
	CSPreviewSpawnCamera(playerid, 0, CS_CAM_TIME);
	return 1;
}

public OnCSPreview(playerid, browserid, index)
{
	if(!CSSpawnOpen[playerid]) return 1;
	CSPreviewSpawnCamera(playerid, index, CS_CAM_SWITCH);
	return 1;
}

public OnCSPick(playerid, browserid, slot)
{
	if(!CSCharOpen[playerid]) return 1;

	HideCharSelectUI(playerid);
	return CharacterListHandle(playerid, 1, slot);
}

public OnCSSpawn(playerid, browserid, index)
{
	if(!CSSpawnOpen[playerid]) return 1;

	HideSpawnSelectUI(playerid);
	return SpawnSelectionHandle(playerid, 1, index);
}

public OnCSReady(playerid, browserid)
{
	CSReady[playerid] = true;
	return 1;
}

CSOnCefInitialize(playerid, success)
{
	CSReady[playerid] = false;
	CSCharOpen[playerid] = false;
	CSSpawnOpen[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, CS_CEF_BROWSER, CEF_URL_CHARSPAWN, false, true);
	CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, false);
	return 1;
}

CSOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, CS_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, CS_CEF_BROWSER, false);
	return 1;
}

CreateCharSpawnUI()
{
	CEF_AddResource(CEF_RESOURCE_CHARSPAWN);

	CEF_RegisterEvent("cs:ready", "OnCSReady");
	CEF_RegisterEvent("cs:pick", "OnCSPick", CS_ARG_INT);
	CEF_RegisterEvent("cs:spawn", "OnCSSpawn", CS_ARG_INT);
	CEF_RegisterEvent("cs:preview", "OnCSPreview", CS_ARG_INT);
	CEF_RegisterEvent("cs:select", "OnCSSelect", CS_ARG_INT);
	return 1;
}
