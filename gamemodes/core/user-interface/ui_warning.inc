
#include "core/cef/cef_api"

#define WARN_TEXT_MAX		64
#define WARN_NAME_MAX		32
#define WARN_CELLS			6
#define WARN_CHUNK			(WARN_CELLS * 4)
#define WARN_SHOW_MS		7500
#define WARN_MODE_WARN		0
#define WARN_MODE_KICK		1
#define WARN_REPLAY_SEC		8

new bool:WarnUIReady[MAX_PLAYERS],
	WarnPendReason[MAX_PLAYERS][WARN_TEXT_MAX + 1],
	WarnPendName[MAX_PLAYERS][WARN_NAME_MAX + 1],
	WarnPendMode[MAX_PLAYERS],
	WarnPendAt[MAX_PLAYERS];

forward OnWarnUIReady(playerid, browserid);
forward HideWarningUI(playerid);


stock WarnPackChunk(const text[], start, cells[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < WARN_CELLS; i++)
	{
		v = 0;

		for(new j = 0; j < 4; j++)
		{
			idx = start + (i * 4) + j;
			c = 0;

			if(idx < len)
			{
				c = text[idx];

				if(c < 32 || c > 126)
				{
					c = '?';
				}
			}

			v |= (c << (j * 8));
		}

		cells[i] = v;
	}
	return 1;
}

stock WarnSendField(playerid, field, const text[])
{
	new cells[WARN_CELLS], len = strlen(text), chunks = (len + WARN_CHUNK - 1) / WARN_CHUNK;

	for(new k = 0; k < chunks; k++)
	{
		WarnPackChunk(text, k * WARN_CHUNK, cells);

		CEF_EmitEvent(playerid, WARN_CEF_BROWSER, "warn:text",
			1, (field * 16) + k,
			1, cells[0], 1, cells[1], 1, cells[2],
			1, cells[3], 1, cells[4], 1, cells[5]);
	}
	return chunks;
}

stock WarnPushShow(playerid, mode, const alasan[], const aname[])
{
	CEF_SetBrowserVisible(playerid, WARN_CEF_BROWSER, true);
	WarnSendField(playerid, 0, alasan);
	WarnSendField(playerid, 1, aname);
	CEF_EmitEvent(playerid, WARN_CEF_BROWSER, "warn:show", 1, mode);
	return 1;
}

stock WarnShowOrQueue(playerid, mode, const alasan[], const aname[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(!WarnUIReady[playerid])
	{
		format(WarnPendReason[playerid], WARN_TEXT_MAX + 1, "%s", alasan);
		format(WarnPendName[playerid], WARN_NAME_MAX + 1, "%s", aname);
		WarnPendMode[playerid] = mode;
		WarnPendAt[playerid] = gettime();
		return 1;
	}

	return WarnPushShow(playerid, mode, alasan, aname);
}


stock ShowWarningUI(playerid, const aname[], const alasan[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(AccountData[playerid][pShowWarnTD])
	{
		KillTimer(AccountData[playerid][pWarnTDTimer]);
		AccountData[playerid][pWarnTDTimer] = -1;
	}

	AllGuiHide(playerid);
	AccountData[playerid][pShowWarnTD] = true;
	AccountData[playerid][pWarnTDTimer] = SetTimerEx("HideWarningUI", WARN_SHOW_MS, false, "d", playerid);

	return WarnShowOrQueue(playerid, WARN_MODE_WARN, alasan, aname);
}

stock ShowKickUI(playerid, const aname[], const alasan[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	AllGuiHide(playerid);
	return WarnShowOrQueue(playerid, WARN_MODE_KICK, alasan, aname);
}

public HideWarningUI(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
	if(!AccountData[playerid][pShowWarnTD]) return 0;

	AccountData[playerid][pShowWarnTD] = false;
	AccountData[playerid][pWarnTDTimer] = -1;

	if(WarnUIReady[playerid])
	{
		CEF_EmitEvent(playerid, WARN_CEF_BROWSER, "warn:hide");
		CEF_SetBrowserVisible(playerid, WARN_CEF_BROWSER, false);
	}

	AllGuiShow(playerid);
	return 1;
}


CreateWarningUI()
{
	CEF_AddResource(CEF_RESOURCE_WARN);
	CEF_RegisterEvent("warn:ready", "OnWarnUIReady");
	return 1;
}

WarnUIOnCefInitialize(playerid, success)
{
	WarnUIReady[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, WARN_CEF_BROWSER, CEF_URL_WARN, false, true);
	CEF_SetBrowserVisible(playerid, WARN_CEF_BROWSER, false);
	return 1;
}

WarnUIOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, WARN_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, WARN_CEF_BROWSER, false);
	return 1;
}

public OnWarnUIReady(playerid, browserid)
{
	if(!IsPlayerConnected(playerid) || browserid != WARN_CEF_BROWSER) return 0;

	WarnUIReady[playerid] = true;

	if(WarnPendAt[playerid] > 0 && gettime() - WarnPendAt[playerid] <= WARN_REPLAY_SEC)
	{
		WarnPushShow(playerid, WarnPendMode[playerid], WarnPendReason[playerid], WarnPendName[playerid]);
	}
	WarnPendAt[playerid] = 0;
	return 1;
}
