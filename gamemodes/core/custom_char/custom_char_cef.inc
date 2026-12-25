#if defined _CUSTOM_CHAR_CEF_INC
    #endinput
#endif
#define _CUSTOM_CHAR_CEF_INC

#define CC_ARG_INT              1
#define CC_EMIT_INT(%0)         1, %0

forward OnCustomCharReady(playerid, browserid);
forward OnCustomCharGender(playerid, browserid, skinId);
forward OnCustomCharTone(playerid, browserid, tone);
forward OnCustomCharPart(playerid, browserid, partId, style, tex, colorIdx);
forward OnCustomCharCamera(playerid, browserid, camMode);
forward OnCustomCharRotate(playerid, browserid, deltaDeg);
forward OnCustomCharBoard(playerid, browserid, enable);
forward OnCustomCharSwitchPage(playerid, browserid, pageId);
forward OnCustomCharConfirm(playerid, browserid);
forward OnCustomCharCancel(playerid, browserid);

stock CustomChar_GetPageUrl(pageId, dest[], size = sizeof dest)
{
    switch(pageId)
    {
        case CUSTOMCHAR_PAGE_SHOP:   format(dest, size, "%s", CEF_URL_CUSTOMCHAR_SHOP);
        case CUSTOMCHAR_PAGE_BARBER: format(dest, size, "%s", CEF_URL_CUSTOMCHAR_BARBER);
        case CUSTOMCHAR_PAGE_TATTOO: format(dest, size, "%s", CEF_URL_CUSTOMCHAR_TATTOO);
        case CUSTOMCHAR_PAGE_POLICE: format(dest, size, "%s", CEF_URL_CUSTOMCHAR_POLICE);
        default:                     format(dest, size, "%s", CEF_URL_CUSTOMCHAR_CREATOR);
    }
    return 1;
}

// Rate limit server untuk event yang menulis DB / memuat ulang halaman. Slider (tone, part, rotate) sengaja tidak dibatasi:
// event yang dibuang di tengah drag bisa membuat nilai server tertinggal dari UI.
#define CC_RL_NAV_MS            300
#define CC_RL_SAVE_MS           1000
#define CC_RL_NAV               0
#define CC_RL_SAVE              1
new gCcLastEvt[MAX_PLAYERS][2];

stock CustomChar_RateOk(playerid, kind, minMs)
{
    new now = GetTickCount();
    if(now - gCcLastEvt[playerid][kind] < minMs) return 0;
    gCcLastEvt[playerid][kind] = now;
    return 1;
}

stock CustomChar_ValidRequest(playerid, browserid)
{
    if(browserid != CUSTOMCHAR_CEF_BROWSER) return 0;
    if(!IsPlayerConnected(playerid) || !gCustomChar[playerid][ccInStudio] || !CustomCharReady[playerid]) return 0;
    return 1;
}

public CustomCharOnCefInitialize(playerid, success)
{
    CustomCharCefOk[playerid] = (success != 0);
    if(!success)
    {
        CustomCharBrowser[playerid] = false;
        CustomCharReady[playerid] = false;
    }
    return 1;
}

public CustomCharOnBrowserCreated(playerid)
{
    if(gCustomChar[playerid][ccInStudio])
    {
        CEF_SetBrowserVisible(playerid, CUSTOMCHAR_CEF_BROWSER, true);
        CEF_FocusBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, true);
    }
    else
    {
        CEF_FocusBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, false);
        CEF_SetBrowserVisible(playerid, CUSTOMCHAR_CEF_BROWSER, false);
    }
    return 1;
}

public CustomChar_InitCef()
{
    // Intentionally omit CEF_AddResource(CEF_RESOURCE_CUSTOMCHAR): 32 resources exceed Cef.dll v1.4.2's 4096-byte RequestJoin list.
    CEF_RegisterEvent("customchar:ready", "OnCustomCharReady");
    CEF_RegisterEvent("customchar:gender", "OnCustomCharGender", CC_ARG_INT);
    CEF_RegisterEvent("customchar:tone", "OnCustomCharTone", CC_ARG_INT);
    CEF_RegisterEvent("customchar:part", "OnCustomCharPart", CC_ARG_INT, CC_ARG_INT, CC_ARG_INT, CC_ARG_INT);
    CEF_RegisterEvent("customchar:camera", "OnCustomCharCamera", CC_ARG_INT);
    CEF_RegisterEvent("customchar:rotate", "OnCustomCharRotate", CC_ARG_INT);
    CEF_RegisterEvent("customchar:board", "OnCustomCharBoard", CC_ARG_INT);
    CEF_RegisterEvent("customchar:switchPage", "OnCustomCharSwitchPage", CC_ARG_INT);
    CEF_RegisterEvent("customchar:confirm", "OnCustomCharConfirm");
    CEF_RegisterEvent("customchar:cancel", "OnCustomCharCancel");
    return 1;
}

public CustomChar_ShowBrowser(playerid, pageId)
{
    if(!CustomCharCefOk[playerid]) return 0;

    new url[96];
    CustomChar_GetPageUrl(pageId, url);
    CustomCharReady[playerid] = false;

    if(!CustomCharBrowser[playerid])
    {
        CustomCharBrowser[playerid] = true;
        CEF_CreateBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, url, true, false);
    }
    else
    {
        CEF_LoadUrl(playerid, CUSTOMCHAR_CEF_BROWSER, url);
        CEF_SetBrowserVisible(playerid, CUSTOMCHAR_CEF_BROWSER, true);
        CEF_FocusBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, true);
    }
    return 1;
}

public CustomChar_HideBrowser(playerid)
{
    if(!CustomCharBrowser[playerid]) return 0;
    CustomCharReady[playerid] = false;
    CEF_FocusBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, false);
    CEF_SetBrowserVisible(playerid, CUSTOMCHAR_CEF_BROWSER, false);
    return 1;
}

public CustomChar_EmitInit(playerid)
{
    if(!CustomCharBrowser[playerid] || !CustomCharReady[playerid]) return 0;

    new uiMode = gCustomChar[playerid][ccInRegCreator] ? 1 : (gCustomChar[playerid][ccShopMode] ? 2 : 0);
    CEF_EmitEvent(playerid, CUSTOMCHAR_CEF_BROWSER, "customchar:init",
        CC_EMIT_INT(gCustomChar[playerid][ccPage]),
        CC_EMIT_INT(gCustomChar[playerid][ccSkin]),
        CC_EMIT_INT(gCustomChar[playerid][ccTone]),
        CC_EMIT_INT(gCustomChar[playerid][ccFace]),
        CC_EMIT_INT(gCustomChar[playerid][ccHairStyle]),
        CC_EMIT_INT(gCustomChar[playerid][ccHairColorIdx]),
        CC_EMIT_INT(gCustomChar[playerid][ccBoard] ? 1 : 0),
        CC_EMIT_INT(gCustomChar[playerid][ccCamFace] ? 1 : 0),
        CC_EMIT_INT(AccountData[playerid][pGender]),
        CC_EMIT_INT(uiMode)
    );

    if(gCustomChar[playerid][ccPage] == CUSTOMCHAR_PAGE_BARBER)
    {
        new hairColor = gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_HAIR];
        if(hairColor < 1 || hairColor > 9) hairColor = gCustomChar[playerid][ccHairColorIdx];
        if(hairColor < 1 || hairColor > 9) hairColor = 1;
        CEF_EmitEvent(playerid, CUSTOMCHAR_CEF_BROWSER, "customchar:barberState",
            CC_EMIT_INT(gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_HAIR]),
            CC_EMIT_INT(hairColor),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_EYEBROW]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_BEARD]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_MAKEUP])
        );
    }
    else if(gCustomChar[playerid][ccPage] == CUSTOMCHAR_PAGE_TATTOO)
    {
        CEF_EmitEvent(playerid, CUSTOMCHAR_CEF_BROWSER, "customchar:tattooState",
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_ARM_L]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_ARM_R]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_LEG_L]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_LEG_R]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_TORSO_FRONT]),
            CC_EMIT_INT(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_TORSO_BACK])
        );
    }
    return 1;
}

stock CustomChar_EmitShopTotal(playerid)
{
    if(!CustomCharBrowser[playerid] || !CustomCharReady[playerid] || !gCustomChar[playerid][ccShopMode])
        return 0;

    CEF_EmitEvent(playerid, CUSTOMCHAR_CEF_BROWSER, "customchar:shopTotal",
        CC_EMIT_INT(CustomChar_CalcShopTotal(playerid))
    );
    return 1;
}

public OnCustomCharReady(playerid, browserid)
{
    if(browserid != CUSTOMCHAR_CEF_BROWSER || !IsPlayerConnected(playerid)) return 0;
    CustomCharReady[playerid] = true;
    printf("[custom_char] pid=%d browser ready (inStudio=%d, reg=%d, gender=%d, skin=%d).",
        playerid,
        gCustomChar[playerid][ccInStudio] ? 1 : 0,
        gCustomChar[playerid][ccInRegCreator] ? 1 : 0,
        AccountData[playerid][pGender],
        gCustomChar[playerid][ccSkin]
    );
    if(gCustomChar[playerid][ccInStudio])
    {
        CEF_SetBrowserVisible(playerid, CUSTOMCHAR_CEF_BROWSER, true);
        CEF_FocusBrowser(playerid, CUSTOMCHAR_CEF_BROWSER, true);
        CustomChar_EmitInit(playerid);
        if(gCustomChar[playerid][ccShopMode])
            CustomChar_EmitShopTotal(playerid);
    }
    return 1;
}

public OnCustomCharGender(playerid, browserid, skinId)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(!CustomChar_RateOk(playerid, CC_RL_NAV, CC_RL_NAV_MS)) return 0;
    if(gCustomChar[playerid][ccShopMode]) return 0;
    if(!CustomChar_IsGenderAllowed(playerid, skinId))
    {
        printf("[custom_char] pid=%d rejected gender skin=%d (pGender=%d, page=%d, reg=%d).",
            playerid, skinId, AccountData[playerid][pGender], gCustomChar[playerid][ccPage], gCustomChar[playerid][ccInRegCreator] ? 1 : 0);
        if(CustomChar_IsPoliceSkin(skinId))
            ShowTDN(playerid, NOTIFICATION_ERROR, "Skin polisi khusus anggota kepolisian (LSPD).");
        else
            ShowTDN(playerid, NOTIFICATION_ERROR, "Gender tampilan tidak sesuai dengan jenis kelamin karakter Anda.");
        CustomChar_EmitInit(playerid);
        return 0;
    }
    CustomChar_SetGender(playerid, skinId);
    CustomChar_EmitInit(playerid);
    return 1;
}

public OnCustomCharTone(playerid, browserid, tone)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    #if CUSTOMCHAR_DEBUG_LOG
    printf("[custom_char] pid=%d tone=%d (skin=%d).", playerid, tone, gCustomChar[playerid][ccSkin]);
    #endif
    return CustomChar_SetTone(playerid, tone);
}

public OnCustomCharPart(playerid, browserid, partId, style, tex, colorIdx)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    #if CUSTOMCHAR_DEBUG_LOG
    printf("[custom_char] pid=%d part=%d style=%d tex=%d colorIdx=%d (skin=%d).", playerid, partId, style, tex, colorIdx, gCustomChar[playerid][ccSkin]);
    #endif
    new ret = CustomChar_ApplyPart(playerid, partId, style, tex, colorIdx);
    if(gCustomChar[playerid][ccShopMode])
        CustomChar_EmitShopTotal(playerid);
    return ret;
}

public OnCustomCharCamera(playerid, browserid, camMode)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(gCustomChar[playerid][ccShopMode])
    {
        new maxCam = 3;
        if(gCustomChar[playerid][ccInPlaceMode] == CUSTOMCHAR_INPLACE_BARBER) maxCam = 4;
        else if(gCustomChar[playerid][ccInPlaceMode] == CUSTOMCHAR_INPLACE_TATTOO) maxCam = 8;
        gCustomChar[playerid][ccShopCamMode] = (camMode >= 0 && camMode <= maxCam) ? camMode : 0;
        return CustomChar_UpdateShopCamera(playerid);
    }
    gCustomChar[playerid][ccCamFace] = (camMode != 0);
    return CustomChar_UpdateCamera(playerid);
}

public OnCustomCharRotate(playerid, browserid, deltaDeg)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(deltaDeg < -360 || deltaDeg > 360) return 0;
    new Float:angle;
    GetPlayerFacingAngle(playerid, angle);
    SetPlayerFacingAngle(playerid, angle + float(deltaDeg));
    return 1;
}

public OnCustomCharBoard(playerid, browserid, enable)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(gCustomChar[playerid][ccShopMode]) return 0;
    return CustomChar_SetBoard(playerid, enable != 0);
}

public OnCustomCharSwitchPage(playerid, browserid, pageId)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(!CustomChar_RateOk(playerid, CC_RL_NAV, CC_RL_NAV_MS)) return 0;
    if(gCustomChar[playerid][ccInRegCreator] || gCustomChar[playerid][ccShopMode]) return 0;
    return CustomChar_Open(playerid, pageId);
}

public OnCustomCharConfirm(playerid, browserid)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(!CustomChar_RateOk(playerid, CC_RL_SAVE, CC_RL_SAVE_MS)) return 0;
    if(gCustomChar[playerid][ccInRegCreator])
        return CustomChar_FinishRegistration(playerid);
    if(gCustomChar[playerid][ccShopMode])
    {
        printf("[custom_char] confirm pid=%d inPlace=%d elapsed=%dms",
            playerid, gCustomChar[playerid][ccInPlaceMode], GetTickCount() - gCustomChar[playerid][ccShopOpenTick]);
        return CustomChar_CloseShopInPlace(playerid, true);
    }

    CustomChar_Save(playerid);
    CustomChar_Close(playerid, true);
    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Tampilan karakter berhasil disimpan.");
    return 1;
}

public OnCustomCharCancel(playerid, browserid)
{
    if(!CustomChar_ValidRequest(playerid, browserid)) return 0;
    if(gCustomChar[playerid][ccInRegCreator]) return 0;
    if(gCustomChar[playerid][ccShopMode])
        return CustomChar_CloseShopInPlace(playerid, false);
    CustomChar_Close(playerid, false);
    return 1;
}
