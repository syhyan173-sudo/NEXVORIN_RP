

#include "core/cef/cef_api"

#define CEF_RESOURCE_COMPASS	"ui_compass"
#define CEF_URL_COMPASS			"http://cef/ui_compass/index.html"

#define COMPASS_ARG_INT(%0)		1, %0
#define COMPASS_ARG_PACK(%0)	1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]

new CompassMode[MAX_PLAYERS];

new bool:CompassReady[MAX_PLAYERS],
	bool:CompassWanted[MAX_PLAYERS],
	CompassHeadingLast[MAX_PLAYERS],
	CompassZoneLast[MAX_PLAYERS][32],
	CompassCityLast[MAX_PLAYERS][32],
	CompassZoneTick[MAX_PLAYERS];

forward OnCompassReady(playerid, browserid);


stock CompassPack(const text[], out[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < 8; i++)
	{
		v = 0;

		for(new j = 0; j < 4; j++)
		{
			idx = (i * 4) + j;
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

		out[i] = v;
	}
	return 1;
}


stock CompassResetCache(playerid)
{
	CompassHeadingLast[playerid] = -1;
	CompassZoneLast[playerid][0] = 0;
	CompassCityLast[playerid][0] = 0;
	CompassZoneTick[playerid] = 0;
	return 1;
}


CreateCompassUI()
{
	CEF_AddResource(CEF_RESOURCE_COMPASS);

	CEF_RegisterEvent("compass:ready", "OnCompassReady");
	return 1;
}

CompassOnCefInitialize(playerid, success)
{
	CompassReady[playerid] = false;
	CompassResetCache(playerid);

	if(!success) return 1;

	CEF_CreateBrowser(playerid, COMPASS_CEF_BROWSER, CEF_URL_COMPASS, false, true);
	CEF_SetBrowserVisible(playerid, COMPASS_CEF_BROWSER, false);
	return 1;
}

CompassOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, COMPASS_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, COMPASS_CEF_BROWSER, false);
	return 1;
}

stock CompassEmitMode(playerid)
{
	if(!IsPlayerConnected(playerid) || !CompassReady[playerid]) return 0;

	CEF_EmitEvent(playerid, COMPASS_CEF_BROWSER, "compass:mode", COMPASS_ARG_INT(CompassMode[playerid]));
	return 1;
}

stock CompassSetMode(playerid, mode)
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(mode < 1 || mode > 2) mode = 1;
	CompassMode[playerid] = mode;
	return CompassEmitMode(playerid);
}

public OnCompassReady(playerid, browserid)
{
	if(!IsPlayerConnected(playerid) || browserid != COMPASS_CEF_BROWSER) return 0;

	CompassReady[playerid] = true;
	CompassEmitMode(playerid);
	CompassApply(playerid);
	SettingHudApplyOne(playerid, 3);
	return 1;
}


stock CompassApply(playerid)
{
	if(!IsPlayerConnected(playerid) || !CompassReady[playerid]) return 0;

	if(CompassWanted[playerid])
	{
		CompassResetCache(playerid);
		CompassEmitMode(playerid);

		CEF_SetBrowserVisible(playerid, COMPASS_CEF_BROWSER, true);
		CEF_EmitEvent(playerid, COMPASS_CEF_BROWSER, "compass:vis", COMPASS_ARG_INT(1));
	}
	else
	{
		CEF_SetBrowserVisible(playerid, COMPASS_CEF_BROWSER, false);
	}
	return 1;
}

ShowCompassUI(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	CompassWanted[playerid] = true;
	CompassApply(playerid);
	return 1;
}

HideCompassUI(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	CompassWanted[playerid] = false;
	CompassApply(playerid);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	CompassMode[playerid] = 1;
	CompassReady[playerid] = false;
	CompassWanted[playerid] = false;
	CompassResetCache(playerid);
	return 1;
}
