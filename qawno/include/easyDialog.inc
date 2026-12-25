/*
	easyDialog.inc - Dialogs made easier!

	With this useful include, scripters can easily create
	dialogs and show them to players.

	This include will prevent dialog spoofing, ID collision
	and a lot more.

	Created by Emmet on Friday, January 24, 2014.
*/

#if !defined isnull
	#define isnull(%1) \
		((!(%1[0])) || (((%1[0]) == '\1') && (!(%1[1]))))
#endif

#define Dialog:%0(%1) \
	forward dialog_%0(%1); public dialog_%0(%1)

#define Dialog_Show(%0,%1, \
	Dialog_Open(%0, #%1,

#define Dialog_Opened(%0) \
	(CallRemoteFunction("Dialog_IsOpened", "i", (%0)))

static
	s_DialogName[MAX_PLAYERS][32 char],
	s_DialogOpened[MAX_PLAYERS]
;

forward OnDialogPerformed(playerid, const dialog[], response, success);

#if defined DIALOG_CEF_HOOK
	// Diisi oleh ui_dialog_cef.inc (UI CEF gaya FiveM). Mengembalikan 0 = pakai dialog SA-MP.
	forward DialogCEF_Show(playerid, const function[], style, const caption[], const info[], const button1[], const button2[]);
	forward DialogCEF_Hide(playerid);
#endif

forward @dialog_format(); @dialog_format() {
	new emptyString[] = '\1';
	format(emptyString, sizeof(emptyString), emptyString);
}

forward Dialog_IsOpened(playerid);
public Dialog_IsOpened(playerid)
{
	return (s_DialogOpened[playerid]);
}

stock Dialog_Close(playerid)
{
	s_DialogName[playerid]{0} = 0;
	s_DialogOpened[playerid] = 0;

	#if defined DIALOG_CEF_HOOK
	DialogCEF_Hide(playerid);
	#endif

	return HidePlayerDialog(playerid);
}

stock Dialog_Open(playerid, const function[], style, const caption[], const info[], const button1[], const button2[], {Float,_}:...)
{
	static
	    string[4096],
		args
	;

	if (!strlen(info))
	{
	    return 0;
	}
	if ((args = numargs()) > 7)
	{
	    while (--args >= 7)
		{
			#emit LCTRL 5
			#emit LOAD.alt args
			#emit SHL.C.alt 2
			#emit ADD.C 12
			#emit ADD
			#emit LOAD.I
			#emit PUSH.pri
		}
		#emit PUSH.S info
		#emit PUSH.C 4096
		#emit PUSH.C string

		#emit LOAD.S.pri 8
		#emit CONST.alt 16
		#emit SUB
		#emit PUSH.pri

		#emit SYSREQ.C format
		#emit LCTRL 5
		#emit SCTRL 4
	}
	else
	{
		format(string, sizeof(string), "%s", info);
	}

	#if defined DIALOG_CEF_HOOK
	// Coba UI CEF dulu (gaya FiveM). Jika tidak bisa, lanjut ke dialog SA-MP.
	if (DialogCEF_Show(playerid, function, style, caption, string, button1, button2))
	{
		s_DialogOpened[playerid] = 1;
		strpack(s_DialogName[playerid], function, 32 char);
		return 1;
	}
	// dialog SA-MP dipakai: tutup UI CEF yang masih terbuka
	DialogCEF_Hide(playerid);
	#endif

	ShowPlayerDialog(playerid, 32700, DIALOG_STYLE:style, caption, string, button1, button2);
	s_DialogOpened[playerid] = 1;

	strpack(s_DialogName[playerid], function, 32 char);

	return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
	static
		s_Public = cellmax;

	if (s_Public == cellmax)
	{
	    s_Public = funcidx("OnDialogPerformed");
	}

	// Sanitize inputs.
	for (new i = 0, l = strlen(inputtext); i < l; i ++)
	{
	    if (inputtext[i] == '%')
		{
			inputtext[i] = '#';
		}
	}
	if (dialogid == 32700 && strlen(s_DialogName[playerid]) > 0)
	{
		new
		    string[40];

		strcat(string, "dialog_");
		strcat(string, s_DialogName[playerid]);

		Dialog_Close(playerid);

		// handler dicek saat runtime; sebelumnya callback yang tidak ada tetap dipanggil
		new bool:handler = (funcidx(string) != -1);

		if ((s_Public == -1) || CallLocalFunction("OnDialogPerformed", "dsdd", playerid, string[7], response, handler))
		{
			if (handler) CallLocalFunction(string, "ddds", playerid, response, listitem, (!inputtext[0]) ? ("\1") : (inputtext));
		}
	}

	// handler dialog milik gamemode (DR_OnDialogResponse, mis. toys_custom.inc).
	// Sebelumnya dicek dengan #if defined saat kompilasi sehingga tidak pernah terpanggil.
	if (funcidx("DR_OnDialogResponse") != -1)
	{
		return CallLocalFunction("DR_OnDialogResponse", "iiiis", playerid, dialogid, response, listitem, inputtext);
	}
	return 0;
}

#if defined DIALOG_CEF_HOOK
// Dipanggil dari ui_dialog_cef.inc saat pemain memilih / membatalkan di UI CEF.
// Alurnya sama dengan OnDialogResponse di atas.
stock Dialog_DispatchCEF(playerid, response, listitem, const inputtext[])
{
	new
		string[40],
		text[129],
		len = strlen(inputtext);

	if (!strlen(s_DialogName[playerid])) return 0;

	if (len > 128) len = 128;
	for (new i = 0; i < len; i++)
	{
		text[i] = (inputtext[i] == '%') ? '#' : inputtext[i];
	}
	text[len] = EOS;

	strcat(string, "dialog_");
	strcat(string, s_DialogName[playerid]);

	Dialog_Close(playerid);

	new bool:handler = (funcidx(string) != -1);

	if ((funcidx("OnDialogPerformed") == -1) || CallLocalFunction("OnDialogPerformed", "dsdd", playerid, string[7], response, handler))
	{
		if (handler) CallLocalFunction(string, "ddds", playerid, response, listitem, (!text[0]) ? ("\1") : (text));
	}
	return 1;
}
#endif

#if defined _ALS_OnDialogResponse
	#undef OnDialogResponse
#else
	#define _ALS_OnDialogResponse
#endif

#define OnDialogResponse DR_OnDialogResponse

#if defined DR_OnDialogResponse
	forward DR_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif
	