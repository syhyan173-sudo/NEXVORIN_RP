
#include "core/cef/cef_api"

#if defined _UI_TOLL_INC
	#endinput
#endif
#define _UI_TOLL_INC

#define TOLL_CEF_RESOURCE		"ui_toll"
#define TOLL_CEF_URL			"http://cef/ui_toll/index.html"
#define TOLL_FEE_ETOLL			80
#define TOLL_FEE_CASH			500
#define TOLL_ARG_INT(%0)		1, %0

#define TOLL_HIDE_DELAY			320
#define TOLL_PAID_HIDE_DELAY	900

enum
{
	TOLL_METHOD_ETOLL,
	TOLL_METHOD_CASH
};

#define TOLL_NOTICE_ETOLL_NO_SALDO	1
#define TOLL_NOTICE_CASH_NO_MONEY	2
#define TOLL_NOTICE_INVALID_GATE	3
#define TOLL_NOTICE_FAILED			4

new bool:TollCefReady[MAX_PLAYERS],
	bool:TollCefOpen[MAX_PLAYERS],
	TollHideTimer[MAX_PLAYERS];

forward TollCefOnCefInitialize(playerid, success);
forward TollCefBrowserCreated(playerid);
forward OnTollCefReady(playerid, browserid);
forward OnTollCefClose(playerid, browserid);
forward OnTollCefPayEToll(playerid, browserid);
forward OnTollCefPayCash(playerid, browserid);
forward OnTollBrowserHide(playerid);
forward TollCefPay(playerid, method);

stock TollStartHideTimer(playerid, delay)
{
	if(TollHideTimer[playerid] > 0) KillTimer(TollHideTimer[playerid]);
	TollHideTimer[playerid] = SetTimerEx("OnTollBrowserHide", delay, false, "i", playerid);
	return 1;
}

stock TollResetSession(playerid)
{
	if(TollHideTimer[playerid] > 0) KillTimer(TollHideTimer[playerid]);
	TollHideTimer[playerid] = 0;
	TollCefReady[playerid] = false;
	TollCefOpen[playerid] = false;
	return 1;
}

TollCefOnCefInitialize(playerid, success)
{
	TollCefReady[playerid] = false;
	TollCefOpen[playerid] = false;

	if(!success)
		return 1;

	CEF_CreateBrowser(playerid, TOLL_CEF_BROWSER, TOLL_CEF_URL, false, true);
	CEF_SetBrowserVisible(playerid, TOLL_CEF_BROWSER, false);
	return 1;
}

TollCefBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, TOLL_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, TOLL_CEF_BROWSER, false);
	return 1;
}

CreateTollCefUI()
{
	CEF_AddResource(TOLL_CEF_RESOURCE);

	CEF_RegisterEvent("toll:ready", "OnTollCefReady");
	CEF_RegisterEvent("toll:close", "OnTollCefClose");
	CEF_RegisterEvent("toll:etoll", "OnTollCefPayEToll");
	CEF_RegisterEvent("toll:cash", "OnTollCefPayCash");
	return 1;
}

stock TollIsOfficial(playerid)
{
	return (AccountData[playerid][pOnDuty] && (AccountData[playerid][pFaction] == FACTION_LSPD || AccountData[playerid][pFaction] == FACTION_LSFD));
}

stock TollCefNotice(playerid, code)
{
	CEF_EmitEvent(playerid, TOLL_CEF_BROWSER, "toll:notice", TOLL_ARG_INT(code));
	return 1;
}

ShowTollTD(playerid)
{
	new gate = AccountData[playerid][pTempValue2];
	if(!IsPlayerConnected(playerid) || gate < 0) return 0;

	if(!TollCefReady[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "UI tol belum siap, pastikan client CEF Anda aktif!");

	new official = TollIsOfficial(playerid) ? 1 : 0;
	new etollFee = official ? 0 : TOLL_FEE_ETOLL;
	new cashFee = official ? 0 : TOLL_FEE_CASH;

	AllGuiHide(playerid);
	TollCefOpen[playerid] = true;

	CEF_EmitEvent(playerid, TOLL_CEF_BROWSER, "toll:show",
		TOLL_ARG_INT(gate + 1),
		TOLL_ARG_INT(etollFee),
		TOLL_ARG_INT(cashFee),
		TOLL_ARG_INT(AccountData[playerid][pSaldoEToll]),
		TOLL_ARG_INT(AccountData[playerid][pMoney]),
		TOLL_ARG_INT(official ? 1 : 0)
	);

	CEF_SetBrowserVisible(playerid, TOLL_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, TOLL_CEF_BROWSER, true);
	return 1;
}

HideTollTD(playerid)
{
	if(!TollCefOpen[playerid]) return 1;

	TollCefOpen[playerid] = false;
	AllGuiShow(playerid);

	if(IsPlayerConnected(playerid) && TollCefReady[playerid])
		CEF_EmitEvent(playerid, TOLL_CEF_BROWSER, "toll:hide");

	TollStartHideTimer(playerid, TOLL_HIDE_DELAY);
	return 1;
}

public OnTollBrowserHide(playerid)
{
	TollHideTimer[playerid] = 0;
	if(!IsPlayerConnected(playerid) || TollCefOpen[playerid]) return 1;

	CEF_FocusBrowser(playerid, TOLL_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, TOLL_CEF_BROWSER, false);
	return 1;
}

public OnTollCefReady(playerid, browserid)
{
	if(browserid != TOLL_CEF_BROWSER) return 0;

	TollCefReady[playerid] = true;
	return 1;
}

public OnTollCefClose(playerid, browserid)
{
	if(browserid != TOLL_CEF_BROWSER || !TollCefOpen[playerid]) return 0;

	TollCefOpen[playerid] = false;
	AccountData[playerid][pTempValue2] = -1;
	AllGuiShow(playerid);

	TollStartHideTimer(playerid, TOLL_HIDE_DELAY);
	return 1;
}

public OnTollCefPayEToll(playerid, browserid)
{
	if(browserid != TOLL_CEF_BROWSER || !TollCefOpen[playerid]) return 0;

	return TollCefPay(playerid, TOLL_METHOD_ETOLL);
}

public OnTollCefPayCash(playerid, browserid)
{
	if(browserid != TOLL_CEF_BROWSER || !TollCefOpen[playerid]) return 0;

	return TollCefPay(playerid, TOLL_METHOD_CASH);
}

hook OnPlayerConnect(playerid)
{
	TollResetSession(playerid);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	#pragma unused reason
	TollResetSession(playerid);
	return 1;
}
