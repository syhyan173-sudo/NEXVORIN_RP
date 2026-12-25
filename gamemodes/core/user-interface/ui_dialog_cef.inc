
#if defined _UI_DIALOG_CEF_INC
	#endinput
#endif
#define _UI_DIALOG_CEF_INC

#include "core/cef/cef_api"

#define DIALOG_CEF_MAX_ROWS		60
#define DIALOG_CEF_ROW_PARTS	8
#define DIALOG_CEF_BODY_PARTS	64
#define DIALOG_CEF_HEAD_PARTS	2
#define DIALOG_CEF_INPUT_BYTES	128
#define DIALOG_CEF_ARGS_INPUT	9

enum
{
	DLGKIND_TITLE,
	DLGKIND_BODY,
	DLGKIND_BTN1,
	DLGKIND_BTN2,
	DLGKIND_HEAD,
	DLGKIND_ROW
}

new bool:DialogCefReady[MAX_PLAYERS],
	bool:DialogCefShown[MAX_PLAYERS],
	DialogCefStyle[MAX_PLAYERS],
	DialogCefRows[MAX_PLAYERS],
	DialogCefInput[MAX_PLAYERS][DIALOG_CEF_INPUT_BYTES + 1];

forward OnDialogCefReady(playerid, browserid);
forward OnDialogCefOk(playerid, browserid, idx);
forward OnDialogCefCancel(playerid, browserid);
forward OnDialogCefInput(playerid, browserid, part, c0, c1, c2, c3, c4, c5, c6, c7);


stock CreateDialogCefUI()
{
	CEF_AddResource(CEF_RESOURCE_DIALOG);

	CEF_RegisterEvent("dlg:ready", "OnDialogCefReady");
	CEF_RegisterEvent("dlg:ok", "OnDialogCefOk", 1);
	CEF_RegisterEvent("dlg:cancel", "OnDialogCefCancel");
	CEF_RegisterEvent("dlg:input", "OnDialogCefInput",
		1, 1, 1, 1, 1, 1, 1, 1, 1);
	return 1;
}

stock DialogOnCefInitialize(playerid, success)
{
	DialogCefReady[playerid] = false;
	DialogCefShown[playerid] = false;

	if (!success) return 1;

	CEF_CreateBrowser(playerid, DIALOG_CEF_BROWSER, CEF_URL_DIALOG, false, true);
	CEF_SetBrowserVisible(playerid, DIALOG_CEF_BROWSER, false);
	return 1;
}

stock DialogOnBrowserCreated(playerid)
{
	DialogCefShown[playerid] = false;

	CEF_FocusBrowser(playerid, DIALOG_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DIALOG_CEF_BROWSER, false);
	return 1;
}


stock DialogCefLineLen(const info[], pos)
{
	new l = 0;
	while (info[pos + l] != EOS && info[pos + l] != '\n') l++;
	return l;
}

stock DialogCefLineCopy(const info[], pos, dst[], maxlen)
{
	new l = DialogCefLineLen(info, pos),
		n = (l < maxlen - 1) ? l : maxlen - 1;

	for (new i = 0; i < n; i++) dst[i] = info[pos + i];
	dst[n] = EOS;
	return l;
}

stock DialogCefPackPart(const text[], part, cells[])
{
	new len = strlen(text),
		base = part * 32;

	for (new c = 0; c < 8; c++)
	{
		new value = 0;
		for (new b = 0; b < 4; b++)
		{
			new at = base + c * 4 + b;
			if (at < len) value |= (text[at] & 0xFF) << (b * 8);
		}
		cells[c] = value;
	}
	return 1;
}

stock DialogCefEmitText(playerid, kind, idx, const text[], maxparts)
{
	new len = strlen(text),
		parts = (len + 31) / 32,
		cells[8];

	if (parts > maxparts) parts = maxparts;
	if (parts < 1) parts = 1;

	for (new p = 0; p < parts; p++)
	{
		DialogCefPackPart(text, p, cells);
		CEF_EmitEvent(playerid, DIALOG_CEF_BROWSER, "dlg:text",
			1, kind, 1, idx, 1, p,
			1, cells[0], 1, cells[1], 1, cells[2], 1, cells[3],
			1, cells[4], 1, cells[5], 1, cells[6], 1, cells[7]);
	}
	return parts;
}


stock DialogCEF_Show(playerid, const function[], style, const caption[], const info[], const button1[], const button2[])
{
	#pragma unused function

	if (!DialogCefReady[playerid]) return 0;
	if (style < _:DIALOG_STYLE_MSGBOX || style > _:DIALOG_STYLE_TABLIST_HEADERS) return 0;

	new total = strlen(info),
		lines = 0,
		pos = 0,
		rowcap = DIALOG_CEF_ROW_PARTS * 32,
		bool:listy = (style == _:DIALOG_STYLE_LIST || style == _:DIALOG_STYLE_TABLIST || style == _:DIALOG_STYLE_TABLIST_HEADERS),
		bool:hashead = (style == _:DIALOG_STYLE_TABLIST_HEADERS);

	if (listy)
	{
		while (pos < total)
		{
			new l = DialogCefLineLen(info, pos);
			if (l > rowcap) return 0;
			lines++;
			pos += l + 1;
		}
		if (hashead) lines--;
		if (lines <= 0 || lines > DIALOG_CEF_MAX_ROWS) return 0;
	}
	else if (total > DIALOG_CEF_BODY_PARTS * 32) return 0;

	DialogCefStyle[playerid] = style;
	DialogCefRows[playerid] = listy ? lines : 0;
	DialogCefInput[playerid][0] = EOS;

	CEF_EmitEvent(playerid, DIALOG_CEF_BROWSER, "dlg:open", 1, style, 1, DialogCefRows[playerid]);

	DialogCefEmitText(playerid, DLGKIND_TITLE, 0, caption, DIALOG_CEF_HEAD_PARTS);
	DialogCefEmitText(playerid, DLGKIND_BTN1, 0, button1, DIALOG_CEF_HEAD_PARTS);
	DialogCefEmitText(playerid, DLGKIND_BTN2, 0, button2, DIALOG_CEF_HEAD_PARTS);

	if (!listy)
	{
		DialogCefEmitText(playerid, DLGKIND_BODY, 0, info, DIALOG_CEF_BODY_PARTS);
	}
	else
	{
		new line[DIALOG_CEF_ROW_PARTS * 32 + 1],
			row = 0;

		pos = 0;
		if (hashead)
		{
			pos += DialogCefLineCopy(info, pos, line, sizeof(line)) + 1;
			DialogCefEmitText(playerid, DLGKIND_HEAD, 0, line, DIALOG_CEF_ROW_PARTS);
		}
		while (pos < total && row < lines)
		{
			pos += DialogCefLineCopy(info, pos, line, sizeof(line)) + 1;
			DialogCefEmitText(playerid, DLGKIND_ROW, row, line, DIALOG_CEF_ROW_PARTS);
			row++;
		}
	}

	CEF_SetBrowserVisible(playerid, DIALOG_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, DIALOG_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, DIALOG_CEF_BROWSER, "dlg:show");

	DialogCefShown[playerid] = true;
	return 1;
}

stock DialogCEF_Hide(playerid)
{
	if (!DialogCefShown[playerid]) return 0;

	DialogCefShown[playerid] = false;
	CEF_EmitEvent(playerid, DIALOG_CEF_BROWSER, "dlg:hide");
	CEF_FocusBrowser(playerid, DIALOG_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DIALOG_CEF_BROWSER, false);
	return 1;
}


public OnDialogCefReady(playerid, browserid)
{
	#pragma unused browserid
	DialogCefReady[playerid] = true;
	return 1;
}

public OnDialogCefInput(playerid, browserid, part, c0, c1, c2, c3, c4, c5, c6, c7)
{
	#pragma unused browserid
	if (part < 0 || part * 32 >= DIALOG_CEF_INPUT_BYTES) return 1;

	new cells[8];
	cells[0] = c0; cells[1] = c1; cells[2] = c2; cells[3] = c3;
	cells[4] = c4; cells[5] = c5; cells[6] = c6; cells[7] = c7;

	for (new c = 0; c < 8; c++)
	{
		for (new b = 0; b < 4; b++)
		{
			new at = part * 32 + c * 4 + b;
			if (at < DIALOG_CEF_INPUT_BYTES)
			{
				DialogCefInput[playerid][at] = (cells[c] >> (b * 8)) & 0xFF;
			}
		}
	}
	DialogCefInput[playerid][DIALOG_CEF_INPUT_BYTES] = EOS;
	return 1;
}

public OnDialogCefOk(playerid, browserid, idx)
{
	#pragma unused browserid
	if (!DialogCefShown[playerid]) return 1;

	new bool:input = (DialogCefStyle[playerid] == _:DIALOG_STYLE_INPUT || DialogCefStyle[playerid] == _:DIALOG_STYLE_PASSWORD),
		bool:listy = (DialogCefStyle[playerid] == _:DIALOG_STYLE_LIST || DialogCefStyle[playerid] == _:DIALOG_STYLE_TABLIST || DialogCefStyle[playerid] == _:DIALOG_STYLE_TABLIST_HEADERS),
		text[DIALOG_CEF_INPUT_BYTES + 1],
		listitem = -1;

	if (listy && idx >= 0 && idx < DialogCefRows[playerid]) listitem = idx;

	if (input)
	{
		for (new i = 0; i <= DIALOG_CEF_INPUT_BYTES; i++) text[i] = DialogCefInput[playerid][i];
	}
	else
	{
		text[0] = EOS;
	}

	DialogCEF_Hide(playerid);
	Dialog_DispatchCEF(playerid, 1, listitem, text);
	return 1;
}

public OnDialogCefCancel(playerid, browserid)
{
	#pragma unused browserid
	if (!DialogCefShown[playerid]) return 1;

	DialogCEF_Hide(playerid);
	Dialog_DispatchCEF(playerid, 0, -1, "");
	return 1;
}
