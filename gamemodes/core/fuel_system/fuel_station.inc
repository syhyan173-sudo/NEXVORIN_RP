
#include <YSI_Coding/y_hooks>
#include "core/cef/cef_api"

#define GAS_CEF_RESOURCE    "ui_gas"
#define GAS_CEF_URL         "http://cef/ui_gas/index.html"
#define BAR_CEF_RESOURCE    "ui_fuelbar"
#define BAR_CEF_URL         "http://cef/ui_fuelbar/index.html"

#define GAS_ARG_INT         1
#define GAS_KEY_FILL        KEY_YES
#define GAS_NOZZLE_MODEL    19621              // model nozel
#define GAS_NOZZLE_SLOT     9
#define GAS_NOZZLE_BONE     6
#define GAS_NOZZLE_OFF_X    0.10
#define GAS_NOZZLE_OFF_Y    0.03
#define GAS_NOZZLE_OFF_Z    0.02
#define GAS_NOZZLE_ROT_X    0.0
#define GAS_NOZZLE_ROT_Y    0.0
#define GAS_NOZZLE_ROT_Z    0.0
#define GAS_RATE_LPS        2.0
#define GAS_REACH           2.5
#define GAS_LEAVE           5.0

#define FUEL_BIT_87         1
#define FUEL_BIT_89         2
#define FUEL_BIT_91         4
#define FUEL_BIT_D          8

forward GasPumpRefreshHint(playerid);

new Float:GasPriceTab[4] = {1.98, 2.15, 2.35, 1.85};

new bool:GasReady[MAX_PLAYERS],
    bool:BarReady[MAX_PLAYERS],
    GasState[MAX_PLAYERS],
    GasPump[MAX_PLAYERS],
    GasVeh[MAX_PLAYERS],
    GasType[MAX_PLAYERS],
    GasMethod[MAX_PLAYERS],
    GasPaidL[MAX_PLAYERS],
    GasCost[MAX_PLAYERS],
    GasHintShown[MAX_PLAYERS];
new Float:GasAddedL[MAX_PLAYERS],
    Float:GasStartPct[MAX_PLAYERS],
    Float:GasCapL[MAX_PLAYERS],
    Float:GasTank[MAX_PLAYERS][3];

forward OnGasReady(playerid, browserid);
forward OnGasConfirm(playerid, browserid, type, liters, method);
forward OnGasCancel(playerid, browserid);
forward OnGasClose(playerid, browserid);
forward OnBarReady(playerid, browserid);
forward GasOnCefInitialize(playerid, success);
forward GasOnBrowserCreated(playerid);
forward BarOnBrowserCreated(playerid);


stock GasLookup(model, &speed, &cat)
{
    for(new i; i < sizeof(Light_Truck); i++) if(Light_Truck[i][0] == model) { speed = Light_Truck[i][2]; cat = 1; return 1; }
    for(new i; i < sizeof(Heavy_Truck); i++) if(Heavy_Truck[i][0] == model) { speed = Heavy_Truck[i][2]; cat = 2; return 1; }
    for(new i; i < sizeof(SUVWagon); i++) if(SUVWagon[i][0] == model) { speed = SUVWagon[i][2]; cat = 3; return 1; }
    for(new i; i < sizeof(Motorbike); i++) if(Motorbike[i][0] == model) { speed = Motorbike[i][2]; cat = 4; return 1; }
    for(new i; i < sizeof(Lowriders); i++) if(Lowriders[i][0] == model) { speed = Lowriders[i][2]; cat = 5; return 1; }
    for(new i; i < sizeof(TwoDoor_Compact); i++) if(TwoDoor_Compact[i][0] == model) { speed = TwoDoor_Compact[i][2]; cat = 6; return 1; }
    for(new i; i < sizeof(FourDoor_Luxury); i++) if(FourDoor_Luxury[i][0] == model) { speed = FourDoor_Luxury[i][2]; cat = 7; return 1; }
    speed = 150;
    cat = 0;
    return 0;
}

stock GasProfile(model, &cap, &mask, &speed, &cat)
{
    GasLookup(model, speed, cat);
    switch(cat)
    {
        case 1: { cap = 70;  mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_D; }
        case 2: { cap = 110; mask = FUEL_BIT_D; }
        case 3: { cap = 70;  mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_91; }
        case 4: { cap = 14;  mask = FUEL_BIT_87 | FUEL_BIT_89; }
        case 5: { cap = 55;  mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_91; }
        case 6: { cap = 50;  mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_91; }
        case 7: { cap = 65;  mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_91; }
        default: { cap = 50; mask = FUEL_BIT_87 | FUEL_BIT_89 | FUEL_BIT_91; }
    }
    if(speed >= 200 && cat != 2) mask = FUEL_BIT_89 | FUEL_BIT_91;
    return 1;
}

stock GasPVIndex(vehid)
{
    for(new i; i < MAX_PRIVATE_VEHICLE; i++)
    {
        if(PlayerVehicle[i][pVehPhysic] == vehid) return i;
    }
    return -1;
}

stock GasSyncFuel(vehid)
{
    new pv = GasPVIndex(vehid);
    if(pv != -1) PlayerVehicle[pv][pVehFuel] = VehicleCore[vehid][vCoreFuel];
    return 1;
}


stock Float:GasDistPoint2D(playerid, Float:x, Float:y)
{
    new Float:px, Float:py, Float:pz;
    GetPlayerPos(playerid, px, py, pz);
    return floatsqroot((px - x) * (px - x) + (py - y) * (py - y));
}

stock Float:GasDistVeh(playerid, vehid)
{
    new Float:vx, Float:vy, Float:vz;
    GetVehiclePos(vehid, vx, vy, vz);
    return GasDistPoint2D(playerid, vx, vy);
}

stock GasTankPos(vehid, &Float:x, &Float:y, &Float:z)
{
    new Float:vx, Float:vy, Float:vz, Float:ang;
    GetVehiclePos(vehid, vx, vy, vz);
    GetVehicleZAngle(vehid, ang);
    x = vx + 2.2 * floatsin(ang, degrees);
    y = vy - 2.2 * floatcos(ang, degrees);
    z = vz - 0.3;
    return 1;
}

stock GasPackText(const text[], packed[], cells)
{
    new len = strlen(text), index;
    for(new cell; cell < cells; cell++)
    {
        new value;
        for(new b; b < 4; b++)
        {
            new ch;
            if(index < len)
            {
                ch = text[index];
                if(ch < 32 || ch > 126) ch = '?';
            }
            value |= (ch << (b * 8));
            index++;
        }
        packed[cell] = value;
    }
    return 1;
}


hook OnGameModeInit()
{
    CEF_AddResource(GAS_CEF_RESOURCE);
    CEF_AddResource(BAR_CEF_RESOURCE);

    CEF_RegisterEvent("gas:ready", "OnGasReady");
    CEF_RegisterEvent("gas:confirm", "OnGasConfirm", GAS_ARG_INT, GAS_ARG_INT, GAS_ARG_INT);
    CEF_RegisterEvent("gas:cancel", "OnGasCancel");
    CEF_RegisterEvent("gas:close", "OnGasClose");
    CEF_RegisterEvent("bar:ready", "OnBarReady");
    return 1;
}

hook OnPlayerConnect(playerid)
{
    GasReady[playerid] = false;
    BarReady[playerid] = false;
    GasState[playerid] = 0;
    GasPump[playerid] = -1;
    GasVeh[playerid] = INVALID_VEHICLE_ID;
    GasType[playerid] = 0;
    GasMethod[playerid] = 0;
    GasPaidL[playerid] = 0;
    GasCost[playerid] = 0;
    GasHintShown[playerid] = 0;
    GasAddedL[playerid] = 0.0;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    if(GasState[playerid] == 2 && IsValidVehicle(GasVeh[playerid])) GasSyncFuel(GasVeh[playerid]);
    GasState[playerid] = 0;
    GasPaidL[playerid] = 0;
    return 1;
}

GasOnCefInitialize(playerid, success)
{
    GasReady[playerid] = false;
    BarReady[playerid] = false;
    if(!success) return 1;
    CEF_CreateBrowser(playerid, GAS_CEF_BROWSER, GAS_CEF_URL, false, true);
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, false);
    CEF_CreateBrowser(playerid, FUELBAR_CEF_BROWSER, BAR_CEF_URL, false, true);
    CEF_SetBrowserVisible(playerid, FUELBAR_CEF_BROWSER, false);
    return 1;
}

GasOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, GAS_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, false);
    return 1;
}

BarOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, FUELBAR_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, FUELBAR_CEF_BROWSER, false);
    return 1;
}

public OnGasReady(playerid, browserid)
{
    if(browserid != GAS_CEF_BROWSER) return 0;
    GasReady[playerid] = true;
    return 1;
}

public OnBarReady(playerid, browserid)
{
    if(browserid != FUELBAR_CEF_BROWSER) return 0;
    BarReady[playerid] = true;
    return 1;
}


stock GasStation_OpenUI(playerid, vehid)
{
    if(!GasReady[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "UI gas station belum siap, pastikan client CEF Anda aktif!");

    new model = GetVehicleModel(vehid), cap, mask, speed, cat, vname[32], packed[4];
    GasProfile(model, cap, mask, speed, cat);
    format(vname, sizeof(vname), "%s", GetVehicleModelName(model));
    GasPackText(vname, packed, 4);

    CEF_EmitEvent(playerid, GAS_CEF_BROWSER, "gas:open",
        GAS_ARG_INT, model, GAS_ARG_INT, speed, GAS_ARG_INT, cap, GAS_ARG_INT, mask, GAS_ARG_INT, cat,
        GAS_ARG_INT, VehicleCore[vehid][vCoreFuel],
        GAS_ARG_INT, AccountData[playerid][pMoney], GAS_ARG_INT, AccountData[playerid][pBankMoney],
        GAS_ARG_INT, floatround(GasPriceTab[0] * 100.0), GAS_ARG_INT, floatround(GasPriceTab[1] * 100.0),
        GAS_ARG_INT, floatround(GasPriceTab[2] * 100.0), GAS_ARG_INT, floatround(GasPriceTab[3] * 100.0),
        GAS_ARG_INT, packed[0], GAS_ARG_INT, packed[1], GAS_ARG_INT, packed[2], GAS_ARG_INT, packed[3]
    );

    AllGuiHide(playerid);
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, GAS_CEF_BROWSER, true);
    return 1;
}

stock GasStation_Alt(playerid, gp, vehid)
{
    if(GetEngineStatus(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus mematikan mesin terlebih dahulu!");
    if(VehicleCore[vehid][vCoreFuel] >= 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Bahan bakar kendaraan anda masih penuh!");

    GasPump[playerid] = gp;
    GasVeh[playerid] = vehid;
    return GasStation_OpenUI(playerid, vehid);
}

stock GasStation_AltPressed(playerid, gp)
{
    if(GasState[playerid] == 0) return 0;
    if(gp != GasPump[playerid])
    {
        ShowTDN(playerid, NOTIFICATION_WARNING, "Kembalikan nozel di pom yang tadi!");
        return 1;
    }
    GasStation_Return(playerid);
    return 1;
}

stock GasStation_HideUI(playerid)
{
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, false);
    CEF_FocusBrowser(playerid, GAS_CEF_BROWSER, false);
    AllGuiShow(playerid);
    return 1;
}


public OnGasConfirm(playerid, browserid, type, liters, method)
{
    if(browserid != GAS_CEF_BROWSER) return 0;
    if(GasState[playerid] != 0) return 1;

    new vehid = GasVeh[playerid];
    if(!IsValidVehicle(vehid) || GasDistVeh(playerid, vehid) > GAS_LEAVE)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan terlalu jauh dari pom!");
    if(GetEngineStatus(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Matikan mesin terlebih dahulu!");
    if(type < 0 || type > 3) return 1;

    new cap, mask, speed, cat;
    GasProfile(GetVehicleModel(vehid), cap, mask, speed, cat);
    if(!(mask & (1 << type))) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini tidak cocok dengan BBM tersebut!");

    new Float:pct = float(VehicleCore[vehid][vCoreFuel]);
    new maxL = floatround(float(cap) * (100.0 - pct) / 100.0, floatround_floor);
    if(liters < 1 || liters > maxL) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jumlah liter tidak valid!");

    new cost = floatround(float(liters) * GasPriceTab[type] + 0.5, floatround_floor);
    if(method == 1)
    {
        if(AccountData[playerid][pBankMoney] < cost) return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo bank tidak cukup!");
        AccountData[playerid][pBankMoney] -= cost;
    }
    else
    {
        if(AccountData[playerid][pMoney] < cost) return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang tunai tidak cukup!");
        TakePlayerMoneyEx(playerid, cost);
    }

    GasType[playerid] = type;
    GasMethod[playerid] = method;
    GasPaidL[playerid] = liters;
    GasCost[playerid] = cost;
    GasAddedL[playerid] = 0.0;
    GasHintShown[playerid] = 0;
    GasStartPct[playerid] = pct;
    GasCapL[playerid] = float(cap);
    GasState[playerid] = 1;
    GasPumpRefreshHint(playerid);

    GasTankPos(vehid, GasTank[playerid][0], GasTank[playerid][1], GasTank[playerid][2]);
    SetPlayerCheckpoint(playerid, GasTank[playerid][0], GasTank[playerid][1], GasTank[playerid][2], 2.0);
    SetPlayerAttachedObject(playerid, GAS_NOZZLE_SLOT, GAS_NOZZLE_MODEL, GAS_NOZZLE_BONE,
        GAS_NOZZLE_OFF_X, GAS_NOZZLE_OFF_Y, GAS_NOZZLE_OFF_Z,
        GAS_NOZZLE_ROT_X, GAS_NOZZLE_ROT_Y, GAS_NOZZLE_ROT_Z,
        1.0, 1.0, 1.0);

    CEF_EmitEvent(playerid, GAS_CEF_BROWSER, "gas:status", GAS_ARG_INT, 1);
    GasStation_HideUI(playerid);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Nozel diambil. Bawa ke tangki lalu tekan Y untuk mengisi.");
    return 1;
}

public OnGasCancel(playerid, browserid)
{
    if(browserid != GAS_CEF_BROWSER) return 0;
    GasStation_Return(playerid);
    return 1;
}

public OnGasClose(playerid, browserid)
{
    if(browserid != GAS_CEF_BROWSER) return 0;
    GasStation_HideUI(playerid);
    return 1;
}


stock GasStation_Refund(playerid)
{
    if(GasPaidL[playerid] <= 0) return 0;

    new Float:unused = float(GasPaidL[playerid]) - GasAddedL[playerid];
    new refund = floatround(unused * GasPriceTab[GasType[playerid]], floatround_floor);
    GasPaidL[playerid] = 0;
    GasCost[playerid] = 0;
    GasAddedL[playerid] = 0.0;

    if(refund <= 0) return 0;
    if(GasMethod[playerid] == 1) AccountData[playerid][pBankMoney] += refund;
    else GivePlayerMoneyEx(playerid, refund);
    return refund;
}

stock GasStation_StartFill(playerid)
{
    new vehid = GasVeh[playerid];
    if(GasPaidL[playerid] <= 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Tidak ada pembayaran aktif. Tekan ALT di pom untuk mengembalikan nozel.");
    if(!IsValidVehicle(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan tidak ditemukan!");
    if(GetEngineStatus(vehid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Matikan mesin terlebih dahulu!");
    if(GasDistPoint2D(playerid, GasTank[playerid][0], GasTank[playerid][1]) > GAS_REACH)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Dekatkan nozel ke tangki kendaraan!");

    GasState[playerid] = 2;
    DisablePlayerCheckpoint(playerid);
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, false);
    CEF_FocusBrowser(playerid, GAS_CEF_BROWSER, false);

    CEF_SetBrowserVisible(playerid, FUELBAR_CEF_BROWSER, true);
    CEF_EmitEvent(playerid, FUELBAR_CEF_BROWSER, "fuelbar:show",
        GAS_ARG_INT, floatround(GasStartPct[playerid], floatround_floor),
        GAS_ARG_INT, GasPaidL[playerid] * 10);
    return 1;
}

stock GasStation_StopFill(playerid, finished)
{
    new vehid = GasVeh[playerid];
    GasState[playerid] = 1;
    CEF_EmitEvent(playerid, FUELBAR_CEF_BROWSER, "fuelbar:hide");
    CEF_SetBrowserVisible(playerid, FUELBAR_CEF_BROWSER, false);
    GasSyncFuel(vehid);

    new refund = GasStation_Refund(playerid), msg[96];
    if(finished) format(msg, sizeof(msg), "Pengisian selesai. Tekan ALT di pom untuk mengembalikan nozel.");
    else format(msg, sizeof(msg), "Pengisian dihentikan. Sisa bayar dikembalikan $%d.", refund);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, msg);

    DisablePlayerCheckpoint(playerid);
    return 1;
}

GasPumpShowHint(playerid)
{
    if(GasState[playerid] != 0) return ShowNotifBox(playerid, "untuk simpan nozel", "ALT");
    return ShowNotifBox(playerid, "Akses Pom", "ALT");
}

GasPumpRefreshHint(playerid)
{
    new gp = GasPump[playerid];
    if(gp < 0 || gp >= sizeof(GasPumpArea)) return 0;
    if(!IsPlayerInDynamicArea(playerid, GasPumpArea[gp])) return 0;
    return GasPumpShowHint(playerid);
}

stock GasStation_Return(playerid)
{
    if(GasState[playerid] == 2) GasStation_StopFill(playerid, 0);
    if(GasState[playerid] == 1) GasStation_Refund(playerid);

    RemovePlayerAttachedObject(playerid, GAS_NOZZLE_SLOT);
    DisablePlayerCheckpoint(playerid);

    CEF_EmitEvent(playerid, FUELBAR_CEF_BROWSER, "fuelbar:hide");
    CEF_SetBrowserVisible(playerid, FUELBAR_CEF_BROWSER, false);
    CEF_EmitEvent(playerid, GAS_CEF_BROWSER, "gas:status", GAS_ARG_INT, 0);
    CEF_SetBrowserVisible(playerid, GAS_CEF_BROWSER, false);
    CEF_FocusBrowser(playerid, GAS_CEF_BROWSER, false);

    GasState[playerid] = 0;
    GasPumpRefreshHint(playerid);
    GasPump[playerid] = -1;
    GasVeh[playerid] = INVALID_VEHICLE_ID;
    AllGuiShow(playerid);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Nozel dikembalikan ke pom.");
    return 1;
}


ptask GasStationTick[200](playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if(!IsPlayerConnected(playerid)) return 1;

    if(GasState[playerid] == 1)
    {
        if(GasPaidL[playerid] > 0 && GasDistPoint2D(playerid, GasTank[playerid][0], GasTank[playerid][1]) <= GAS_REACH)
        {
            if(!GasHintShown[playerid])
            {
                GasHintShown[playerid] = 1;
                ShowTDN(playerid, NOTIFICATION_WARNING, "Tekan Y untuk mengisi bahan bakar");
            }
        }
        else GasHintShown[playerid] = 0;
    }
    else if(GasState[playerid] == 2)
    {
        new vid = GasVeh[playerid];
        if(!IsValidVehicle(vid) || GetEngineStatus(vid) || GasDistPoint2D(playerid, GasTank[playerid][0], GasTank[playerid][1]) > GAS_LEAVE)
        {
            GasStation_StopFill(playerid, 0);
            return 1;
        }

        new Float:inc = GAS_RATE_LPS * 0.2;
        if(GasAddedL[playerid] + inc > float(GasPaidL[playerid])) inc = float(GasPaidL[playerid]) - GasAddedL[playerid];
        GasAddedL[playerid] += inc;

        new Float:pct = GasStartPct[playerid] + (GasAddedL[playerid] / GasCapL[playerid]) * 100.0;
        new newpct = floatround(pct, floatround_floor);
        if(newpct > 100) newpct = 100;
        VehicleCore[vid][vCoreFuel] = newpct;

        CEF_EmitEvent(playerid, FUELBAR_CEF_BROWSER, "fuelbar:update",
            GAS_ARG_INT, newpct, GAS_ARG_INT, floatround(GasAddedL[playerid] * 10.0));

        if(newpct >= 100 || GasAddedL[playerid] >= float(GasPaidL[playerid]))
            GasStation_StopFill(playerid, 1);
    }
    return 1;
}
