
#include "core/cef/cef_api"

#define ELECTRONIC_SHOP_RESOURCE         "ui_shop_electronic"
#define ELECTRONIC_SHOP_URL              "http://cef/ui_shop_electronic/index.html"
#define ELECTRONIC_SHOP_ITEM_COUNT       6
#define ELECTRONIC_SHOP_PACK_CELLS       8
#define ELECTRONIC_SHOP_MAX_ETOLL_TOPUP  100000
#define ELECTRONIC_SHOP_ARG_INT(%0)      1, %0
#define ELECTRONIC_SHOP_ARG_PACK(%0)     1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]
#define ELECTRONIC_SHOP_ARGUMENT_INTEGER 1

enum E_ELECTRONIC_PAYMENT
{
    ELECTRONIC_PAY_CASH,
    ELECTRONIC_PAY_CARD
};

new bool:ElectronicShopBrowserReady[MAX_PLAYERS],
    bool:ElectronicShopUIOpen[MAX_PLAYERS],
    bool:ElectronicShopProcessing[MAX_PLAYERS],
    ElectronicShopCartQty[MAX_PLAYERS][ELECTRONIC_SHOP_ITEM_COUNT];

forward ElectronicShopOnCefInitialize(playerid, success);
forward ElectronicShopOnBrowserCreated(playerid);
forward OnElectronicShopReady(playerid, browserid);
forward OnElectronicShopClose(playerid, browserid);
forward OnElectronicShopAdd(playerid, browserid, itemid);
forward OnElectronicShopMinus(playerid, browserid, itemid);
forward OnElectronicShopRemove(playerid, browserid, itemid);
forward OnElectronicShopClear(playerid, browserid);
forward OnElectronicShopPayCash(playerid, browserid);
forward OnElectronicShopPayCard(playerid, browserid);

ElectronicShopOnCefInitialize(playerid, success)
{
    ElectronicShopBrowserReady[playerid] = false;
    ElectronicShopUIOpen[playerid] = false;
    ElectronicShopProcessing[playerid] = false;
    ElectronicShopResetCart(playerid);

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, ELECTRONIC_SHOP_BROWSER, ELECTRONIC_SHOP_URL, false, true);
    CEF_SetBrowserVisible(playerid, ELECTRONIC_SHOP_BROWSER, false);
    return 1;
}

ElectronicShopOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, ELECTRONIC_SHOP_BROWSER, false);
    CEF_SetBrowserVisible(playerid, ELECTRONIC_SHOP_BROWSER, false);
    return 1;
}

CreateElectronicShopUI()
{
    CEF_AddResource(ELECTRONIC_SHOP_RESOURCE);

    CEF_RegisterEvent("electronic:ready", "OnElectronicShopReady");
    CEF_RegisterEvent("electronic:close", "OnElectronicShopClose");
    CEF_RegisterEvent("electronic:add", "OnElectronicShopAdd", ELECTRONIC_SHOP_ARGUMENT_INTEGER);
    CEF_RegisterEvent("electronic:minus", "OnElectronicShopMinus", ELECTRONIC_SHOP_ARGUMENT_INTEGER);
    CEF_RegisterEvent("electronic:remove", "OnElectronicShopRemove", ELECTRONIC_SHOP_ARGUMENT_INTEGER);
    CEF_RegisterEvent("electronic:clear", "OnElectronicShopClear");
    CEF_RegisterEvent("electronic:paycash", "OnElectronicShopPayCash");
    CEF_RegisterEvent("electronic:paycard", "OnElectronicShopPayCard");
    return 1;
}

stock ElectronicShopResetCart(playerid)
{
    for(new i = 0; i < ELECTRONIC_SHOP_ITEM_COUNT; i++)
        ElectronicShopCartQty[playerid][i] = 0;
    return 1;
}

stock ElectronicShopPackText(const source[], packed[ELECTRONIC_SHOP_PACK_CELLS])
{
    new len = strlen(source), index, value, character;

    for(new cell = 0; cell < ELECTRONIC_SHOP_PACK_CELLS; cell++)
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

stock ElectronicShopIsUniqueItem(itemid)
{
    return (itemid >= 0 && itemid <= 4);
}

stock ElectronicShopGetTotals(playerid, &itemCount, &totalPrice)
{
    itemCount = 0;
    totalPrice = 0;

    for(new i = 0; i < ELECTRONIC_SHOP_ITEM_COUNT; i++)
    {
        if(ElectronicShopCartQty[playerid][i] <= 0)
            continue;

        itemCount += ElectronicShopCartQty[playerid][i];
        totalPrice += g_ElectronicDetails[i][e_shopPrice] * ElectronicShopCartQty[playerid][i];
    }
    return 1;
}

stock ElectronicShopPushState(playerid)
{
    if(!ElectronicShopBrowserReady[playerid] || !ElectronicShopUIOpen[playerid])
        return 0;

    new itemCount, totalPrice;
    ElectronicShopGetTotals(playerid, itemCount, totalPrice);

    CEF_EmitEvent(playerid, ELECTRONIC_SHOP_BROWSER, "electronic:cartreset");

    for(new i = 0; i < ELECTRONIC_SHOP_ITEM_COUNT; i++)
    {
        if(ElectronicShopCartQty[playerid][i] > 0)
        {
            CEF_EmitEvent(
                playerid,
                ELECTRONIC_SHOP_BROWSER,
                "electronic:cartline",
                ELECTRONIC_SHOP_ARG_INT(i),
                ELECTRONIC_SHOP_ARG_INT(ElectronicShopCartQty[playerid][i])
            );
        }
    }

    CEF_EmitEvent(
        playerid,
        ELECTRONIC_SHOP_BROWSER,
        "electronic:summary",
        ELECTRONIC_SHOP_ARG_INT(itemCount),
        ELECTRONIC_SHOP_ARG_INT(totalPrice),
        ELECTRONIC_SHOP_ARG_INT(AccountData[playerid][pMoney]),
        ELECTRONIC_SHOP_ARG_INT(AccountData[playerid][pBankMoney]),
        ELECTRONIC_SHOP_ARG_INT(AccountData[playerid][pVIP])
    );
    return 1;
}

stock ElectronicShopPushCatalog(playerid)
{
    if(!ElectronicShopBrowserReady[playerid])
        return 0;

    new itemName[32], packedName[ELECTRONIC_SHOP_PACK_CELLS];
    CEF_EmitEvent(playerid, ELECTRONIC_SHOP_BROWSER, "electronic:catalogreset");

    for(new i = 0; i < ELECTRONIC_SHOP_ITEM_COUNT; i++)
    {
        strunpack(itemName, g_ElectronicDetails[i][e_shopName]);
        ElectronicShopPackText(itemName, packedName);

        CEF_EmitEvent(
            playerid,
            ELECTRONIC_SHOP_BROWSER,
            "electronic:product",
            ELECTRONIC_SHOP_ARG_INT(i),
            ELECTRONIC_SHOP_ARG_INT(g_ElectronicDetails[i][e_shopModel]),
            ELECTRONIC_SHOP_ARG_INT(g_ElectronicDetails[i][e_shopPrice]),
            ELECTRONIC_SHOP_ARG_PACK(packedName)
        );
    }

    ElectronicShopPushState(playerid);
    return 1;
}

stock ShowElectronicShopUI(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(!ElectronicShopBrowserReady[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Electronic Shop belum siap. Pastikan client CEF aktif lalu coba lagi.");

    if(ElectronicShopUIOpen[playerid])
        return 1;

    ElectronicShopResetCart(playerid);
    ElectronicShopUIOpen[playerid] = true;
    ElectronicShopProcessing[playerid] = false;
    SetPVarInt(playerid, "ShopType", SHOP_ELECTRONIC);
    SetPVarInt(playerid, "Shop_ItemID", -1);
    SetPVarInt(playerid, "ShopAmount", 1);

    CEF_SetBrowserVisible(playerid, ELECTRONIC_SHOP_BROWSER, true);
    CEF_FocusBrowser(playerid, ELECTRONIC_SHOP_BROWSER, true);
    ElectronicShopPushCatalog(playerid);
    CEF_EmitEvent(playerid, ELECTRONIC_SHOP_BROWSER, "electronic:show");
    return 1;
}

stock HideElectronicShopUI(playerid)
{
    ElectronicShopUIOpen[playerid] = false;
    ElectronicShopProcessing[playerid] = false;

    if(IsPlayerConnected(playerid))
    {
        CEF_FocusBrowser(playerid, ELECTRONIC_SHOP_BROWSER, false);
        CEF_SetBrowserVisible(playerid, ELECTRONIC_SHOP_BROWSER, false);
        SetPVarInt(playerid, "ShopType", 0);
        SetPVarInt(playerid, "Shop_ItemID", -1);
    }
    ElectronicShopResetCart(playerid);
    return 1;
}

stock ElectronicShopRequestValid(playerid, browserid)
{
    if(browserid != ELECTRONIC_SHOP_BROWSER) return 0;
    if(!IsPlayerConnected(playerid)) return 0;
    if(!ElectronicShopBrowserReady[playerid] || !ElectronicShopUIOpen[playerid]) return 0;
    return 1;
}

stock ElectronicShopUpdate(playerid)
{
    ElectronicShopPushState(playerid);
    return 1;
}

stock ElectronicShopValidateCart(playerid)
{
    new Float:incomingWeight;
    new requiredSlots;

    if(ElectronicShopCartQty[playerid][0] > 0)
    {
        if(PlayerHasItem(playerid, "Smartphone"))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Smartphone!");

        incomingWeight += float(GetItemWeight("Smartphone")) / 1000.0;
    }

    if(ElectronicShopCartQty[playerid][1] > 0)
    {
        if(PlayerHasItem(playerid, "Radio") || PlayerVoiceData[playerid][pHasRadio])
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Radio!");
    }

    if(ElectronicShopCartQty[playerid][2] > 0)
    {
        if(PlayerHasItem(playerid, "Earphone") || AccountData[playerid][pEarphone])
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Earphone!");
    }

    if(ElectronicShopCartQty[playerid][3] > 0)
    {
        if(AccountData[playerid][pVIP] < 1)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Boombox hanya tersedia untuk Donatur VIP!");
        if(PlayerHasItem(playerid, "Boombox") || AccountData[playerid][pBoombox])
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Boombox!");
    }

    if(ElectronicShopCartQty[playerid][4] > 0)
    {
        if(AccountData[playerid][pVIP] < 2)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Vape hanya tersedia untuk Donatur VIP Super Pinky!");
        if(PlayerHasItem(playerid, "Vape"))
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Vape!");

        if(Inventory_GetItemID(playerid, "Vape") == -1)
            requiredSlots++;
        incomingWeight += float(GetItemWeight("Vape")) / 1000.0;
    }

    if(ElectronicShopCartQty[playerid][5] > 0 && !PlayerHasItem(playerid, "Toll Card"))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda harus memiliki Toll Card untuk mengisi Saldo E-Toll!");

    if(ElectronicShopCartQty[playerid][5] > 0 && AccountData[playerid][pSaldoEToll] > 2000000000 - ElectronicShopCartQty[playerid][5])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo E-Toll sudah mencapai batas maksimum!");

    if(requiredSlots > 0 && Inventory_Items(playerid) + requiredSlots > MAX_INVENTORY)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Slot inventory tidak cukup untuk menyimpan Vape!");

    if(incomingWeight > 0.0 && GetTotalWeightFloat(playerid) + incomingWeight > GetPlayerInventoryWeight(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Berat inventory anda tidak mencukupi!");

    return 1;
}

stock ElectronicShopSaveBank(playerid, amount)
{
    new query[160];
    AccountData[playerid][pBankMoney] -= amount;
    mysql_format(
        g_SQL,
        query,
        sizeof(query),
        "UPDATE `player_characters` SET `Char_BankMoney` = %d WHERE `pID` = %d",
        AccountData[playerid][pBankMoney],
        AccountData[playerid][pID]
    );
    mysql_pquery(g_SQL, query);
    return 1;
}

stock ElectronicShopGiveCart(playerid)
{
    new itemName[32], itemModel;

    for(new i = 0; i < ELECTRONIC_SHOP_ITEM_COUNT; i++)
    {
        if(ElectronicShopCartQty[playerid][i] <= 0)
            continue;

        strunpack(itemName, g_ElectronicDetails[i][e_shopName]);
        itemModel = g_ElectronicDetails[i][e_shopModel];

        switch(i)
        {
            case 0:
            {
                new query[128];
                mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM `player_phones` WHERE `phoneOwner`=%d", AccountData[playerid][pID]);
                mysql_pquery(g_SQL, query, "OnPlayerBuySmartphone", "i", playerid);
                ShowItemBox(playerid, itemName, "Received 1x", itemModel, 5);
            }
            case 1: // Radio
            {
                PlayerVoiceData[playerid][pHasRadio] = true;
                ShowItemBox(playerid, itemName, "Received 1x", itemModel, 5);
            }
            case 2: // Earphone
            {
                AccountData[playerid][pEarphone] = true;
                ShowItemBox(playerid, itemName, "Received 1x", itemModel, 5);
            }
            case 3: // Boombox
            {
                AccountData[playerid][pBoombox] = true;
                ShowItemBox(playerid, itemName, "Received 1x", itemModel, 5);
            }
            case 4: // Vape
            {
                Inventory_Add(playerid, itemName, itemModel, 1);
                ShowItemBox(playerid, itemName, "Received 1x", itemModel, 5);
            }
            case 5:
            {
                AccountData[playerid][pSaldoEToll] += ElectronicShopCartQty[playerid][i];
                ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Saldo E-Toll bertambah %s. Saldo sekarang %s.", FormatMoney(ElectronicShopCartQty[playerid][i]), FormatMoney(AccountData[playerid][pSaldoEToll])));
            }
        }
    }
    return 1;
}

stock ElectronicShopPurchaseCart(playerid, E_ELECTRONIC_PAYMENT:paymentType)
{
    if(ElectronicShopProcessing[playerid])
        return 0;

    new itemCount, totalPrice;
    ElectronicShopGetTotals(playerid, itemCount, totalPrice);

    if(itemCount <= 0 || totalPrice <= 0)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Keranjang masih kosong!");

    if(!ElectronicShopValidateCart(playerid))
    {
        ElectronicShopUpdate(playerid);
        return 0;
    }

    if(paymentType == ELECTRONIC_PAY_CASH && AccountData[playerid][pMoney] < totalPrice)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang tunai anda tidak mencukupi!");

    if(paymentType == ELECTRONIC_PAY_CARD && AccountData[playerid][pBankMoney] < totalPrice)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo rekening anda tidak mencukupi!");

    ElectronicShopProcessing[playerid] = true;
    ElectronicShopGiveCart(playerid);

    if(paymentType == ELECTRONIC_PAY_CASH)
    {
        TakePlayerMoneyEx(playerid, totalPrice);
        ShowItemBox(playerid, "Cash", sprintf("Removed $%s", FormatMoney(totalPrice)), 1212, 5);
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembayaran tunai berhasil. Terima kasih sudah berbelanja!");
    }
    else
    {
        ElectronicShopSaveBank(playerid, totalPrice);
        ShowItemBox(playerid, "Bank", sprintf("Removed $%s", FormatMoney(totalPrice)), 1212, 5);
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembayaran kartu berhasil. Terima kasih sudah berbelanja!");
    }

    ElectronicShopResetCart(playerid);
    ElectronicShopProcessing[playerid] = false;
    ElectronicShopUpdate(playerid);
    return 1;
}

public OnElectronicShopReady(playerid, browserid)
{
    if(browserid != ELECTRONIC_SHOP_BROWSER) return 0;
    ElectronicShopBrowserReady[playerid] = true;

    if(ElectronicShopUIOpen[playerid])
    {
        CEF_SetBrowserVisible(playerid, ELECTRONIC_SHOP_BROWSER, true);
        CEF_FocusBrowser(playerid, ELECTRONIC_SHOP_BROWSER, true);
        ElectronicShopPushCatalog(playerid);
        CEF_EmitEvent(playerid, ELECTRONIC_SHOP_BROWSER, "electronic:show");
    }
    return 1;
}

public OnElectronicShopClose(playerid, browserid)
{
    if(browserid != ELECTRONIC_SHOP_BROWSER) return 0;
    return HideElectronicShopUI(playerid);
}

public OnElectronicShopAdd(playerid, browserid, itemid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= ELECTRONIC_SHOP_ITEM_COUNT) return 0;

    if(ElectronicShopIsUniqueItem(itemid))
        ElectronicShopCartQty[playerid][itemid] = 1;
    else if(ElectronicShopCartQty[playerid][itemid] < ELECTRONIC_SHOP_MAX_ETOLL_TOPUP)
        ElectronicShopCartQty[playerid][itemid]++;

    return ElectronicShopUpdate(playerid);
}

public OnElectronicShopMinus(playerid, browserid, itemid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= ELECTRONIC_SHOP_ITEM_COUNT) return 0;

    if(ElectronicShopCartQty[playerid][itemid] > 0)
        ElectronicShopCartQty[playerid][itemid]--;

    return ElectronicShopUpdate(playerid);
}

public OnElectronicShopRemove(playerid, browserid, itemid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= ELECTRONIC_SHOP_ITEM_COUNT) return 0;

    ElectronicShopCartQty[playerid][itemid] = 0;
    return ElectronicShopUpdate(playerid);
}

public OnElectronicShopClear(playerid, browserid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    ElectronicShopResetCart(playerid);
    return ElectronicShopUpdate(playerid);
}

public OnElectronicShopPayCash(playerid, browserid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    return ElectronicShopPurchaseCart(playerid, ELECTRONIC_PAY_CASH);
}

public OnElectronicShopPayCard(playerid, browserid)
{
    if(!ElectronicShopRequestValid(playerid, browserid)) return 0;
    return ElectronicShopPurchaseCart(playerid, ELECTRONIC_PAY_CARD);
}
