

#include "core/cef/cef_api"

#define CEF_RESOURCE_NOTIFY		"ui_notify"
#define CEF_URL_NOTIFY			"http://cef/ui_notify/index.html"

#define NOTIFY_CHANNEL_TOP		0
#define NOTIFY_CHANNEL_ITEM		1
#define NOTIFY_TOP_SLOTS		4
#define NOTIFY_ITEM_SLOTS		5
#define NOTIFY_SLOTS			(NOTIFY_TOP_SLOTS + NOTIFY_ITEM_SLOTS)
#define NOTIFY_FADE_MS			400
#define NOTIFY_TEXT_CELLS		6
#define NOTIFY_TEXT_CHUNK		(NOTIFY_TEXT_CELLS * 4)
#define NOTIFY_MAX_CHUNK		16
#define NOTIFY_MAX_TEXT			256
#define NOTIFY_TIME_TDN			8000

enum
{
	NOTIFICATION_INFO,
	NOTIFICATION_ERROR,
	NOTIFICATION_SUCCESS,
	NOTIFICATION_SYNTAX,
	NOTIFICATION_WARNING,
	NOTIFICATION_MESSAGES
}

enum
{
	NOTIFY_FIELD_TITLE,
	NOTIFY_FIELD_MESSAGE,
	NOTIFY_FIELD_TAG
}

new bool:NotifyReady[MAX_PLAYERS],
    bool:NotifyHintVisible[MAX_PLAYERS],
    NotifyHintText[MAX_PLAYERS][96],
    NotifyHintKey[MAX_PLAYERS][24],
	NotifyExpire[MAX_PLAYERS][NOTIFY_SLOTS];

forward OnNotifyReady(playerid, browserid);


stock NotifyPackChunk(const text[], start, cells[])
{
	new len = strlen(text), idx, c, v;

	for(new i = 0; i < NOTIFY_TEXT_CELLS; i++)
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


stock NotifyClean(const src[], dst[], dstlen)
{
	new len = strlen(src), o = 0, c;

	for(new i = 0; i < len && o < dstlen - 1; i++)
	{
		c = src[i];

		if(c == '~' && i + 2 < len && src[i + 2] == '~')
		{
			if(src[i + 1] == 'n') dst[o++] = ' ';

			i += 2;
			continue;
		}

		if(c == '`') c = 39;		// apostrof

		dst[o++] = c;
	}

	dst[o] = EOS;
	return o;
}


stock NotifySendField(playerid, slot, field, const text[])
{
	new cells[NOTIFY_TEXT_CELLS], len = strlen(text), chunks = (len + NOTIFY_TEXT_CHUNK - 1) / NOTIFY_TEXT_CHUNK;

	if(chunks > NOTIFY_MAX_CHUNK) chunks = NOTIFY_MAX_CHUNK;

	for(new k = 0; k < chunks; k++)
	{
		NotifyPackChunk(text, k * NOTIFY_TEXT_CHUNK, cells);

		CEF_EmitEvent(playerid, NOTIFY_CEF_BROWSER, "notify:text",
			1, slot,
			1, (field * 16) + k,
			1, cells[0], 1, cells[1], 1, cells[2],
			1, cells[3], 1, cells[4], 1, cells[5]);
	}
	return chunks;
}


stock NotifyFindSlot(playerid, channel)
{
	new from = 0, to = NOTIFY_TOP_SLOTS, now = GetTickCount();

	if(channel == NOTIFY_CHANNEL_ITEM)
	{
		from = NOTIFY_TOP_SLOTS;
		to = NOTIFY_SLOTS;
	}

	for(new i = from; i < to; i++)
	{
		if(NotifyExpire[playerid][i] <= now) return i;
	}
	return -1;
}

stock NotifyResetSlots(playerid)
{
	for(new i = 0; i < NOTIFY_SLOTS; i++)
	{
		NotifyExpire[playerid][i] = 0;
	}
	return 1;
}


stock NotifyPush(playerid, channel, type, const title[], const message[], const tag[], duration)
{
	if(!IsPlayerConnected(playerid) || !NotifyReady[playerid]) return 0;

	new slot = NotifyFindSlot(playerid, channel);

	if(slot == -1) return 0;

	new cTitle[64], cMessage[NOTIFY_MAX_TEXT], cTag[32];

	NotifyClean(title, cTitle, sizeof cTitle);
	NotifyClean(message, cMessage, sizeof cMessage);
	NotifyClean(tag, cTag, sizeof cTag);

	NotifyExpire[playerid][slot] = GetTickCount() + duration + NOTIFY_FADE_MS;

	CEF_EmitEvent(playerid, NOTIFY_CEF_BROWSER, "notify:open",
		1, slot,
		1, type,
		1, duration,
		1, channel);

	if(cTitle[0] != EOS) NotifySendField(playerid, slot, NOTIFY_FIELD_TITLE, cTitle);

	NotifySendField(playerid, slot, NOTIFY_FIELD_MESSAGE, cMessage);

	if(cTag[0] != EOS) NotifySendField(playerid, slot, NOTIFY_FIELD_TAG, cTag);

	return 1;
}


function ShowTDNTag(playerid, type, const reason[], const tag[])
{
	if(!NotifyPush(playerid, NOTIFY_CHANNEL_TOP, type, "", reason, tag, NOTIFY_TIME_TDN)) return 0;

	switch(type)
	{
		case NOTIFICATION_ERROR: PlayerPlaySound(playerid, 1085, 0, 0, 0);
		case NOTIFICATION_SUCCESS: PlayerPlaySound(playerid, 5203, 0, 0, 0);
		case NOTIFICATION_WARNING: PlayerPlaySound(playerid, 4203, 0, 0, 0);
		case NOTIFICATION_SYNTAX: PlayerPlaySound(playerid, 5201, 0, 0, 0);
		case NOTIFICATION_INFO: PlayerPlaySound(playerid, 1139, 0, 0, 0);
	}
	return 1;
}

function ShowSyntaxTD(playerid, const text[])
{
	if(ShowTDNTag(playerid, NOTIFICATION_SYNTAX, text, "USAGE")) return 1;

	new fallback[256];
	format(fallback, sizeof fallback, "(Syntax) {AFAFAF}%s", text);
	return SendClientMessage(playerid, 0xFF6347AA, fallback);
}

function ShowMessageTD(playerid, color, const tag[], const text[])
{
	if(ShowTDNTag(playerid, NOTIFICATION_MESSAGES, text, tag)) return 1;

	return SendClientMessage(playerid, color, "%s", text);
}

function ShowTDN(playerid, type, const reason[])
{
	return ShowTDNTag(playerid, type, reason, "SERVER");
}


stock NotifyHintSendField(playerid, field, const text[])
{
    new cells[NOTIFY_TEXT_CELLS], len = strlen(text);
    new chunks = (len + NOTIFY_TEXT_CHUNK - 1) / NOTIFY_TEXT_CHUNK;
    if(chunks < 1) chunks = 1;
    if(chunks > 4) chunks = 4;

    for(new k = 0; k < chunks; k++)
    {
        NotifyPackChunk(text, k * NOTIFY_TEXT_CHUNK, cells);
        CEF_EmitEvent(playerid, NOTIFY_CEF_BROWSER, "notify:hint:field",
            1, field, 1, k,
            1, cells[0], 1, cells[1], 1, cells[2],
            1, cells[3], 1, cells[4], 1, cells[5]);
    }
    return 1;
}

stock NotifyHintRender(playerid)
{
    if(!IsPlayerConnected(playerid) || !NotifyReady[playerid]) return 0;

    CEF_EmitEvent(playerid, NOTIFY_CEF_BROWSER, "notify:hint:show");
    NotifyHintSendField(playerid, 0, NotifyHintText[playerid]);
    NotifyHintSendField(playerid, 1, NotifyHintKey[playerid]);
    return 1;
}

stock NotifyHintShow(playerid, const text[], const key[] = "ALT")
{
    if(!IsPlayerConnected(playerid)) return 0;

    NotifyClean(text, NotifyHintText[playerid], sizeof NotifyHintText[]);
    NotifyClean(key, NotifyHintKey[playerid], sizeof NotifyHintKey[]);
    NotifyHintVisible[playerid] = true;

    if(NotifyReady[playerid]) NotifyHintRender(playerid);
    return 1;
}

stock NotifyHintHide(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    NotifyHintVisible[playerid] = false;
    if(NotifyReady[playerid])
        CEF_EmitEvent(playerid, NOTIFY_CEF_BROWSER, "notify:hint:hide");
    return 1;
}


CreateNotifyUI()
{
	CEF_AddResource(CEF_RESOURCE_NOTIFY);

	CEF_RegisterEvent("notify:ready", "OnNotifyReady");
	return 1;
}

NotifyOnCefInitialize(playerid, success)
{
	NotifyReady[playerid] = false;
	NotifyResetSlots(playerid);

	if(!success) return 1;

	CEF_CreateBrowser(playerid, NOTIFY_CEF_BROWSER, CEF_URL_NOTIFY, false, true);
	return 1;
}

NotifyOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, NOTIFY_CEF_BROWSER, false);
	return 1;
}

public OnNotifyReady(playerid, browserid)
{
	#pragma unused browserid

	if(!IsPlayerConnected(playerid)) return 0;

	NotifyReady[playerid] = true;
    if(NotifyHintVisible[playerid]) NotifyHintRender(playerid);
	return 1;
}

hook OnPlayerConnect(playerid)
{
	NotifyReady[playerid] = false;
    NotifyHintVisible[playerid] = false;
    NotifyHintText[playerid][0] = EOS;
    NotifyHintKey[playerid][0] = EOS;
	NotifyResetSlots(playerid);
	return 1;
}
