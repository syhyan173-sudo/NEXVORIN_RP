
#include "core/cef/cef_api"

#if defined _UI_ATM_CEF_INC
	#endinput
#endif
#define _UI_ATM_CEF_INC

#define ATMCEF_RESOURCE                "ui_atm"
#define ATMCEF_URL                     "http://cef/ui_atm/index.html"
#define ATMCEF_PACK_CELLS              8
#define ATMCEF_LOG_MAX                 5
#define ATMCEF_MAX_AMOUNT              2000000000
#define ATMCEF_ARGUMENT_INTEGER        1
#define ATMCEF_ARG_INT(%0)             1, %0
#define ATMCEF_ARG_PACK(%0)            1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]

#define ATMCEF_LOG_DEPOSIT             0
#define ATMCEF_LOG_WITHDRAW            1
#define ATMCEF_LOG_SENT                2
#define ATMCEF_LOG_RECEIVED            3

#define ATMCEF_NOTICE_DEPOSIT_OK       1
#define ATMCEF_NOTICE_WITHDRAW_OK      2
#define ATMCEF_NOTICE_TRANSFER_OK      3
#define ATMCEF_NOTICE_INVALID_AMOUNT   10
#define ATMCEF_NOTICE_NO_CASH          11
#define ATMCEF_NOTICE_NO_BANK          12
#define ATMCEF_NOTICE_INVALID_ACCOUNT  13
#define ATMCEF_NOTICE_RECEIVER_OFFLINE 14
#define ATMCEF_NOTICE_SELF_TRANSFER    15

new bool:ATMCefReady[MAX_PLAYERS],
    bool:ATMCefOpen[MAX_PLAYERS],
    ATMCefLogCount[MAX_PLAYERS],
    ATMCefLogType[MAX_PLAYERS][ATMCEF_LOG_MAX],
    ATMCefLogAmount[MAX_PLAYERS][ATMCEF_LOG_MAX],
    ATMCefLogMinute[MAX_PLAYERS][ATMCEF_LOG_MAX];

forward ATMUIHide(playerid);
forward ATMCefOnCefInitialize(playerid, success);
forward ATMCefBrowserCreated(playerid);
forward OnATMReady(playerid, browserid);
forward OnATMClose(playerid, browserid);
forward OnATMDeposit(playerid, browserid, amount);
forward OnATMWithdraw(playerid, browserid, amount);
forward OnATMTransfer(playerid, browserid, accountNumber, amount);
forward OnATMRefresh(playerid, browserid);

ATMCefOnCefInitialize(playerid, success)
{
    ATMCefReady[playerid] = false;
    ATMCefOpen[playerid] = false;
    ATMCefLogCount[playerid] = 0;

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, ATMCEF_BROWSER, ATMCEF_URL, false, true);
    CEF_SetBrowserVisible(playerid, ATMCEF_BROWSER, false);
    return 1;
}

ATMCefBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, ATMCEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, ATMCEF_BROWSER, false);
    return 1;
}

CreateATMCefUI()
{
    CEF_AddResource(ATMCEF_RESOURCE);

    CEF_RegisterEvent("atm:ready", "OnATMReady");
    CEF_RegisterEvent("atm:close", "OnATMClose");
    CEF_RegisterEvent("atm:deposit", "OnATMDeposit", ATMCEF_ARGUMENT_INTEGER);
    CEF_RegisterEvent("atm:withdraw", "OnATMWithdraw", ATMCEF_ARGUMENT_INTEGER);
    CEF_RegisterEvent("atm:transfer", "OnATMTransfer", ATMCEF_ARGUMENT_INTEGER, ATMCEF_ARGUMENT_INTEGER);
    CEF_RegisterEvent("atm:refresh", "OnATMRefresh");
    return 1;
}

stock ATMCefPackText(const source[], packed[ATMCEF_PACK_CELLS])
{
    new len = strlen(source), index, value, character;

    for(new cell = 0; cell < ATMCEF_PACK_CELLS; cell++)
    {
        value = 0;
        for(new byte = 0; byte < 4; byte++)
        {
            character = 0;
            if(index < len)
            {
                character = source[index];
                if(character < 32 || character > 126)
                    character = '?';
            }
            value |= (character << (byte * 8));
            index++;
        }
        packed[cell] = value;
    }
    return 1;
}

stock ATMCefLogPush(playerid, logType, amount)
{
    new hour, minute, slot;
    gettime(hour, minute);

    if(ATMCefLogCount[playerid] < ATMCEF_LOG_MAX)
    {
        slot = ATMCefLogCount[playerid];
        ATMCefLogCount[playerid]++;
    }
    else
    {
        for(new i = 0; i < ATMCEF_LOG_MAX - 1; i++)
        {
            ATMCefLogType[playerid][i] = ATMCefLogType[playerid][i + 1];
            ATMCefLogAmount[playerid][i] = ATMCefLogAmount[playerid][i + 1];
            ATMCefLogMinute[playerid][i] = ATMCefLogMinute[playerid][i + 1];
        }
        slot = ATMCEF_LOG_MAX - 1;
    }

    ATMCefLogType[playerid][slot] = logType;
    ATMCefLogAmount[playerid][slot] = amount;
    ATMCefLogMinute[playerid][slot] = hour * 60 + minute;
    return 1;
}

stock ATMCefPushLog(playerid)
{
    CEF_EmitEvent(playerid, ATMCEF_BROWSER, "atm:logreset");

    for(new i = ATMCefLogCount[playerid] - 1; i >= 0; i--)
    {
        CEF_EmitEvent(
            playerid,
            ATMCEF_BROWSER,
            "atm:logline",
            ATMCEF_ARG_INT(ATMCefLogType[playerid][i]),
            ATMCEF_ARG_INT(ATMCefLogAmount[playerid][i]),
            ATMCEF_ARG_INT(ATMCefLogMinute[playerid][i])
        );
    }
    return 1;
}

stock ATMCefPushState(playerid)
{
    new packedName[ATMCEF_PACK_CELLS];
    ATMCefPackText(AccountData[playerid][pName], packedName);

    CEF_EmitEvent(
        playerid,
        ATMCEF_BROWSER,
        "atm:state",
        ATMCEF_ARG_INT(AccountData[playerid][pMoney]),
        ATMCEF_ARG_INT(AccountData[playerid][pBankMoney]),
        ATMCEF_ARG_INT(AccountData[playerid][pBankNumber]),
        ATMCEF_ARG_PACK(packedName)
    );
    return 1;
}

stock ATMCefNotice(playerid, code)
{
    CEF_EmitEvent(playerid, ATMCEF_BROWSER, "atm:notice", ATMCEF_ARG_INT(code));
    return 1;
}

stock ATMCefShow(playerid)
{
    if(!IsPlayerConnected(playerid) || !ATMCefReady[playerid])
        return 0;

    AllGuiHide(playerid);

    ATMCefOpen[playerid] = true;
    ATMCefPushState(playerid);
    ATMCefPushLog(playerid);

    CEF_SetBrowserVisible(playerid, ATMCEF_BROWSER, true);
    CEF_FocusBrowser(playerid, ATMCEF_BROWSER, true);
    CEF_EmitEvent(playerid, ATMCEF_BROWSER, "atm:show");
    return 1;
}

stock ATMCefHide(playerid)
{
    ATMCefOpen[playerid] = false;

    if(IsPlayerConnected(playerid) && ATMCefReady[playerid])
    {
        CEF_EmitEvent(playerid, ATMCEF_BROWSER, "atm:hide");
        CEF_FocusBrowser(playerid, ATMCEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, ATMCEF_BROWSER, false);
    }
    return 1;
}

stock ATMCefFindReceiver(accountNumber)
{
    foreach(new i : Player)
    {
        if(AccountData[i][pSpawned] && AccountData[i][IsLoggedIn] && AccountData[i][pBankNumber] == accountNumber)
            return i;
    }
    return INVALID_PLAYER_ID;
}

public OnATMReady(playerid, browserid)
{
    if(browserid != ATMCEF_BROWSER) return 0;

    ATMCefReady[playerid] = true;

    if(ATMCefOpen[playerid])
    {
        ATMCefPushState(playerid);
        ATMCefPushLog(playerid);
        CEF_SetBrowserVisible(playerid, ATMCEF_BROWSER, true);
        CEF_FocusBrowser(playerid, ATMCEF_BROWSER, true);
        CEF_EmitEvent(playerid, ATMCEF_BROWSER, "atm:show");
    }
    return 1;
}

public OnATMClose(playerid, browserid)
{
    if(browserid != ATMCEF_BROWSER || !ATMCefOpen[playerid]) return 0;

    ClearAnimations(playerid, SYNC_ALL);
    StopLoopingAnim(playerid);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    ATMUIHide(playerid);
    return 1;
}

public OnATMDeposit(playerid, browserid, amount)
{
    if(browserid != ATMCEF_BROWSER || !ATMCefOpen[playerid]) return 0;

    if(amount < 1 || amount > ATMCEF_MAX_AMOUNT)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_AMOUNT);

    if(AccountData[playerid][pMoney] < amount)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_NO_CASH);

    TakePlayerMoneyEx(playerid, amount);
    AccountData[playerid][pBankMoney] += amount;

    ATMCefLogPush(playerid, ATMCEF_LOG_DEPOSIT, amount);
    ATMCefPushState(playerid);
    ATMCefPushLog(playerid);
    ATMCefNotice(playerid, ATMCEF_NOTICE_DEPOSIT_OK);

    ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Anda telah berhasil deposit ~g~$%s", FormatMoney(amount)));
    ShowItemBox(playerid, "Cash", sprintf("Removed $%s", FormatMoney(amount)), 1212, 4);
    return 1;
}

public OnATMWithdraw(playerid, browserid, amount)
{
    if(browserid != ATMCEF_BROWSER || !ATMCefOpen[playerid]) return 0;

    if(amount < 1 || amount > ATMCEF_MAX_AMOUNT)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_AMOUNT);

    if(AccountData[playerid][pBankMoney] < amount)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_NO_BANK);

    new Float:rumusPotongan, received;
    rumusPotongan = amount - (amount * 0.04);
    received = floatround(rumusPotongan);

    if(received < 1)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_AMOUNT);

    GivePlayerMoneyEx(playerid, received);
    AccountData[playerid][pBankMoney] -= amount;

    ATMCefLogPush(playerid, ATMCEF_LOG_WITHDRAW, amount);
    ATMCefPushState(playerid);
    ATMCefPushLog(playerid);
    ATMCefNotice(playerid, ATMCEF_NOTICE_WITHDRAW_OK);

    ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Anda telah berhasil withdraw ~r~$%s", FormatMoney(amount)));
    ShowItemBox(playerid, "Cash", sprintf("Received $%s", FormatMoney(amount)), 1212, 4);
    return 1;
}

public OnATMTransfer(playerid, browserid, accountNumber, amount)
{
    if(browserid != ATMCEF_BROWSER || !ATMCefOpen[playerid]) return 0;

    if(accountNumber < 1)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_ACCOUNT);

    if(accountNumber == AccountData[playerid][pBankNumber])
        return ATMCefNotice(playerid, ATMCEF_NOTICE_SELF_TRANSFER);

    if(amount < 1 || amount > ATMCEF_MAX_AMOUNT)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_AMOUNT);

    new receiver = ATMCefFindReceiver(accountNumber);
    if(receiver == INVALID_PLAYER_ID)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_RECEIVER_OFFLINE);

    if(AccountData[playerid][pBankMoney] < amount)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_NO_BANK);

    new Float:rumusPotongan, received;
    rumusPotongan = amount - (amount * 0.04);
    received = floatround(rumusPotongan);

    if(received < 1)
        return ATMCefNotice(playerid, ATMCEF_NOTICE_INVALID_AMOUNT);

    AccountData[playerid][pBankMoney] -= amount;
    AccountData[receiver][pBankMoney] += received;

    new atmMsg[64];
    format(atmMsg, sizeof(atmMsg), "Rp %d dari %s", received, GetName(playerid));
    NotifCam_Push(receiver, NOTIFCAM_APP_BANK, "Uang masuk", atmMsg);

    ATMCefLogPush(playerid, ATMCEF_LOG_SENT, amount);
    ATMCefPushState(playerid);
    ATMCefPushLog(playerid);
    ATMCefNotice(playerid, ATMCEF_NOTICE_TRANSFER_OK);

    ATMCefLogPush(receiver, ATMCEF_LOG_RECEIVED, received);
    if(ATMCefOpen[receiver])
    {
        ATMCefPushState(receiver);
        ATMCefPushLog(receiver);
    }

    ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Anda telah berhasil transfer ~r~$%s", FormatMoney(amount)));
    SendClientMessageEx(receiver, -1, "[Transfer] Anda telah menerima transfer "GREEN"$%s "WHITE"dengan potongan 4 persen.", FormatMoney(amount));

    if(amount < 1000)
    {
        foreach(new i : Player) if(IsPlayerConnected(i) && AccountData[i][pSpawned])
        {
            if(AccountData[i][pAdmin] > 0)
            {
                SendClientMessageEx(i, X11_YELLOW, "[Transfer] %s (%d) transferred $%s to %s (%d)", AccountData[playerid][pName], playerid, FormatMoney(amount), AccountData[receiver][pName], receiver);
            }
        }
        AddTransactionLog(GetName(playerid), AccountData[playerid][pUCP], GetName(receiver), AccountData[receiver][pUCP], amount, "NORMAL TRANSFER");
    }
    else
    {
        foreach(new i : Player) if(IsPlayerConnected(i) && AccountData[i][pSpawned])
        {
            if(AccountData[i][pAdmin] > 0)
            {
                SendClientMessageEx(i, X11_ORANGE, "[RMT Alert] %s (%d) transferred $%s to %s (%d)", AccountData[playerid][pName], playerid, FormatMoney(amount), AccountData[receiver][pName], receiver);
            }
        }
        AddTransactionLog(GetName(playerid), AccountData[playerid][pUCP], GetName(receiver), AccountData[receiver][pUCP], amount, "RMT TRANSFER");
    }

    printf("[Transfer CEF] %s(%s) - $%s kepada %s(%s)", AccountData[playerid][pName], AccountData[playerid][pUCP], FormatMoney(amount), AccountData[receiver][pName], AccountData[receiver][pUCP]);
    return 1;
}

public OnATMRefresh(playerid, browserid)
{
    if(browserid != ATMCEF_BROWSER || !ATMCefOpen[playerid]) return 0;

    ATMCefPushState(playerid);
    ATMCefPushLog(playerid);
    return 1;
}

stock ShowATMUI(playerid)
{
    if(ATMCefReady[playerid] && ATMCefShow(playerid)) return 1;
    return ShowTDN(playerid, NOTIFICATION_ERROR, "ATM sedang dimuat, coba lagi sebentar.");
}

ATMUIHide(playerid)
{
    ATMCefHide(playerid);
    AllGuiShow(playerid);
    return 1;
}
