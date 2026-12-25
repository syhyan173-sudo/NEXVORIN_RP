
#include "core/cef/cef_api"

#define SHOP_WARUNG1_CEF_RESOURCE      "ui_shop_warung1"
#define SHOP_WARUNG1_CEF_URL           "http://cef/ui_shop_warung1/index.html"
#define SHOP_WARUNG1_ITEM_COUNT        19
#define SHOP_WARUNG1_PACK_CELLS        8
#define SHOP_WARUNG1_MAX_QUANTITY      99
#define SHOP_WARUNG1_ARG_INT(%0)       1, %0
#define SHOP_WARUNG1_ARG_PACK(%0)      1, %0[0], 1, %0[1], 1, %0[2], 1, %0[3], 1, %0[4], 1, %0[5], 1, %0[6], 1, %0[7]
#define SHOP_WARUNG1_ARGUMENT_INTEGER  1

enum E_WARUNG1_PAYMENT
{
    WARUNG1_PAY_CASH,
    WARUNG1_PAY_CARD
};

new bool:Warung1BrowserReady[MAX_PLAYERS],
    bool:Warung1UIOpen[MAX_PLAYERS],
    bool:Warung1Processing[MAX_PLAYERS],
    Warung1CartQty[MAX_PLAYERS][SHOP_WARUNG1_ITEM_COUNT];

forward OnWarung1Ready(playerid, browserid);
forward OnWarung1Close(playerid, browserid);
forward OnWarung1Add(playerid, browserid, itemid);
forward OnWarung1Minus(playerid, browserid, itemid);
forward OnWarung1Remove(playerid, browserid, itemid);
forward OnWarung1Clear(playerid, browserid);
forward OnWarung1PayCash(playerid, browserid);
forward OnWarung1PayCard(playerid, browserid);

ShopWarung1OnCefInitialize(playerid, success)
{
    Warung1BrowserReady[playerid] = false;
    Warung1UIOpen[playerid] = false;
    Warung1Processing[playerid] = false;
    ShopWarung1ResetCart(playerid);

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, SHOP_WARUNG1_CEF_BROWSER, SHOP_WARUNG1_CEF_URL, false, true);
    CEF_SetBrowserVisible(playerid, SHOP_WARUNG1_CEF_BROWSER, false);
    return 1;
}

ShopWarung1OnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, SHOP_WARUNG1_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, SHOP_WARUNG1_CEF_BROWSER, false);
    return 1;
}

CreateWarung1UI()
{
    CEF_AddResource(SHOP_WARUNG1_CEF_RESOURCE);

    CEF_RegisterEvent("shop:ready", "OnWarung1Ready");
    CEF_RegisterEvent("shop:close", "OnWarung1Close");
    CEF_RegisterEvent("shop:add", "OnWarung1Add", SHOP_WARUNG1_ARGUMENT_INTEGER);
    CEF_RegisterEvent("shop:minus", "OnWarung1Minus", SHOP_WARUNG1_ARGUMENT_INTEGER);
    CEF_RegisterEvent("shop:remove", "OnWarung1Remove", SHOP_WARUNG1_ARGUMENT_INTEGER);
    CEF_RegisterEvent("shop:clear", "OnWarung1Clear");
    CEF_RegisterEvent("shop:paycash", "OnWarung1PayCash");
    CEF_RegisterEvent("shop:paycard", "OnWarung1PayCard");
    return 1;
}

stock ShopWarung1ResetCart(playerid)
{
    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
        Warung1CartQty[playerid][i] = 0;
    return 1;
}

stock ShopWarung1PackText(const source[], packed[SHOP_WARUNG1_PACK_CELLS])
{
    new len = strlen(source), index, value, character;

    for(new cell = 0; cell < SHOP_WARUNG1_PACK_CELLS; cell++)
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

stock ShopWarung1IsSingleItem(itemid)
{
    if(itemid >= 5 && itemid <= 9) return 1;
    if(itemid == 11 || itemid == 18) return 1;
    return 0;
}

stock ShopWarung1GetTotals(playerid, &itemCount, &totalPrice)
{
    itemCount = 0;
    totalPrice = 0;

    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
    {
        if(Warung1CartQty[playerid][i] <= 0)
            continue;

        itemCount += Warung1CartQty[playerid][i];
        totalPrice += g_MarketDetails[i][e_shopPrice] * Warung1CartQty[playerid][i];
    }
    return 1;
}

stock ShopWarung1PushState(playerid)
{
    if(!Warung1BrowserReady[playerid] || !Warung1UIOpen[playerid])
        return 0;

    new itemCount, totalPrice;
    ShopWarung1GetTotals(playerid, itemCount, totalPrice);

    CEF_EmitEvent(playerid, SHOP_WARUNG1_CEF_BROWSER, "shop:cartreset");

    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
    {
        if(Warung1CartQty[playerid][i] > 0)
        {
            CEF_EmitEvent(
                playerid,
                SHOP_WARUNG1_CEF_BROWSER,
                "shop:cartline",
                SHOP_WARUNG1_ARG_INT(i),
                SHOP_WARUNG1_ARG_INT(Warung1CartQty[playerid][i])
            );
        }
    }

    CEF_EmitEvent(
        playerid,
        SHOP_WARUNG1_CEF_BROWSER,
        "shop:summary",
        SHOP_WARUNG1_ARG_INT(itemCount),
        SHOP_WARUNG1_ARG_INT(totalPrice),
        SHOP_WARUNG1_ARG_INT(AccountData[playerid][pMoney]),
        SHOP_WARUNG1_ARG_INT(AccountData[playerid][pBankMoney])
    );
    return 1;
}

stock ShopWarung1PushCatalog(playerid)
{
    if(!Warung1BrowserReady[playerid])
        return 0;

    new itemName[32], packedName[SHOP_WARUNG1_PACK_CELLS];

    CEF_EmitEvent(playerid, SHOP_WARUNG1_CEF_BROWSER, "shop:catalogreset");

    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
    {
        strunpack(itemName, g_MarketDetails[i][e_shopName]);
        ShopWarung1PackText(itemName, packedName);

        CEF_EmitEvent(
            playerid,
            SHOP_WARUNG1_CEF_BROWSER,
            "shop:product",
            SHOP_WARUNG1_ARG_INT(i),
            SHOP_WARUNG1_ARG_INT(g_MarketDetails[i][e_shopModel]),
            SHOP_WARUNG1_ARG_INT(g_MarketDetails[i][e_shopPrice]),
            SHOP_WARUNG1_ARG_PACK(packedName)
        );
    }

    ShopWarung1PushState(playerid);
    return 1;
}

stock ShowWarung1UI(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(!Warung1BrowserReady[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "UI Warung belum siap. Pastikan CEF client aktif lalu coba lagi.");

    if(Warung1UIOpen[playerid])
        return 1;

    ShopWarung1ResetCart(playerid);
    Warung1UIOpen[playerid] = true;
    Warung1Processing[playerid] = false;
    SetPVarInt(playerid, "ShopType", SHOP_MARKET);
    SetPVarInt(playerid, "Shop_ItemID", -1);
    SetPVarInt(playerid, "ShopAmount", 1);

    CEF_SetBrowserVisible(playerid, SHOP_WARUNG1_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, SHOP_WARUNG1_CEF_BROWSER, true);
    ShopWarung1PushCatalog(playerid);
    CEF_EmitEvent(playerid, SHOP_WARUNG1_CEF_BROWSER, "shop:show");
    return 1;
}

stock HideWarung1UI(playerid)
{
    Warung1UIOpen[playerid] = false;
    Warung1Processing[playerid] = false;

    if(IsPlayerConnected(playerid))
    {
        CEF_FocusBrowser(playerid, SHOP_WARUNG1_CEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, SHOP_WARUNG1_CEF_BROWSER, false);
        SetPVarInt(playerid, "ShopType", 0);
        SetPVarInt(playerid, "Shop_ItemID", -1);
    }
    ShopWarung1ResetCart(playerid);
    return 1;
}

stock ShopWarung1RequestValid(playerid, browserid)
{
    if(browserid != SHOP_WARUNG1_CEF_BROWSER) return 0;
    if(!IsPlayerConnected(playerid)) return 0;
    if(!Warung1BrowserReady[playerid] || !Warung1UIOpen[playerid]) return 0;
    return 1;
}

stock ShopWarung1Update(playerid)
{
    ShopWarung1PushState(playerid);
    return 1;
}

stock ShopWarung1CanFitCart(playerid)
{
    new requiredSlots, itemName[32], previousName[32], bool:alreadyCounted;
    new Float:incomingWeight;

    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
    {
        new quantity = Warung1CartQty[playerid][i];
        if(quantity <= 0 || (i >= 5 && i <= 9))
            continue;

        strunpack(itemName, g_MarketDetails[i][e_shopName]);

        if(i == 11 && PlayerHasItem(playerid, "Obeng"))
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Obeng!");
            return 0;
        }
        if(i == 18 && PlayerHasItem(playerid, "Toll Card"))
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, "Anda sudah memiliki Toll Card!");
            return 0;
        }

        incomingWeight += float(quantity * GetItemWeight(itemName)) / 1000.0;

        if(Inventory_GetItemID(playerid, itemName) == -1)
        {
            alreadyCounted = false;
            for(new previous = 0; previous < i; previous++)
            {
                if(Warung1CartQty[playerid][previous] <= 0)
                    continue;

                strunpack(previousName, g_MarketDetails[previous][e_shopName]);
                if(!strcmp(itemName, previousName, true))
                {
                    alreadyCounted = true;
                    break;
                }
            }
            if(!alreadyCounted)
                requiredSlots++;
        }
    }

    if(Inventory_Items(playerid) + requiredSlots > MAX_INVENTORY)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Slot inventory tidak cukup untuk semua barang di keranjang!");
        return 0;
    }

    if(GetTotalWeightFloat(playerid) + incomingWeight > GetPlayerInventoryWeight(playerid))
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, "Berat inventory tidak cukup untuk semua barang di keranjang!");
        return 0;
    }

    return 1;
}

stock ShopWarung1GiveCartItems(playerid)
{
    new itemName[32], itemModel, quantity;

    for(new i = 0; i < SHOP_WARUNG1_ITEM_COUNT; i++)
    {
        quantity = Warung1CartQty[playerid][i];
        if(quantity <= 0)
            continue;

        strunpack(itemName, g_MarketDetails[i][e_shopName]);
        itemModel = g_MarketDetails[i][e_shopModel];

        switch(i)
        {
            case 5: GivePlayerWeaponEx(playerid, 5, 1, WEAPON_TYPE_PLAYER);
            case 6: GivePlayerWeaponEx(playerid, 4, 1, WEAPON_TYPE_PLAYER);
            case 7: GivePlayerWeaponEx(playerid, 2, 1, WEAPON_TYPE_PLAYER);
            case 8: GivePlayerWeaponEx(playerid, 4, 1, WEAPON_TYPE_PLAYER);
            case 9: AccountData[playerid][pHasHuntingRifle] = true;
            default:
            {
                Inventory_Add(playerid, itemName, itemModel, quantity);
                ShowItemBox(playerid, itemName, sprintf("Received %dx", quantity), itemModel, 6);
            }
        }

        if(i == 5 || i == 6 || i == 7 || i == 8 || i == 9)
        {
            ShowItemBox(playerid, itemName, "Received 1x", itemModel, 6);
        }
    }
    return 1;
}

stock ShopWarung1SaveBank(playerid, amount)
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

stock ShopWarung1PurchaseCart(playerid, E_WARUNG1_PAYMENT:paymentType)
{
    if(Warung1Processing[playerid])
        return 0;

    new itemCount, totalPrice;
    ShopWarung1GetTotals(playerid, itemCount, totalPrice);

    if(itemCount <= 0 || totalPrice <= 0)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Keranjang masih kosong!");

    if(paymentType == WARUNG1_PAY_CASH && AccountData[playerid][pMoney] < totalPrice)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Uang tunai anda tidak mencukupi!");

    if(paymentType == WARUNG1_PAY_CARD && AccountData[playerid][pBankMoney] < totalPrice)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Saldo rekening anda tidak mencukupi!");

    if(!ShopWarung1CanFitCart(playerid))
    {
        ShopWarung1Update(playerid);
        return 0;
    }

    Warung1Processing[playerid] = true;
    ShopWarung1GiveCartItems(playerid);

    if(paymentType == WARUNG1_PAY_CASH)
    {
        TakePlayerMoneyEx(playerid, totalPrice);
        ShowItemBox(playerid, "Cash", sprintf("Removed $%s", FormatMoney(totalPrice)), 1212, 5);
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembayaran tunai berhasil. Terima kasih sudah berbelanja!");
    }
    else
    {
        ShopWarung1SaveBank(playerid, totalPrice);
        ShowItemBox(playerid, "Bank", sprintf("Removed $%s", FormatMoney(totalPrice)), 1212, 5);
        ShowTDN(playerid, NOTIFICATION_SUCCESS, "Pembayaran kartu berhasil. Terima kasih sudah berbelanja!");
    }

    ShopWarung1ResetCart(playerid);
    Warung1Processing[playerid] = false;
    ShopWarung1Update(playerid);
    return 1;
}

public OnWarung1Ready(playerid, browserid)
{
    if(browserid != SHOP_WARUNG1_CEF_BROWSER) return 0;
    Warung1BrowserReady[playerid] = true;

    if(Warung1UIOpen[playerid])
    {
        CEF_SetBrowserVisible(playerid, SHOP_WARUNG1_CEF_BROWSER, true);
        CEF_FocusBrowser(playerid, SHOP_WARUNG1_CEF_BROWSER, true);
        ShopWarung1PushCatalog(playerid);
        CEF_EmitEvent(playerid, SHOP_WARUNG1_CEF_BROWSER, "shop:show");
    }
    return 1;
}

public OnWarung1Close(playerid, browserid)
{
    if(browserid != SHOP_WARUNG1_CEF_BROWSER) return 0;
    return HideWarung1UI(playerid);
}

public OnWarung1Add(playerid, browserid, itemid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= SHOP_WARUNG1_ITEM_COUNT) return 0;

    if(ShopWarung1IsSingleItem(itemid))
        Warung1CartQty[playerid][itemid] = 1;
    else if(Warung1CartQty[playerid][itemid] < SHOP_WARUNG1_MAX_QUANTITY)
        Warung1CartQty[playerid][itemid]++;

    return ShopWarung1Update(playerid);
}

public OnWarung1Minus(playerid, browserid, itemid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= SHOP_WARUNG1_ITEM_COUNT) return 0;

    if(Warung1CartQty[playerid][itemid] > 0)
        Warung1CartQty[playerid][itemid]--;

    return ShopWarung1Update(playerid);
}

public OnWarung1Remove(playerid, browserid, itemid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    if(itemid < 0 || itemid >= SHOP_WARUNG1_ITEM_COUNT) return 0;

    Warung1CartQty[playerid][itemid] = 0;
    return ShopWarung1Update(playerid);
}

public OnWarung1Clear(playerid, browserid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    ShopWarung1ResetCart(playerid);
    return ShopWarung1Update(playerid);
}

public OnWarung1PayCash(playerid, browserid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    return ShopWarung1PurchaseCart(playerid, WARUNG1_PAY_CASH);
}

public OnWarung1PayCard(playerid, browserid)
{
    if(!ShopWarung1RequestValid(playerid, browserid)) return 0;
    return ShopWarung1PurchaseCart(playerid, WARUNG1_PAY_CARD);
}
