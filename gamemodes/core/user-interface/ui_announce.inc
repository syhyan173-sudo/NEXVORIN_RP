
#include "core/cef/cef_api"

#define ANNOUNCE_TEXT_MAX		144
#define ANNOUNCE_CELLS			6
#define ANNOUNCE_CHUNK			(ANNOUNCE_CELLS * 4)
#define ANNOUNCE_FIELD_TEXT		1
#define ANNOUNCE_REPLAY_SEC		8

new bool:AnnounceUIReady[MAX_PLAYERS],
	AnnouncePendText[MAX_PLAYERS][ANNOUNCE_TEXT_MAX + 1],
	AnnouncePendAt[MAX_PLAYERS];

forward OnAnnounceUIReady(playerid, browserid);
forward AnnounceUIHideAll();


stock AnnouncePackChunk(const text[], start, cells[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < ANNOUNCE_CELLS; i++)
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

stock AnnounceSendField(playerid, field, const text[])
{
	new cells[ANNOUNCE_CELLS], len = strlen(text), chunks = (len + ANNOUNCE_CHUNK - 1) / ANNOUNCE_CHUNK;

	for(new k = 0; k < chunks; k++)
	{
		AnnouncePackChunk(text, k * ANNOUNCE_CHUNK, cells);

		CEF_EmitEvent(playerid, ANNOUNCE_CEF_BROWSER, "announce:text",
			1, (field * 16) + k,
			1, cells[0], 1, cells[1], 1, cells[2],
			1, cells[3], 1, cells[4], 1, cells[5]);
	}
	return chunks;
}


stock ShowAnnounceUI(playerid, const teks[])
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(!AnnounceUIReady[playerid])
	{
		format(AnnouncePendText[playerid], ANNOUNCE_TEXT_MAX + 1, "%s", teks);
		AnnouncePendAt[playerid] = gettime();
		return 1;
	}

	CEF_SetBrowserVisible(playerid, ANNOUNCE_CEF_BROWSER, true);
	AnnounceSendField(playerid, ANNOUNCE_FIELD_TEXT, teks);
	CEF_EmitEvent(playerid, ANNOUNCE_CEF_BROWSER, "announce:show");
	return 1;
}

public AnnounceUIHideAll()
{
	foreach(new i : Player)
	{
		AnnouncePendAt[i] = 0;

		if(AnnounceUIReady[i])
		{
			CEF_EmitEvent(i, ANNOUNCE_CEF_BROWSER, "announce:hide");
			CEF_SetBrowserVisible(i, ANNOUNCE_CEF_BROWSER, false);
		}
	}
	return 1;
}


CreateAnnounceUI()
{
	CEF_AddResource(CEF_RESOURCE_ANNOUNCE);
	CEF_RegisterEvent("announce:ready", "OnAnnounceUIReady");
	return 1;
}

AnnounceUIOnCefInitialize(playerid, success)
{
	AnnounceUIReady[playerid] = false;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, ANNOUNCE_CEF_BROWSER, CEF_URL_ANNOUNCE, false, true);
	CEF_SetBrowserVisible(playerid, ANNOUNCE_CEF_BROWSER, false);
	return 1;
}

AnnounceUIOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, ANNOUNCE_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, ANNOUNCE_CEF_BROWSER, false);
	return 1;
}

public OnAnnounceUIReady(playerid, browserid)
{
	if(!IsPlayerConnected(playerid) || browserid != ANNOUNCE_CEF_BROWSER) return 0;

	AnnounceUIReady[playerid] = true;

	if(AnnouncePendAt[playerid] > 0 && gettime() - AnnouncePendAt[playerid] <= ANNOUNCE_REPLAY_SEC)
	{
		ShowAnnounceUI(playerid, AnnouncePendText[playerid]);
	}
	AnnouncePendAt[playerid] = 0;
	return 1;
}
