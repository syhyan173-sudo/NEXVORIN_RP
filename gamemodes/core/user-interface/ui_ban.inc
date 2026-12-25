
#include "core/cef/cef_api"

#define BAN_CELLS		6
#define BAN_CHUNK		24

forward OnBanPopReady(playerid, browserid);
forward OnBanLoginReady(playerid, browserid);
forward OnBanLoginQuit(playerid, browserid);


stock BanPackChunk(const text[], start, cells[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < BAN_CELLS; i++)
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

stock BanUISendField(playerid, browserid, const evt[], field, const text[])
{
	new cells[BAN_CELLS], len = strlen(text), chunks = (len + BAN_CHUNK - 1) / BAN_CHUNK;

	for(new k = 0; k < chunks; k++)
	{
		BanPackChunk(text, k * BAN_CHUNK, cells);

		CEF_EmitEvent(playerid, browserid, evt,
			1, (field * 16) + k,
			1, cells[0], 1, cells[1], 1, cells[2],
			1, cells[3], 1, cells[4], 1, cells[5]);
	}
	return chunks;
}


stock ShowBanPopupUI(playerid, const alasan[], const admin[], const durasi[], const tanggal[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	BanUISendField(playerid, BANPOP_CEF_BROWSER, "banpop:text", 0, alasan);
	BanUISendField(playerid, BANPOP_CEF_BROWSER, "banpop:text", 1, admin);
	BanUISendField(playerid, BANPOP_CEF_BROWSER, "banpop:text", 2, durasi);
	BanUISendField(playerid, BANPOP_CEF_BROWSER, "banpop:text", 3, tanggal);

	CEF_SetBrowserVisible(playerid, BANPOP_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, BANPOP_CEF_BROWSER, "banpop:show");
	return 1;
}

stock ShowBanLoginUI(playerid, const judul[], const nama[], const ip[], const admin[], const tanggal[], const durasi[], const alasan[], const footer[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 0, judul);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 1, nama);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 2, ip);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 3, admin);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 4, tanggal);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 5, durasi);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 6, alasan);
	BanUISendField(playerid, BANLOGIN_CEF_BROWSER, "banlogin:text", 7, footer);

	CEF_SetBrowserVisible(playerid, BANLOGIN_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, BANLOGIN_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, BANLOGIN_CEF_BROWSER, "banlogin:show");
	return 1;
}


CreateBanUI()
{
	CEF_AddResource(CEF_RESOURCE_BANPOP);
	CEF_AddResource(CEF_RESOURCE_BANLOGIN);
	CEF_RegisterEvent("banpop:ready", "OnBanPopReady");
	CEF_RegisterEvent("banlogin:ready", "OnBanLoginReady");
	CEF_RegisterEvent("banlogin:quit", "OnBanLoginQuit");
	return 1;
}

BanUIOnCefInitialize(playerid, success)
{
	if(!success) return 1;

	CEF_CreateBrowser(playerid, BANPOP_CEF_BROWSER, CEF_URL_BANPOP, false, true);
	CEF_SetBrowserVisible(playerid, BANPOP_CEF_BROWSER, false);
	CEF_CreateBrowser(playerid, BANLOGIN_CEF_BROWSER, CEF_URL_BANLOGIN, false, true);
	CEF_SetBrowserVisible(playerid, BANLOGIN_CEF_BROWSER, false);
	return 1;
}

BanUIOnBrowserCreated(playerid, browserid)
{
	CEF_FocusBrowser(playerid, browserid, false);
	CEF_SetBrowserVisible(playerid, browserid, false);
	return 1;
}

public OnBanPopReady(playerid, browserid)
{
	return (IsPlayerConnected(playerid) && browserid == BANPOP_CEF_BROWSER) ? 1 : 0;
}

public OnBanLoginReady(playerid, browserid)
{
	return (IsPlayerConnected(playerid) && browserid == BANLOGIN_CEF_BROWSER) ? 1 : 0;
}

public OnBanLoginQuit(playerid, browserid)
{
	if(!IsPlayerConnected(playerid) || browserid != BANLOGIN_CEF_BROWSER) return 0;

	return KickEx(playerid, 100);
}
