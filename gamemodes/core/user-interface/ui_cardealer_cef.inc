
#include "core/cef/cef_api"

#include <YSI_Coding/y_hooks>

#if defined _CARDEALER_CEF_INC
    #endinput
#endif
#define _CARDEALER_CEF_INC

#define CARDEALER_RESOURCE			"ui_cardealer"
#define CARDEALER_URL				"http://cef/ui_cardealer/index.html"

#define CARDEALER_MAX_ITEMS			80
#define CARDEALER_PACK_CELLS		8
#define CARDEALER_ARGUMENT_INTEGER	1
#define CARDEALER_ARG_INT(%0)			1, %0
#define CARDEALER_ARG_PACK(%0)			1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]

#define CARDEALER_PREVIEW_X			378.0960
#define CARDEALER_PREVIEW_Y			-1331.1749
#define CARDEALER_PREVIEW_Z			14.8077
#define CARDEALER_PREVIEW_A			120.5197
#define CARDEALER_CAM_X				381.59
#define CARDEALER_CAM_Y				-1337.05
#define CARDEALER_CAM_Z				15.64
#define CARDEALER_LOOK_X			381.08
#define CARDEALER_LOOK_Y			-1336.20
#define CARDEALER_LOOK_Z			15.60

#define CARDEALER_DELIVERY_X		399.8399
#define CARDEALER_DELIVERY_Y		-1319.8287
#define CARDEALER_DELIVERY_Z		15.2959
#define CARDEALER_DELIVERY_A		211.4821

#define CARDEALER_TESTDRIVE_X		399.5897
#define CARDEALER_TESTDRIVE_Y		-1357.4191
#define CARDEALER_TESTDRIVE_Z		14.2743
#define CARDEALER_TESTDRIVE_A		301.1041
#define CARDEALER_TESTDRIVE_TIME	30000

#define CARDEALER_CAT_SPORTS		1
#define CARDEALER_CAT_LUXURY		2
#define CARDEALER_CAT_VANS		3
#define CARDEALER_CAT_BIKE		4

enum E_CARDEALER_ITEM
{
    cdModel,
    cdPrice,
    cdSpeed,
    cdCategory
};

new CardealerItems[CARDEALER_MAX_ITEMS][E_CARDEALER_ITEM],
    CardealerItemCount;

new CardealerPaintColors[6] = {1, 0, 6, 3, 2, 14};

new bool:CardealerBrowserReady[MAX_PLAYERS],
    bool:CardealerUIOpen[MAX_PLAYERS],
    CardealerSelected[MAX_PLAYERS],
    CardealerPaint[MAX_PLAYERS],
    CardealerPreviewVeh[MAX_PLAYERS],
    CardealerTestVeh[MAX_PLAYERS];

forward CreateCardealerCEFUI();
forward CardealerCefOpen(playerid);
forward CardealerCefClose(playerid);
forward CardealerCefOnCefInitialize(playerid, success);
forward CardealerCefOnBrowserCreated(playerid);
forward OnCardealerReady(playerid, browserid);
forward OnCardealerClose(playerid, browserid);
forward OnCardealerSelect(playerid, browserid, itemindex);
forward OnCardealerPaint(playerid, browserid, paintindex);
forward OnCardealerBuy(playerid, browserid, itemindex, financing, delivery, source, paintindex);
forward OnCardealerTestDrive(playerid, browserid, itemindex);
forward CardealerTestDriveEnd(playerid);


stock CardealerPackText(const source[], packed[CARDEALER_PACK_CELLS])
{
    new len = strlen(source), index, value, character;

    for(new cell = 0; cell < CARDEALER_PACK_CELLS; cell++)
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

stock CardealerAddTable(const table[][3], size, category)
{
    for(new i = 0; i < size && CardealerItemCount < CARDEALER_MAX_ITEMS; i++)
    {
        CardealerItems[CardealerItemCount][cdModel] = table[i][0];
        CardealerItems[CardealerItemCount][cdPrice] = table[i][1];
        CardealerItems[CardealerItemCount][cdSpeed] = table[i][2];
        CardealerItems[CardealerItemCount][cdCategory] = category;
        CardealerItemCount++;
    }
    return 1;
}

stock CardealerBuildCatalog()
{
    CardealerItemCount = 0;

    CardealerAddTable(TwoDoor_Compact, sizeof(TwoDoor_Compact), CARDEALER_CAT_SPORTS);
    CardealerAddTable(Lowriders, sizeof(Lowriders), CARDEALER_CAT_SPORTS);
    CardealerAddTable(FourDoor_Luxury, sizeof(FourDoor_Luxury), CARDEALER_CAT_LUXURY);
    CardealerAddTable(Light_Truck, sizeof(Light_Truck), CARDEALER_CAT_VANS);
    CardealerAddTable(Heavy_Truck, sizeof(Heavy_Truck), CARDEALER_CAT_VANS);
    CardealerAddTable(SUVWagon, sizeof(SUVWagon), CARDEALER_CAT_VANS);
    CardealerAddTable(Motorbike, sizeof(Motorbike), CARDEALER_CAT_BIKE);
    return CardealerItemCount;
}

stock CardealerEstimateStats(speed, &accel, &brake, &handle)
{
    new top = speed * 100 / 250;
    if(top > 100) top = 100;

    accel = 100 - (top * 6 / 10);
    brake = 40 + (top * 5 / 10);
    handle = 90 - (top * 3 / 10);

    if(accel < 0) accel = 0;
    if(accel > 100) accel = 100;
    if(brake < 0) brake = 0;
    if(brake > 100) brake = 100;
    if(handle < 0) handle = 0;
    if(handle > 100) handle = 100;
    return 1;
}


stock CardealerPushCatalog(playerid)
{
    if(!CardealerBrowserReady[playerid])
        return 0;

    new name[32], packed[CARDEALER_PACK_CELLS], accel, brake, handle;

    CEF_EmitEvent(playerid, CARDEALER_CEF_BROWSER, "cardealer:reset");

    for(new i = 0; i < CardealerItemCount; i++)
    {
        format(name, sizeof(name), "%s", GetVehicleModelName(CardealerItems[i][cdModel]));
        CardealerPackText(name, packed);
        CardealerEstimateStats(CardealerItems[i][cdSpeed], accel, brake, handle);

        CEF_EmitEvent(
            playerid,
            CARDEALER_CEF_BROWSER,
            "cardealer:item",
            CARDEALER_ARG_INT(i),
            CARDEALER_ARG_INT(CardealerItems[i][cdCategory]),
            CARDEALER_ARG_INT(CardealerItems[i][cdPrice]),
            CARDEALER_ARG_INT(CardealerItems[i][cdSpeed]),
            CARDEALER_ARG_INT(accel),
            CARDEALER_ARG_INT(brake),
            CARDEALER_ARG_INT(handle),
            CARDEALER_ARG_PACK(packed)
        );
    }
    return 1;
}

stock CardealerPushState(playerid)
{
    CEF_EmitEvent(playerid, CARDEALER_CEF_BROWSER, "cardealer:state", CARDEALER_ARG_INT(AccountData[playerid][pMoney]));
    return 1;
}


CardealerCefOnCefInitialize(playerid, success)
{
    CardealerBrowserReady[playerid] = false;
    CardealerUIOpen[playerid] = false;
    CardealerSelected[playerid] = -1;
    CardealerPaint[playerid] = 0;
    CardealerPreviewVeh[playerid] = INVALID_VEHICLE_ID;
    CardealerTestVeh[playerid] = INVALID_VEHICLE_ID;

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, CARDEALER_CEF_BROWSER, CARDEALER_URL, false, true);
    CEF_SetBrowserVisible(playerid, CARDEALER_CEF_BROWSER, false);
    return 1;
}

CardealerCefOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, CARDEALER_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, CARDEALER_CEF_BROWSER, false);
    return 1;
}

CreateCardealerCEFUI()
{
    CEF_AddResource(CARDEALER_RESOURCE);
    CardealerBuildCatalog();

    CEF_RegisterEvent("cardealer:ready", "OnCardealerReady");
    CEF_RegisterEvent("cardealer:close", "OnCardealerClose");
    CEF_RegisterEvent("cardealer:select", "OnCardealerSelect", CARDEALER_ARGUMENT_INTEGER);
    CEF_RegisterEvent("cardealer:paint", "OnCardealerPaint", CARDEALER_ARGUMENT_INTEGER);
    CEF_RegisterEvent("cardealer:buy", "OnCardealerBuy", CARDEALER_ARGUMENT_INTEGER, CARDEALER_ARGUMENT_INTEGER, CARDEALER_ARGUMENT_INTEGER, CARDEALER_ARGUMENT_INTEGER, CARDEALER_ARGUMENT_INTEGER);
    CEF_RegisterEvent("cardealer:testdrive", "OnCardealerTestDrive", CARDEALER_ARGUMENT_INTEGER);
    return 1;
}


CardealerCefOpen(playerid)
{
    if(!CardealerBrowserReady[playerid])
        return 0;

    if(CardealerUIOpen[playerid])
        return 1;

    CardealerUIOpen[playerid] = true;
    CardealerSelected[playerid] = -1;
    CardealerPaint[playerid] = 0;

    AllGuiHide(playerid);

    TogglePlayerControllable(playerid, false);
    SetPlayerVirtualWorld(playerid, playerid + 1);
    SetPlayerCameraPos(playerid, CARDEALER_CAM_X, CARDEALER_CAM_Y, CARDEALER_CAM_Z);
    SetPlayerCameraLookAt(playerid, CARDEALER_LOOK_X, CARDEALER_LOOK_Y, CARDEALER_LOOK_Z);

    CardealerPushState(playerid);
    CardealerPushCatalog(playerid);

    CEF_SetBrowserVisible(playerid, CARDEALER_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, CARDEALER_CEF_BROWSER, true);
    CEF_EmitEvent(playerid, CARDEALER_CEF_BROWSER, "cardealer:show");
    return 1;
}

CardealerCefClose(playerid)
{
    if(CardealerPreviewVeh[playerid] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(CardealerPreviewVeh[playerid]);
        CardealerPreviewVeh[playerid] = INVALID_VEHICLE_ID;
    }

    CardealerUIOpen[playerid] = false;
    CardealerSelected[playerid] = -1;

    AllGuiShow(playerid);

    if(CardealerBrowserReady[playerid])
    {
        CEF_EmitEvent(playerid, CARDEALER_CEF_BROWSER, "cardealer:hide");
        CEF_FocusBrowser(playerid, CARDEALER_CEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, CARDEALER_CEF_BROWSER, false);
    }

    SetPlayerVirtualWorld(playerid, 0);
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    return 1;
}


public OnCardealerReady(playerid, browserid)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;

    CardealerBrowserReady[playerid] = true;
    return 1;
}

public OnCardealerClose(playerid, browserid)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;

    CardealerCefClose(playerid);
    return 1;
}

public OnCardealerSelect(playerid, browserid, itemindex)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;
    if(!CardealerUIOpen[playerid]) return 0;
    if(itemindex < 0 || itemindex >= CardealerItemCount) return 0;

    if(CardealerPreviewVeh[playerid] != INVALID_VEHICLE_ID)
        DestroyVehicle(CardealerPreviewVeh[playerid]);

    new color = CardealerPaintColors[CardealerPaint[playerid]];

    CardealerPreviewVeh[playerid] = CreateVehicle(
        CardealerItems[itemindex][cdModel],
        CARDEALER_PREVIEW_X, CARDEALER_PREVIEW_Y, CARDEALER_PREVIEW_Z, CARDEALER_PREVIEW_A,
        color, color, 60000, false
    );

    VehicleCore[CardealerPreviewVeh[playerid]][vCoreFuel] = 100;
    SetValidVehicleHealth(CardealerPreviewVeh[playerid], 1000.0);
    VehicleCore[CardealerPreviewVeh[playerid]][vMaxHealth] = 1000.0;
    VehicleCore[CardealerPreviewVeh[playerid]][vCoreLocked] = false;
    SetVehicleVirtualWorldEx(CardealerPreviewVeh[playerid], playerid + 1);
    SwitchVehicleEngine(CardealerPreviewVeh[playerid], false);
    SwitchVehicleDoors(CardealerPreviewVeh[playerid], false);

    CardealerSelected[playerid] = itemindex;
    return 1;
}

public OnCardealerPaint(playerid, browserid, paintindex)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;
    if(!CardealerUIOpen[playerid]) return 0;
    if(paintindex < 0 || paintindex >= sizeof(CardealerPaintColors)) return 0;

    CardealerPaint[playerid] = paintindex;

    if(CardealerPreviewVeh[playerid] != INVALID_VEHICLE_ID)
        ChangeVehicleColor(CardealerPreviewVeh[playerid], CardealerPaintColors[paintindex], CardealerPaintColors[paintindex]);
    return 1;
}

public OnCardealerBuy(playerid, browserid, itemindex, financing, delivery, source, paintindex)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;
    if(!CardealerUIOpen[playerid]) return 0;
    if(itemindex < 0 || itemindex >= CardealerItemCount) return 0;
    if(VehicleLoanPending[playerid])
        return ShowTDN(playerid, NOTIFICATION_INFO, "Transaksi kendaraan sebelumnya masih diproses.");

    if(delivery)
        return ShowTDN(playerid, NOTIFICATION_INFO, "Pengiriman ke garasi belum tersedia. Pilih Drive Now.");

    if(paintindex < 0 || paintindex >= sizeof(CardealerPaintColors))
        paintindex = 0;

    new counting = 0;
    foreach(new v : PvtVehicles)
    {
        if(PlayerVehicle[v][pVehOwnerID] == AccountData[playerid][pID])
            counting++;
    }

    if(counting >= GetPlayerVehicleLimit(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot kendaraan pribadi anda telah penuh!");

    if(Iter_Free(PvtVehicles) <= -1)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot database kendaraan sedang penuh. Coba lagi nanti.");

    new model = CardealerItems[itemindex][cdModel],
        price = CardealerItems[itemindex][cdPrice],
        color = CardealerPaintColors[paintindex];

    new payment = price;
    if(financing)
    {
        if(TempFreeCar[playerid])
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan gratis tidak dapat dibeli menggunakan cicilan.");

        new interest = floatround(float(price) * 0.20, floatround_round);
        new total = price + interest;
        payment = floatround(float(total) / 16.0, floatround_round);

        if(AccountData[playerid][pMoney] < payment)
            return ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Uang tidak cukup. Pembayaran pertama sebesar $%s.", FormatMoney(payment)));

        VehicleLoanPending[playerid] = true;
        VehicleLoanPendingOwner[playerid] = AccountData[playerid][pID];
        VehicleLoanPendingRemaining[playerid] = total - payment;
        VehicleLoanPendingInstallments[playerid] = 15;
        VehicleLoanPendingNextPayment[playerid] = gettime() + 86400;
        VehicleLoanPendingPayment[playerid] = payment;
    }
    else
    {
        VehicleLoanPending[playerid] = false;
        VehicleLoanPendingOwner[playerid] = 0;
        if(!TempFreeCar[playerid] && AccountData[playerid][pMoney] < price)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang anda tidak cukup!");
    }

    if(!TempFreeCar[playerid])
        TakePlayerMoneyEx(playerid, payment);

    VehicleBuy_Create(playerid, model, price, CARDEALER_DELIVERY_X, CARDEALER_DELIVERY_Y, CARDEALER_DELIVERY_Z, CARDEALER_DELIVERY_A, color, color, 0, 0);

    if(financing)
        ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Kendaraan berhasil dibeli dengan cicilan. Angsuran berikutnya $%s dalam 24 jam.", FormatMoney(payment)));

    CardealerCefClose(playerid);
    return 1;
}

public OnCardealerTestDrive(playerid, browserid, itemindex)
{
    if(browserid != CARDEALER_CEF_BROWSER) return 0;
    if(!CardealerUIOpen[playerid]) return 0;
    if(itemindex < 0 || itemindex >= CardealerItemCount) return 0;

    if(CardealerTestVeh[playerid] != INVALID_VEHICLE_ID)
        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda masih dalam sesi test drive.");

    new model = CardealerItems[itemindex][cdModel],
        color = CardealerPaintColors[CardealerPaint[playerid]];

    CardealerCefClose(playerid);

    CardealerTestVeh[playerid] = CreateVehicle(
        model,
        CARDEALER_TESTDRIVE_X, CARDEALER_TESTDRIVE_Y, CARDEALER_TESTDRIVE_Z, CARDEALER_TESTDRIVE_A,
        color, color, 60000, false
    );

    PutPlayerInVehicleEx(playerid, CardealerTestVeh[playerid], 0);
    SetTimerEx("CardealerTestDriveEnd", CARDEALER_TESTDRIVE_TIME, false, "i", playerid);

    return ShowTDN(playerid, NOTIFICATION_INFO, "Test drive dimulai selama 30 detik.");
}

public CardealerTestDriveEnd(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
    if(CardealerTestVeh[playerid] == INVALID_VEHICLE_ID)
        return 1;

    if(IsPlayerInVehicle(playerid, CardealerTestVeh[playerid]))
        RemovePlayerFromVehicle(playerid);

    DestroyVehicle(CardealerTestVeh[playerid]);
    CardealerTestVeh[playerid] = INVALID_VEHICLE_ID;

    ShowTDN(playerid, NOTIFICATION_INFO, "Sesi test drive telah berakhir.");
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    if(CardealerTestVeh[playerid] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(CardealerTestVeh[playerid]);
        CardealerTestVeh[playerid] = INVALID_VEHICLE_ID;
    }
    if(CardealerPreviewVeh[playerid] != INVALID_VEHICLE_ID)
    {
        DestroyVehicle(CardealerPreviewVeh[playerid]);
        CardealerPreviewVeh[playerid] = INVALID_VEHICLE_ID;
    }
    CardealerUIOpen[playerid] = false;
    return 1;
}
