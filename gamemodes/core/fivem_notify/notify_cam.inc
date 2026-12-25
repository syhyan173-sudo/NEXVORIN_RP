
#if defined _NOTIFY_CAM_INC
	#endinput
#endif
#define _NOTIFY_CAM_INC

#define CEF_RESOURCE_NOTIFCAM		"ui_notify_cam"
#define CEF_URL_NOTIFCAM			"http://cef/ui_notify_cam/index.html"

#define NOTIFCAM_TEXT_CELLS		6
#define NOTIFCAM_CHUNK				24
#define NOTIFCAM_MAX_CHUNK			4
#define NOTIFCAM_DURATION			5000
#define NOTIFCAM_HIDE_PAD			800

enum
{
	NOTIFCAM_APP_WHATSAPP,
	NOTIFCAM_APP_X,
	NOTIFCAM_APP_YELLOW,
	NOTIFCAM_APP_BANK,
	NOTIFCAM_APP_UBER
};

new bool:NotifCamReady[MAX_PLAYERS],
	bool:NotifCamPhoneOpen[MAX_PLAYERS];

new NotifCamHideGen[MAX_PLAYERS];

forward OnNotifCamReady(playerid, browserid);
forward NotifCamHideTimer(playerid, gen);


stock NotifCamCreate()
{
	CEF_AddResource(CEF_RESOURCE_NOTIFCAM);
	CEF_RegisterEvent("notifcam:ready", "OnNotifCamReady");
	return 1;
}

stock NotifCamOnCefInitialize(playerid, bool:success)
{
	NotifCamReady[playerid] = false;
	NotifCamPhoneOpen[playerid] = false;
	NotifCamHideGen[playerid]++;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, NOTIFCAM_CEF_BROWSER, CEF_URL_NOTIFCAM, false, true);
	CEF_SetBrowserVisible(playerid, NOTIFCAM_CEF_BROWSER, false);
	return 1;
}

stock NotifCamOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, NOTIFCAM_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, NOTIFCAM_CEF_BROWSER, false);
	return 1;
}

public OnNotifCamReady(playerid, browserid)
{
	#pragma unused browserid

	if(!IsPlayerConnected(playerid)) return 0;

	NotifCamReady[playerid] = true;
	return 1;
}


stock NotifCamSetPhoneOpen(playerid, bool:open)
{
	if(!IsPlayerConnected(playerid)) return 0;

	NotifCamPhoneOpen[playerid] = open;

	if(open)
	{
		NotifCamHideGen[playerid]++;
		if(NotifCamReady[playerid]) CEF_SetBrowserVisible(playerid, NOTIFCAM_CEF_BROWSER, false);
	}

	if(!NotifCamReady[playerid]) return 0;

	CEF_EmitEvent(playerid, NOTIFCAM_CEF_BROWSER, "notifcam:open", 1, open ? 1 : 0);
	return 1;
}


stock NotifCamPackChunk(const text[], start, cells[NOTIFCAM_TEXT_CELLS])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < NOTIFCAM_TEXT_CELLS; i++)
	{
		v = 0;

		for(new j = 0; j < 4; j++)
		{
			idx = start + (i * 4) + j;
			c = 0;

			if(idx < len)
			{
				c = text[idx];
				if(c < 32 || c > 126) c = '?';
			}

			v |= (c << (j * 8));
		}

		cells[i] = v;
	}
	return 1;
}

stock NotifCamSendField(playerid, field, const text[])
{
	new cells[NOTIFCAM_TEXT_CELLS], len = strlen(text), chunks = (len + NOTIFCAM_CHUNK - 1) / NOTIFCAM_CHUNK;

	if(chunks > NOTIFCAM_MAX_CHUNK) chunks = NOTIFCAM_MAX_CHUNK;

	for(new k = 0; k < chunks; k++)
	{
		NotifCamPackChunk(text, k * NOTIFCAM_CHUNK, cells);

		CEF_EmitEvent(playerid, NOTIFCAM_CEF_BROWSER, "notifcam:text",
			1, (field * 16) + k,
			1, cells[0], 1, cells[1], 1, cells[2],
			1, cells[3], 1, cells[4], 1, cells[5]);
	}
	return chunks;
}


stock NotifCam_Push(playerid, app, const title[], const msg[], duration = NOTIFCAM_DURATION)
{
	if(!IsPlayerConnected(playerid)) return 0;
	if(!NotifCamReady[playerid] || NotifCamPhoneOpen[playerid]) return 0;

	NotifCamHideGen[playerid]++;

	CEF_SetBrowserVisible(playerid, NOTIFCAM_CEF_BROWSER, true);

	CEF_EmitEvent(playerid, NOTIFCAM_CEF_BROWSER, "notifcam:begin", 1, app, 1, duration);
	NotifCamSendField(playerid, 0, title);
	NotifCamSendField(playerid, 1, msg);
	CEF_EmitEvent(playerid, NOTIFCAM_CEF_BROWSER, "notifcam:commit");

	SetTimerEx("NotifCamHideTimer", duration + NOTIFCAM_HIDE_PAD, false, "ii", playerid, NotifCamHideGen[playerid]);
	return 1;
}

public NotifCamHideTimer(playerid, gen)
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(gen != NotifCamHideGen[playerid]) return 0;

	CEF_SetBrowserVisible(playerid, NOTIFCAM_CEF_BROWSER, false);
	return 1;
}
