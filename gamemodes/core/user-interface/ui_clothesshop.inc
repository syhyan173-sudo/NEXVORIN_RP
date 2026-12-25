
#include "core/cef/cef_api"

#define CLOTHES_CEF_RESOURCE        "ui_clothesshop"
#define CLOTHES_CEF_URL             "http://cef/ui_clothesshop/index.html"
#define CLOTH_PER_PAGE              9
#define CLOTHES_ARGUMENT_INTEGER    1
#define CLOTHES_ARG_INT(%0)         1, %0

enum
{
    CLOTH_SKIN = 0,
    CLOTH_TOYS,
    CLOTH_HAT,
    CLOTH_TAS,
    CLOTH_GLASS
};

new bool:ClothesBrowserReady[MAX_PLAYERS],
    bool:ClothesUIOpen[MAX_PLAYERS],
    ClothesUIType[MAX_PLAYERS],
    ClothesUIPage[MAX_PLAYERS],
    ClothesUISel[MAX_PLAYERS];

forward GetClothMax(playerid, type);
forward ClothesShop_GetPrice(type);
forward ClothesShop_GetModel(playerid, type, index);
forward ClothesShop_SetCamera(playerid);
forward ClothesShop_Preview(playerid, type, index);
forward ClothesShop_ResetPreview(playerid);
forward ClothesShop_Purchase(playerid, type, index);

forward OnClothesShopReady(playerid, browserid);
forward OnClothesShopClose(playerid, browserid);
forward OnClothesShopTab(playerid, browserid, type);
forward OnClothesShopPrev(playerid, browserid);
forward OnClothesShopNext(playerid, browserid);
forward OnClothesShopSelect(playerid, browserid, slot);
forward OnClothesShopApply(playerid, browserid);

ClothesShopOnCefInitialize(playerid, success)
{
    ClothesBrowserReady[playerid] = false;
    ClothesUIOpen[playerid] = false;
    ClothesUIType[playerid] = CLOTH_SKIN;
    ClothesUIPage[playerid] = 0;
    ClothesUISel[playerid] = -1;

    if(!success)
        return 1;

    CEF_CreateBrowser(playerid, CLOTHES_CEF_BROWSER, CLOTHES_CEF_URL, false, true);
    CEF_SetBrowserVisible(playerid, CLOTHES_CEF_BROWSER, false);
    return 1;
}

ClothesShopOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, CLOTHES_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, CLOTHES_CEF_BROWSER, false);
    return 1;
}

CreateClothesShopUI()
{
    CEF_AddResource(CLOTHES_CEF_RESOURCE);

    CEF_RegisterEvent("clothes:ready", "OnClothesShopReady");
    CEF_RegisterEvent("clothes:close", "OnClothesShopClose");
    CEF_RegisterEvent("clothes:tab", "OnClothesShopTab", CLOTHES_ARGUMENT_INTEGER);
    CEF_RegisterEvent("clothes:prev", "OnClothesShopPrev");
    CEF_RegisterEvent("clothes:next", "OnClothesShopNext");
    CEF_RegisterEvent("clothes:select", "OnClothesShopSelect", CLOTHES_ARGUMENT_INTEGER);
    CEF_RegisterEvent("clothes:apply", "OnClothesShopApply");
    return 1;
}

stock ClothesShopRequestValid(playerid, browserid)
{
    if(browserid != CLOTHES_CEF_BROWSER) return 0;
    if(!IsPlayerConnected(playerid)) return 0;
    if(!ClothesBrowserReady[playerid] || !ClothesUIOpen[playerid]) return 0;
    return 1;
}

stock ClothesShopPushState(playerid)
{
    new type = ClothesUIType[playerid];
    new maxItems = GetClothMax(playerid, type);
    new totalPages = (maxItems + CLOTH_PER_PAGE - 1) / CLOTH_PER_PAGE;

    CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:state",
        CLOTHES_ARG_INT(type),
        CLOTHES_ARG_INT(ClothesUIPage[playerid]),
        CLOTHES_ARG_INT(totalPages),
        CLOTHES_ARG_INT(maxItems),
        CLOTHES_ARG_INT(ClothesUISel[playerid] + 1),
        CLOTHES_ARG_INT(ClothesShop_GetPrice(type)),
        CLOTHES_ARG_INT(AccountData[playerid][pMoney])
    );
    return 1;
}

stock ClothesShopPushTotals(playerid)
{
    CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:totals",
        CLOTHES_ARG_INT(GetClothMax(playerid, CLOTH_SKIN)),
        CLOTHES_ARG_INT(GetClothMax(playerid, CLOTH_TOYS)),
        CLOTHES_ARG_INT(GetClothMax(playerid, CLOTH_HAT)),
        CLOTHES_ARG_INT(GetClothMax(playerid, CLOTH_TAS)),
        CLOTHES_ARG_INT(GetClothMax(playerid, CLOTH_GLASS))
    );
    return 1;
}

stock ClothesShopPushCatalog(playerid)
{
    if(!ClothesBrowserReady[playerid] || !ClothesUIOpen[playerid])
        return 0;

    new type = ClothesUIType[playerid];
    new maxItems = GetClothMax(playerid, type);
    new start = ClothesUIPage[playerid] * CLOTH_PER_PAGE;

    CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:reset");

    for(new slot = 0; slot < CLOTH_PER_PAGE; slot++)
    {
        new index = start + slot;
        if(index >= maxItems)
            break;

        CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:item",
            CLOTHES_ARG_INT(slot),
            CLOTHES_ARG_INT(index)
        );
    }

    ClothesShopPushState(playerid);
    return 1;
}

ShowClothesShopUI(playerid, type = CLOTH_SKIN)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(CustomChar_CanOpenShop(playerid))
        return CustomChar_OpenShopInPlace(playerid);

    if(!ClothesBrowserReady[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "UI Pakaian belum siap. Pastikan CEF client aktif lalu coba lagi.");

    if(ClothesUIOpen[playerid])
        return 1;

    ClothesUIOpen[playerid] = true;
    ClothesUIType[playerid] = type;
    ClothesUIPage[playerid] = 0;
    ClothesUISel[playerid] = -1;

    ClothesShop_SetCamera(playerid);
    AllGuiHide(playerid);

    CEF_SetBrowserVisible(playerid, CLOTHES_CEF_BROWSER, true);
    CEF_FocusBrowser(playerid, CLOTHES_CEF_BROWSER, true);
    ClothesShopPushTotals(playerid);
    ClothesShopPushCatalog(playerid);
    CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:show");
    return 1;
}

HideClothesShopUI(playerid)
{
    if(!IsPlayerConnected(playerid))
        return 0;

    if(CustomChar_IsShopOpen(playerid))
        return CustomChar_CloseShopInPlace(playerid, false);

    new wasOpen = ClothesUIOpen[playerid];

    ClothesUIOpen[playerid] = false;
    ClothesUISel[playerid] = -1;
    ClothesUIPage[playerid] = 0;

    CEF_FocusBrowser(playerid, CLOTHES_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, CLOTHES_CEF_BROWSER, false);

    ClothesShop_ResetPreview(playerid);

    if(wasOpen)
        AttachPlayerToys(playerid);

    AllGuiShow(playerid);
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    return 1;
}

public OnClothesShopReady(playerid, browserid)
{
    if(browserid != CLOTHES_CEF_BROWSER) return 0;
    ClothesBrowserReady[playerid] = true;

    if(ClothesUIOpen[playerid])
    {
        CEF_SetBrowserVisible(playerid, CLOTHES_CEF_BROWSER, true);
        CEF_FocusBrowser(playerid, CLOTHES_CEF_BROWSER, true);
        ClothesShopPushTotals(playerid);
        ClothesShopPushCatalog(playerid);
        CEF_EmitEvent(playerid, CLOTHES_CEF_BROWSER, "clothes:show");
    }
    return 1;
}

public OnClothesShopClose(playerid, browserid)
{
    if(browserid != CLOTHES_CEF_BROWSER) return 0;
    return HideClothesShopUI(playerid);
}

public OnClothesShopTab(playerid, browserid, type)
{
    if(!ClothesShopRequestValid(playerid, browserid)) return 0;
    if(type < CLOTH_SKIN || type > CLOTH_GLASS) return 0;

    ClothesUIType[playerid] = type;
    ClothesUIPage[playerid] = 0;
    ClothesUISel[playerid] = -1;

    ClothesShop_ResetPreview(playerid);
    AttachPlayerToys(playerid);
    return ClothesShopPushCatalog(playerid);
}

public OnClothesShopPrev(playerid, browserid)
{
    if(!ClothesShopRequestValid(playerid, browserid)) return 0;
    if(ClothesUIPage[playerid] <= 0) return 1;

    ClothesUIPage[playerid]--;
    return ClothesShopPushCatalog(playerid);
}

public OnClothesShopNext(playerid, browserid)
{
    if(!ClothesShopRequestValid(playerid, browserid)) return 0;

    new type = ClothesUIType[playerid];
    new totalPages = (GetClothMax(playerid, type) + CLOTH_PER_PAGE - 1) / CLOTH_PER_PAGE;

    if(ClothesUIPage[playerid] + 1 >= totalPages) return 1;

    ClothesUIPage[playerid]++;
    return ClothesShopPushCatalog(playerid);
}

public OnClothesShopSelect(playerid, browserid, slot)
{
    if(!ClothesShopRequestValid(playerid, browserid)) return 0;
    if(slot < 0 || slot >= CLOTH_PER_PAGE) return 0;

    new type = ClothesUIType[playerid];
    new index = ClothesUIPage[playerid] * CLOTH_PER_PAGE + slot;

    if(index >= GetClothMax(playerid, type)) return 0;

    ClothesUISel[playerid] = index;
    ClothesShop_Preview(playerid, type, index);
    return ClothesShopPushState(playerid);
}

public OnClothesShopApply(playerid, browserid)
{
    if(!ClothesShopRequestValid(playerid, browserid)) return 0;

    new index = ClothesUISel[playerid];
    if(index < 0)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pilih item terlebih dahulu!");

    ClothesShop_Purchase(playerid, ClothesUIType[playerid], index);
    return ClothesShopPushState(playerid);
}
