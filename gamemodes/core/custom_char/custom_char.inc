#if defined _CUSTOM_CHAR_INC
    #endinput
#endif
#define _CUSTOM_CHAR_INC

#include <YSI_Coding/y_hooks>
#include "core/cef/cef_api"

#if !defined CUSTOMCHAR_PROTO_ADMIN_ONLY
    #define CUSTOMCHAR_PROTO_ADMIN_ONLY     0
#endif

#if !defined CUSTOMCHAR_ASSET_URL
    // Ganti YOUR_SERVER_IP dengan IP/domain server Anda. Port 7877 = tools/asset-server.
    #define CUSTOMCHAR_ASSET_URL            "http://YOUR_SERVER_IP:7877/"
#endif

#if !defined CUSTOMCHAR_DEBUG_LOG
    #define CUSTOMCHAR_DEBUG_LOG            0
#endif

// Batas nilai style/tex dari client: kolom cop_* adalah tinyint unsigned, part lain smallint unsigned (database/migrations/custompedmodular.sql).
// Nilai di luar batas membuat INSERT part gagal dan menghilangkan seluruh penyimpanan karakter.
#define CUSTOMCHAR_PART_VALUE_MAX           65535
#define CUSTOMCHAR_COP_VALUE_MAX            255

#define CUSTOMCHAR_INTERIOR_X               1481.0
#define CUSTOMCHAR_INTERIOR_Y               -1770.0
#define CUSTOMCHAR_INTERIOR_Z               800.0
#define CUSTOMCHAR_FLOOR_OFF_X              0.5001
#define CUSTOMCHAR_FLOOR_OFF_Y              0.7104
#define CUSTOMCHAR_FLOOR_OFF_Z              1.0000
#define CUSTOMCHAR_FLOOR_ANGLE              181.0359
#define CUSTOMCHAR_VW_BASE                  5000

// Koordinat studio REGISTRASI (player + kamera). VW tetap CUSTOMCHAR_VW_BASE + playerid agar tiap pemain terpisah.
#define CUSTOMCHAR_REG_INTERIOR             1
#define CUSTOMCHAR_REG_X                    209.9897
#define CUSTOMCHAR_REG_Y                    -33.5552
#define CUSTOMCHAR_REG_Z                    1001.9297
#define CUSTOMCHAR_REG_ANGLE                138.9764
#define CUSTOMCHAR_REG_CAM_X                208.2847
#define CUSTOMCHAR_REG_CAM_Y                -35.4302
#define CUSTOMCHAR_REG_CAM_Z                1001.9297
#define CUSTOMCHAR_REG_LOOK_Z_OFF           0.6

#define CUSTOMCHAR_BOARD_MODEL              1937
#define CUSTOMCHAR_BOARD_SLOT               9
#define CUSTOMCHAR_BOARD_IFP                "customc.ifp"
#define CUSTOMCHAR_BOARD_ANIM               "holding_plate"

#define CUSTOMCHAR_PAGE_CREATOR             0
#define CUSTOMCHAR_PAGE_SHOP                1
#define CUSTOMCHAR_PAGE_BARBER              2
#define CUSTOMCHAR_PAGE_TATTOO              3
#define CUSTOMCHAR_PAGE_POLICE              4
#define CUSTOMCHAR_PAGE_COUNT               5

#define CUSTOMCHAR_INPLACE_NONE             0
#define CUSTOMCHAR_INPLACE_SHOP             1
#define CUSTOMCHAR_INPLACE_BARBER           2
#define CUSTOMCHAR_INPLACE_TATTOO           3

#define CUSTOMCHAR_PART_COP_SHIRT           100
#define CUSTOMCHAR_PART_COP_PANTS           101
#define CUSTOMCHAR_PART_COP_BOOT            102
#define CUSTOMCHAR_PART_COP_HAT             103
#define CUSTOMCHAR_PART_COP_VEST            104
#define CUSTOMCHAR_PART_COP_BELT            105
#define CUSTOMCHAR_PART_COP_CORPS           106

#define CUSTOMCHAR_HAIR_COLOR_COUNT         10

static const gCustomCharHairColors[CUSTOMCHAR_HAIR_COLOR_COUNT] =
{
    0xFFFFFFFF,
    0x271C16FF,
    0x3B2D21FF,
    0x593A28FF,
    0x655641FF,
    0x131313FF,
    0x203933FF,
    0x580004FF,
    0x700055FF,
    0xB3B3B3FF
};

enum E_CUSTOMCHAR_STATE
{
    bool:ccInStudio,
    bool:ccInRegCreator,
    bool:ccShopMode,
    bool:ccEnteringReg,
    bool:ccDataLoaded,
    bool:ccHasSavedCustom,
    bool:ccHasSessionSkin,
    bool:ccBoard,
    bool:ccCamFace,
    ccShopCamMode,
    ccInPlaceMode,
    ccShopOpenTick,
    ccPage,
    ccSkin,
    ccTone,
    ccFace,
    ccHairStyle,
    ccHairColorIdx,
    ccPartStyle[_:SXCHAR_PART_COUNT],
    ccPartTex[_:SXCHAR_PART_COUNT],
    ccPartColor[_:SXCHAR_PART_COUNT],
    ccCopShirtStyle,
    ccCopShirtTex,
    ccCopPantsStyle,
    ccCopPantsTex,
    ccCopBoot,
    ccCopHatStyle,
    ccCopHatTex,
    ccCopVestStyle,
    ccCopVestTex,
    ccCopBelt,
    ccCopCorps,
    ccSavedSkin,
    ccSavedVW,
    ccSavedInterior,
    Float:ccSavedX,
    Float:ccSavedY,
    Float:ccSavedZ,
    Float:ccSavedA,
    Float:ccAnchorX,
    Float:ccAnchorY,
    Float:ccAnchorZ,
    Float:ccAnchorA
};

enum E_CUSTOMCHAR_SHOP_BACKUP
{
    bool:bkHadCustom,
    bkSkin,
    bkTone,
    bkFace,
    bkHairStyle,
    bkHairColorIdx,
    bkStyle[_:SXCHAR_PART_COUNT],
    bkTex[_:SXCHAR_PART_COUNT],
    bkColor[_:SXCHAR_PART_COUNT],
    Float:bkAngle
};

new gCustomChar[MAX_PLAYERS][E_CUSTOMCHAR_STATE];
new gCustomCharShopBackup[MAX_PLAYERS][E_CUSTOMCHAR_SHOP_BACKUP];
new gCustomCharSession[MAX_PLAYERS];

new bool:CustomCharCefOk[MAX_PLAYERS];
new bool:CustomCharBrowser[MAX_PLAYERS];
new bool:CustomCharReady[MAX_PLAYERS];
new bool:CustomCharReapplyPending[MAX_PLAYERS];
new bool:CustomCharCarrierFailed[MAX_PLAYERS];

forward CustomChar_CamSync(playerid, session);
forward CustomChar_DeferredReapply(playerid, session);
forward CustomChar_InitCef();
forward CustomChar_ShowBrowser(playerid, pageId);
forward CustomChar_HideBrowser(playerid);
forward CustomChar_EmitInit(playerid);
forward CustomChar_CreateTables();
forward CustomChar_LoadPlayer(playerid);
forward OnCustomCharHeaderLoaded(playerid, race_check);
forward OnCustomCharPartsLoaded(playerid, race_check);
forward CustomChar_OpenForRegistration(playerid);
forward CustomChar_HandleRegSpawn(playerid);
forward CustomChar_OnPlayerSpawn(playerid);
forward bool:CustomChar_IsRegStudio(playerid);
forward bool:CustomChar_CanOpenShop(playerid);
forward bool:CustomChar_IsShopOpen(playerid);
forward CustomChar_OpenShopInPlace(playerid);
forward CustomChar_OpenBarberInPlace(playerid);
forward CustomChar_OpenTattooInPlace(playerid);
forward CustomChar_CloseShopInPlace(playerid, bool:purchase);

public bool:CustomChar_IsRegStudio(playerid)
{
    return (0 <= playerid < MAX_PLAYERS) && gCustomChar[playerid][ccInRegCreator];
}

public bool:CustomChar_IsShopOpen(playerid)
{
    return (0 <= playerid < MAX_PLAYERS) && gCustomChar[playerid][ccShopMode];
}

public bool:CustomChar_CanOpenShop(playerid)
{
    return (0 <= playerid < MAX_PLAYERS) && IsPlayerConnected(playerid) && SX_IsActive(playerid) && CustomCharCefOk[playerid];
}

stock bool:CustomChar_IsOpen(playerid)
{
    return (0 <= playerid < MAX_PLAYERS) && gCustomChar[playerid][ccInStudio];
}

stock bool:CustomChar_IsFemaleSkin(skin)
{
    return (skin == SXCHAR_SKIN_FEMALE || skin == SXCHAR_SKIN_FEMALE_POLICE);
}

stock bool:CustomChar_IsPoliceSkin(skin)
{
    return (skin == SXCHAR_SKIN_MALE_POLICE || skin == SXCHAR_SKIN_FEMALE_POLICE);
}

stock CustomChar_GetHairColor(colorIdx)
{
    if(colorIdx < 0 || colorIdx >= CUSTOMCHAR_HAIR_COLOR_COUNT)
        return 0xFFFFFFFF;
    return gCustomCharHairColors[colorIdx];
}

stock CustomChar_TeleportSafe(playerid, Float:x, Float:y, Float:z, Float:a, vw, interior)
{
    Anticheat[playerid][acImmunity] = gettime() + 10;
    Anticheat[playerid][acAirbreakTime] = gettime() + 10;
    Anticheat[playerid][acPos][0] = x;
    Anticheat[playerid][acPos][1] = y;
    Anticheat[playerid][acPos][2] = z;
    SetPlayerVirtualWorld(playerid, vw);
    SetPlayerInterior(playerid, interior);
    SetPlayerPos(playerid, x, y, z);
    SetPlayerFacingAngle(playerid, a);
    return 1;
}

stock bool:CustomChar_IsPoliceAuthorized(playerid)
{
    return (0 <= playerid < MAX_PLAYERS) && (AccountData[playerid][pFaction] == FACTION_LSPD);
}

stock CustomChar_ResetPoliceData(playerid)
{
    gCustomChar[playerid][ccCopShirtStyle] = 0;
    gCustomChar[playerid][ccCopShirtTex] = 1;
    gCustomChar[playerid][ccCopPantsStyle] = 0;
    gCustomChar[playerid][ccCopPantsTex] = 1;
    gCustomChar[playerid][ccCopBoot] = 0;
    gCustomChar[playerid][ccCopHatStyle] = 0;
    gCustomChar[playerid][ccCopHatTex] = 1;
    gCustomChar[playerid][ccCopVestStyle] = 0;
    gCustomChar[playerid][ccCopVestTex] = 1;
    gCustomChar[playerid][ccCopBelt] = 0;
    gCustomChar[playerid][ccCopCorps] = 0;
    return 1;
}

stock bool:CustomChar_IsGenderAllowed(playerid, skin)
{
    if(CustomChar_IsPoliceSkin(skin))
    {
        if(gCustomChar[playerid][ccInRegCreator] || gCustomChar[playerid][ccPage] != CUSTOMCHAR_PAGE_POLICE)
            return false;
        if(!CustomChar_IsPoliceAuthorized(playerid))
            return false;
    }

    new gender = AccountData[playerid][pGender];
    if(gender == 1 && CustomChar_IsFemaleSkin(skin)) return false;
    if(gender == 2 && !CustomChar_IsFemaleSkin(skin)) return false;
    return true;
}

stock CustomChar_ResetParts(playerid)
{
    for(new i = 0; i < _:SXCHAR_PART_COUNT; i++)
    {
        gCustomChar[playerid][ccPartStyle][i] = 0;
        gCustomChar[playerid][ccPartTex][i] = 0;
        gCustomChar[playerid][ccPartColor][i] = 0xFFFFFFFF;
    }
    return 1;
}

stock CustomChar_ResetData(playerid, skin = SXCHAR_SKIN_MALE)
{
    gCustomChar[playerid][ccSkin] = SXChar_IsCustomSkin(skin) ? skin : SXCHAR_SKIN_MALE;
    gCustomChar[playerid][ccTone] = 1;
    gCustomChar[playerid][ccFace] = 1;
    gCustomChar[playerid][ccHairStyle] = 0;
    gCustomChar[playerid][ccHairColorIdx] = 0;

    CustomChar_ResetParts(playerid);
    gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_FACE] = 1;
    gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_FACE] = 1;
    if(!CustomChar_IsFemaleSkin(gCustomChar[playerid][ccSkin]))
    {
        gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_UNDERWEAR] = 1;
        gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_UNDERWEAR] = 1;
    }
    else
    {
        gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_SHIRT] = 1;
        gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHIRT] = 1;
        gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_PANTS] = 1;
        gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_PANTS] = 1;
    }

    new bool:isCop = CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]);
    gCustomChar[playerid][ccCopShirtStyle] = isCop ? 1 : 0;
    gCustomChar[playerid][ccCopShirtTex] = 1;
    gCustomChar[playerid][ccCopPantsStyle] = isCop ? 1 : 0;
    gCustomChar[playerid][ccCopPantsTex] = 1;
    gCustomChar[playerid][ccCopBoot] = isCop ? 1 : 0;
    gCustomChar[playerid][ccCopHatStyle] = 0;
    gCustomChar[playerid][ccCopHatTex] = 1;
    gCustomChar[playerid][ccCopVestStyle] = 0;
    gCustomChar[playerid][ccCopVestTex] = 1;
    gCustomChar[playerid][ccCopBelt] = (gCustomChar[playerid][ccSkin] == SXCHAR_SKIN_MALE_POLICE) ? 1 : 0;
    gCustomChar[playerid][ccCopCorps] = 0;
    return 1;
}

stock CustomChar_ResetRuntime(playerid)
{
    gCustomChar[playerid][ccInStudio] = false;
    gCustomChar[playerid][ccInRegCreator] = false;
    gCustomChar[playerid][ccShopMode] = false;
    gCustomChar[playerid][ccEnteringReg] = false;
    gCustomChar[playerid][ccDataLoaded] = false;
    gCustomChar[playerid][ccHasSavedCustom] = false;
    gCustomChar[playerid][ccHasSessionSkin] = false;
    gCustomChar[playerid][ccBoard] = false;
    gCustomChar[playerid][ccCamFace] = false;
    gCustomChar[playerid][ccShopCamMode] = 0;
    gCustomChar[playerid][ccInPlaceMode] = CUSTOMCHAR_INPLACE_NONE;
    gCustomChar[playerid][ccShopOpenTick] = 0;
    gCustomChar[playerid][ccPage] = CUSTOMCHAR_PAGE_CREATOR;
    gCustomChar[playerid][ccSavedSkin] = 0;
    gCustomChar[playerid][ccSavedVW] = 0;
    gCustomChar[playerid][ccSavedInterior] = 0;
    gCustomChar[playerid][ccSavedX] = 0.0;
    gCustomChar[playerid][ccSavedY] = 0.0;
    gCustomChar[playerid][ccSavedZ] = 0.0;
    gCustomChar[playerid][ccSavedA] = 0.0;
    CustomChar_ResetData(playerid, SXCHAR_SKIN_MALE);
    return 1;
}

static stock CustomChar_ApplyTattooLayers(playerid)
{
    new skin = gCustomChar[playerid][ccSkin];
    if(!SXChar_IsCustomSkin(skin) || CustomChar_IsPoliceSkin(skin))
        return 0;

    new bool:fem = CustomChar_IsFemaleSkin(skin);
    new bool:previewTattoo = (gCustomChar[playerid][ccInPlaceMode] == CUSTOMCHAR_INPLACE_TATTOO);
    new shirtStyle = 0;
    if(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHIRT] > 0)
        shirtStyle = gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_SHIRT];
    new maxLegSeg = fem ? 6 : 5;
    new mat[36], path[96];

    SX_BeginPlayerPedBatch(playerid);

    new legLTex = gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_LEG_L];
    new legLStyle = gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_TATTOO_LEG_L];
    for(new i = 1; i <= maxLegSeg; i++)
    {
        format(mat, sizeof mat, "horizon_tatto_leg_l_%d", i);
        if(legLStyle > 0 && legLTex > 0)
        {
            format(path, sizeof path, "7/tattoo/legs_top/%d%s", legLTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_TATTOO_LEG_L]);
        }
        else
            SX_ResetPlayerPedTexture(playerid, mat);
    }

    new legRTex = gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_LEG_R];
    new legRStyle = gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_TATTOO_LEG_R];
    for(new i = 1; i <= maxLegSeg; i++)
    {
        format(mat, sizeof mat, "horizon_tatto_leg_r_%d", i);
        if(legRStyle > 0 && legRTex > 0)
        {
            format(path, sizeof path, "7/tattoo/legs_top/%d%s", legRTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_TATTOO_LEG_R]);
        }
        else
            SX_ResetPlayerPedTexture(playerid, mat);
    }

    new frontTex = gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_TORSO_FRONT];
    new frontStyle = gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_TATTOO_TORSO_FRONT];
    new frontColor = gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_TATTOO_TORSO_FRONT];
    new backTex = gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_TATTOO_TORSO_BACK];
    new backStyle = gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_TATTOO_TORSO_BACK];
    new backColor = gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_TATTOO_TORSO_BACK];

    if(fem)
    {
        if(frontStyle > 0 && frontTex > 0)
        {
            format(path, sizeof path, "9/tattoo/torso_chest/%d%s", frontTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_front", path, frontColor);
            for(new i = 1; i <= 3; i++)
            {
                format(mat, sizeof mat, "horizon_tatto_torso_front%d", i);
                SX_SetPlayerPedTexture(playerid, mat, path, frontColor);
            }
        }
        else
        {
            SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_front");
            for(new i = 1; i <= 3; i++)
            {
                format(mat, sizeof mat, "horizon_tatto_torso_front%d", i);
                SX_ResetPlayerPedTexture(playerid, mat);
            }
        }

        if(backStyle > 0 && backTex > 0)
        {
            format(path, sizeof path, "9/tattoo/torso_back_bottom/%d%s", backTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_back", path, backColor);
            for(new i = 1; i <= 2; i++)
            {
                format(mat, sizeof mat, "horizon_tatto_torso_back%d", i);
                SX_SetPlayerPedTexture(playerid, mat, path, backColor);
            }
        }
        else
        {
            SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_back");
            for(new i = 1; i <= 2; i++)
            {
                format(mat, sizeof mat, "horizon_tatto_torso_back%d", i);
                SX_ResetPlayerPedTexture(playerid, mat);
            }
        }
    }
    else
    {
        new bool:allowMaleTorso = previewTattoo || (shirtStyle != 1 && shirtStyle != 4);
        if(frontStyle > 0 && frontTex > 0 && allowMaleTorso)
        {
            format(path, sizeof path, "7/tattoo/torso_chest/%d%s", frontTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_front", path, frontColor);
        }
        else
            SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_front");

        if(backStyle > 0 && backTex > 0 && allowMaleTorso)
        {
            format(path, sizeof path, "7/tattoo/torso_back/%d%s", backTex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_back", path, backColor);
        }
        else
            SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_back");
    }

    SX_CommitPlayerPedBatch(playerid, false);
    return 1;
}

stock CustomChar_ApplyBatch(playerid)
{
    if(!IsPlayerConnected(playerid) || !SX_IsActive(playerid))
        return 0;

    new skin = gCustomChar[playerid][ccSkin];
    if(!SXChar_IsCustomSkin(skin)) return 0;

    new renderStyle[_:SXCHAR_PART_COUNT];
    new renderTex[_:SXCHAR_PART_COUNT];
    new renderColor[_:SXCHAR_PART_COUNT];
    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        renderStyle[p] = gCustomChar[playerid][ccPartStyle][p];
        renderTex[p] = gCustomChar[playerid][ccPartTex][p];
        renderColor[p] = gCustomChar[playerid][ccPartColor][p];
    }

    // Visual-only preview stripping keeps saved clothes/hat untouched in gCustomChar and MySQL.
    if(gCustomChar[playerid][ccInPlaceMode] == CUSTOMCHAR_INPLACE_BARBER)
    {
        renderStyle[_:SXCHAR_PART_HAT] = 0;
        renderTex[_:SXCHAR_PART_HAT] = 0;
        renderStyle[_:SXCHAR_PART_MASK] = 0;
        renderTex[_:SXCHAR_PART_MASK] = 0;
    }
    else if(gCustomChar[playerid][ccInPlaceMode] == CUSTOMCHAR_INPLACE_TATTOO)
    {
        new bool:fem = CustomChar_IsFemaleSkin(skin);
        renderStyle[_:SXCHAR_PART_VEST] = 0;
        renderTex[_:SXCHAR_PART_VEST] = 0;
        renderStyle[_:SXCHAR_PART_BACKPACK] = 0;
        renderTex[_:SXCHAR_PART_BACKPACK] = 0;
        renderStyle[_:SXCHAR_PART_WATCH] = 0;
        renderTex[_:SXCHAR_PART_WATCH] = 0;
        renderStyle[_:SXCHAR_PART_NECKLACE] = 0;
        renderTex[_:SXCHAR_PART_NECKLACE] = 0;
        if(fem)
        {
            renderStyle[_:SXCHAR_PART_SHIRT] = 1;
            renderTex[_:SXCHAR_PART_SHIRT] = 1;
            renderStyle[_:SXCHAR_PART_PANTS] = 1;
            renderTex[_:SXCHAR_PART_PANTS] = 1;
        }
        else
        {
            renderStyle[_:SXCHAR_PART_SHIRT] = 0;
            renderTex[_:SXCHAR_PART_SHIRT] = 0;
            renderStyle[_:SXCHAR_PART_PANTS] = 0;
            renderTex[_:SXCHAR_PART_PANTS] = 0;
            renderStyle[_:SXCHAR_PART_UNDERWEAR] = 1;
            renderTex[_:SXCHAR_PART_UNDERWEAR] = 1;
        }
    }

    SXChar_LoadState(
        playerid,
        skin,
        gCustomChar[playerid][ccTone],
        renderStyle,
        renderTex,
        renderColor,
        true
    );
    if(CustomChar_IsPoliceSkin(skin))
        CustomChar_ApplyPoliceUniform(playerid);
    else
    {
        if(!CustomChar_IsFemaleSkin(skin) && renderTex[_:SXCHAR_PART_PANTS] > 0)
        {
            SX_BeginPlayerPedBatch(playerid);
            SX_ResetPlayerPedTexture(playerid, "horizon_m_underwear");
            SX_CommitPlayerPedBatch(playerid, false);
        }
        CustomChar_ApplyTattooLayers(playerid);
    }
    return 1;
}

// Setelah pembelian di studio (barber/tato): hapus dulu override tekstur plugin (pmclr) dari sesi preview
// (celana/atasan yang di-strip), lalu terapkan ulang state penuh. Ini mendekati jalur login ulang, yang
// membangun ped dari nol. SetPlayerSkin di dalam SXChar_Apply tetap dipanggil oleh ApplyBatch.
static stock CustomChar_ResyncPedAfterPurchase(playerid)
{
    if(!IsPlayerConnected(playerid) || !SX_IsActive(playerid))
        return 0;

    new skin = gCustomChar[playerid][ccSkin];
    if(!SXChar_IsCustomSkin(skin))
        return 0;

    SXChar_Clear(playerid);
    return CustomChar_ApplyBatch(playerid);
}

stock CustomChar_ApplySaved(playerid)
{
    if(!IsPlayerConnected(playerid) || gCustomChar[playerid][ccInStudio])
        return 0;
    if(!gCustomChar[playerid][ccDataLoaded] || !gCustomChar[playerid][ccHasSavedCustom])
        return 0;
    if(!SX_IsActive(playerid))
        return 0;

    AccountData[playerid][pSkin] = gCustomChar[playerid][ccSkin];
    return CustomChar_ApplyBatch(playerid);
}

public CustomChar_CreateTables()
{
    mysql_pquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `player_custom_char` (\
        `pID` int(11) NOT NULL, \
        `skin` smallint(5) unsigned NOT NULL DEFAULT 7, \
        `tone` tinyint(3) unsigned NOT NULL DEFAULT 1, \
        `hair_color_idx` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_shirt_style` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_shirt_tex` tinyint(3) unsigned NOT NULL DEFAULT 1, \
        `cop_pants_style` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_pants_tex` tinyint(3) unsigned NOT NULL DEFAULT 1, \
        `cop_boot` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_hat_style` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_hat_tex` tinyint(3) unsigned NOT NULL DEFAULT 1, \
        `cop_vest_style` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_vest_tex` tinyint(3) unsigned NOT NULL DEFAULT 1, \
        `cop_belt` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `cop_corps` tinyint(3) unsigned NOT NULL DEFAULT 0, \
        `updated_at` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(), \
        PRIMARY KEY (`pID`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4"
    );

    mysql_pquery(g_SQL,
        "CREATE TABLE IF NOT EXISTS `player_custom_char_parts` (\
        `pID` int(11) NOT NULL, \
        `part_id` tinyint(3) unsigned NOT NULL, \
        `style` smallint(5) unsigned NOT NULL DEFAULT 0, \
        `tex` smallint(5) unsigned NOT NULL DEFAULT 0, \
        `color` int(11) NOT NULL DEFAULT -1, \
        PRIMARY KEY (`pID`, `part_id`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4"
    );

    // Reload connected players on GMX restart so saved appearances stay synced.
    foreach(new i : Player)
    {
        if(AccountData[i][IsLoggedIn] && AccountData[i][pID] > 0)
            CustomChar_LoadPlayer(i);
    }
    return 1;
}

stock CustomChar_Save(playerid)
{
    if(!IsPlayerConnected(playerid) || AccountData[playerid][pID] <= 0)
        return 0;

    new pid = AccountData[playerid][pID];
    new skin = gCustomChar[playerid][ccSkin];
    if(!SXChar_IsCustomSkin(skin) || (CustomChar_IsPoliceSkin(skin) && (gCustomChar[playerid][ccInRegCreator] || !CustomChar_IsPoliceAuthorized(playerid))))
    {
        skin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;
        CustomChar_ResetPoliceData(playerid);
    }

    gCustomChar[playerid][ccSkin] = skin;
    AccountData[playerid][pSkin] = skin;

    new query[1280];
    mysql_format(g_SQL, query, sizeof query,
        "INSERT INTO `player_custom_char` (`pID`,`skin`,`tone`,`hair_color_idx`,`cop_shirt_style`,`cop_shirt_tex`,`cop_pants_style`,`cop_pants_tex`,`cop_boot`,`cop_hat_style`,`cop_hat_tex`,`cop_vest_style`,`cop_vest_tex`,`cop_belt`,`cop_corps`) \
        VALUES (%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d) \
        ON DUPLICATE KEY UPDATE `skin`=VALUES(`skin`),`tone`=VALUES(`tone`),`hair_color_idx`=VALUES(`hair_color_idx`),\
        `cop_shirt_style`=VALUES(`cop_shirt_style`),`cop_shirt_tex`=VALUES(`cop_shirt_tex`),`cop_pants_style`=VALUES(`cop_pants_style`),`cop_pants_tex`=VALUES(`cop_pants_tex`),\
        `cop_boot`=VALUES(`cop_boot`),`cop_hat_style`=VALUES(`cop_hat_style`),`cop_hat_tex`=VALUES(`cop_hat_tex`),\
        `cop_vest_style`=VALUES(`cop_vest_style`),`cop_vest_tex`=VALUES(`cop_vest_tex`),`cop_belt`=VALUES(`cop_belt`),`cop_corps`=VALUES(`cop_corps`)",
        pid, skin,
        gCustomChar[playerid][ccTone],
        gCustomChar[playerid][ccHairColorIdx],
        gCustomChar[playerid][ccCopShirtStyle],
        gCustomChar[playerid][ccCopShirtTex],
        gCustomChar[playerid][ccCopPantsStyle],
        gCustomChar[playerid][ccCopPantsTex],
        gCustomChar[playerid][ccCopBoot],
        gCustomChar[playerid][ccCopHatStyle],
        gCustomChar[playerid][ccCopHatTex],
        gCustomChar[playerid][ccCopVestStyle],
        gCustomChar[playerid][ccCopVestTex],
        gCustomChar[playerid][ccCopBelt],
        gCustomChar[playerid][ccCopCorps]
    );
    // Use mysql_tquery (single FIFO connection) so header upsert -> delete old parts -> insert new parts stay strictly ordered.
    mysql_tquery(g_SQL, query);

    mysql_format(g_SQL, query, sizeof query, "DELETE FROM `player_custom_char_parts` WHERE `pID`=%d", pid);
    mysql_tquery(g_SQL, query);

    new partCount = 0;
    new row[96];
    format(query, sizeof query, "INSERT INTO `player_custom_char_parts` (`pID`,`part_id`,`style`,`tex`,`color`) VALUES ");
    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        new style = gCustomChar[playerid][ccPartStyle][p];
        new tex = gCustomChar[playerid][ccPartTex][p];
        if(style <= 0 || tex <= 0) continue;

        format(row, sizeof row, "%s(%d,%d,%d,%d,%d)",
            (partCount > 0) ? (",") : (""),
            pid, p, style, tex, gCustomChar[playerid][ccPartColor][p]
        );
        strcat(query, row, sizeof query);
        partCount++;
    }
    if(partCount > 0)
        mysql_tquery(g_SQL, query);

    printf("[custom_char] saved pid=%d dbid=%d skin=%d tone=%d parts=%d.", playerid, pid, skin, gCustomChar[playerid][ccTone], partCount);

    mysql_format(g_SQL, query, sizeof query,
        "UPDATE `player_characters` SET `Char_Skin`=%d, `Char_Gender`=%d WHERE `pID`=%d",
        skin, AccountData[playerid][pGender], pid
    );
    mysql_tquery(g_SQL, query);

    gCustomChar[playerid][ccHasSavedCustom] = true;
    gCustomChar[playerid][ccDataLoaded] = true;
    return 1;
}

public CustomChar_LoadPlayer(playerid)
{
    if(!IsPlayerConnected(playerid) || AccountData[playerid][pID] <= 0)
        return 0;

    gCustomChar[playerid][ccDataLoaded] = false;
    gCustomChar[playerid][ccHasSavedCustom] = false;

    new query[160];
    mysql_format(g_SQL, query, sizeof query, "SELECT * FROM `player_custom_char` WHERE `pID`=%d LIMIT 1", AccountData[playerid][pID]);
    mysql_pquery(g_SQL, query, "OnCustomCharHeaderLoaded", "ii", playerid, g_MysqlRaceCheck[playerid]);
    return 1;
}

public OnCustomCharHeaderLoaded(playerid, race_check)
{
    if(!IsPlayerConnected(playerid) || race_check != g_MysqlRaceCheck[playerid])
        return 0;

    if(cache_num_rows() <= 0)
    {
        gCustomChar[playerid][ccDataLoaded] = true;
        gCustomChar[playerid][ccHasSavedCustom] = false;
        return 1;
    }

    new skin;
    cache_get_value_name_int(0, "skin", skin);
    if(!SXChar_IsCustomSkin(skin) || (CustomChar_IsPoliceSkin(skin) && !CustomChar_IsPoliceAuthorized(playerid)))
        skin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;

    gCustomChar[playerid][ccSkin] = skin;
    cache_get_value_name_int(0, "tone", gCustomChar[playerid][ccTone]);
    cache_get_value_name_int(0, "hair_color_idx", gCustomChar[playerid][ccHairColorIdx]);
    cache_get_value_name_int(0, "cop_shirt_style", gCustomChar[playerid][ccCopShirtStyle]);
    cache_get_value_name_int(0, "cop_shirt_tex", gCustomChar[playerid][ccCopShirtTex]);
    cache_get_value_name_int(0, "cop_pants_style", gCustomChar[playerid][ccCopPantsStyle]);
    cache_get_value_name_int(0, "cop_pants_tex", gCustomChar[playerid][ccCopPantsTex]);
    cache_get_value_name_int(0, "cop_boot", gCustomChar[playerid][ccCopBoot]);
    cache_get_value_name_int(0, "cop_hat_style", gCustomChar[playerid][ccCopHatStyle]);
    cache_get_value_name_int(0, "cop_hat_tex", gCustomChar[playerid][ccCopHatTex]);
    cache_get_value_name_int(0, "cop_vest_style", gCustomChar[playerid][ccCopVestStyle]);
    cache_get_value_name_int(0, "cop_vest_tex", gCustomChar[playerid][ccCopVestTex]);
    cache_get_value_name_int(0, "cop_belt", gCustomChar[playerid][ccCopBelt]);
    cache_get_value_name_int(0, "cop_corps", gCustomChar[playerid][ccCopCorps]);
    if(!CustomChar_IsPoliceSkin(skin))
        CustomChar_ResetPoliceData(playerid);

    if(gCustomChar[playerid][ccTone] < 1 || gCustomChar[playerid][ccTone] > 5)
        gCustomChar[playerid][ccTone] = 1;

    CustomChar_ResetParts(playerid);
    gCustomChar[playerid][ccFace] = 1;
    gCustomChar[playerid][ccHairStyle] = 0;
    gCustomChar[playerid][ccHasSavedCustom] = true;
    AccountData[playerid][pSkin] = skin;

    new query[160];
    mysql_format(g_SQL, query, sizeof query, "SELECT `part_id`,`style`,`tex`,`color` FROM `player_custom_char_parts` WHERE `pID`=%d", AccountData[playerid][pID]);
    mysql_pquery(g_SQL, query, "OnCustomCharPartsLoaded", "ii", playerid, race_check);
    return 1;
}

public OnCustomCharPartsLoaded(playerid, race_check)
{
    if(!IsPlayerConnected(playerid) || race_check != g_MysqlRaceCheck[playerid])
        return 0;

    new rows = cache_num_rows();
    for(new i = 0; i < rows; i++)
    {
        new partId, style, tex, color;
        cache_get_value_name_int(i, "part_id", partId);
        cache_get_value_name_int(i, "style", style);
        cache_get_value_name_int(i, "tex", tex);
        cache_get_value_name_int(i, "color", color);
        if(partId < 0 || partId >= _:SXCHAR_PART_COUNT) continue;

        gCustomChar[playerid][ccPartStyle][partId] = style;
        gCustomChar[playerid][ccPartTex][partId] = tex;
        gCustomChar[playerid][ccPartColor][partId] = color;
        if(partId == _:SXCHAR_PART_FACE && tex >= 1 && tex <= 25)
            gCustomChar[playerid][ccFace] = tex;
        else if(partId == _:SXCHAR_PART_HAIR)
        {
            gCustomChar[playerid][ccHairStyle] = style;
            // Hair uses 9 pre-colored textures (1..9.png); migrate legacy tint-only rows saved with tex=1.
            if(style > 0)
            {
                new hairTex = (tex >= 1 && tex <= 9) ? tex : 1;
                if(tex == 1 && gCustomChar[playerid][ccHairColorIdx] >= 1 && gCustomChar[playerid][ccHairColorIdx] <= 9 && color != 0xFFFFFFFF)
                    hairTex = gCustomChar[playerid][ccHairColorIdx];
                gCustomChar[playerid][ccPartTex][partId] = hairTex;
                gCustomChar[playerid][ccPartColor][partId] = 0xFFFFFFFF;
                gCustomChar[playerid][ccHairColorIdx] = hairTex;
            }
        }
    }

    // Ensure required base parts are present so partial/legacy rows never render a headless or missing-pelvis ped.
    if(gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_FACE] <= 0 || gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_FACE] <= 0)
    {
        new fallbackFace = ((gCustomChar[playerid][ccTone] - 1) * 5) + 1;
        gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_FACE] = 1;
        gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_FACE] = fallbackFace;
        gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_FACE] = 0xFFFFFFFF;
        gCustomChar[playerid][ccFace] = fallbackFace;
    }
    if(!CustomChar_IsFemaleSkin(gCustomChar[playerid][ccSkin]))
    {
        if(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_PANTS] <= 0 && gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_UNDERWEAR] <= 0)
        {
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_UNDERWEAR] = 1;
            gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_UNDERWEAR] = 1;
            gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_UNDERWEAR] = 0xFFFFFFFF;
        }
    }
    else
    {
        if(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHIRT] <= 0)
        {
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_SHIRT] = 1;
            gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHIRT] = 1;
            gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_SHIRT] = 0xFFFFFFFF;
        }
        if(gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_PANTS] <= 0)
        {
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_PANTS] = 1;
            gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_PANTS] = 1;
            gCustomChar[playerid][ccPartColor][_:SXCHAR_PART_PANTS] = 0xFFFFFFFF;
        }
    }

    printf("[custom_char] loaded pid=%d dbid=%d skin=%d tone=%d parts=%d.", playerid, AccountData[playerid][pID], gCustomChar[playerid][ccSkin], gCustomChar[playerid][ccTone], rows);

    gCustomChar[playerid][ccDataLoaded] = true;
    CustomChar_ApplySaved(playerid);
    return 1;
}

stock CustomChar_SetBoard(playerid, bool:enable)
{
    gCustomChar[playerid][ccBoard] = enable;
    if(enable)
    {
        SetPlayerAttachedObject(playerid, CUSTOMCHAR_BOARD_SLOT, CUSTOMCHAR_BOARD_MODEL, 6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
        if(SX_IsActive(playerid))
            SX_PlayAnimForAll(playerid, CUSTOMCHAR_BOARD_IFP, CUSTOMCHAR_BOARD_ANIM, true);
    }
    else
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, CUSTOMCHAR_BOARD_SLOT))
            RemovePlayerAttachedObject(playerid, CUSTOMCHAR_BOARD_SLOT);
        if(SX_IsActive(playerid))
            SX_StopAnimForAll(playerid);
    }
    return 1;
}

stock CustomChar_UpdateCamera(playerid)
{
    if(!gCustomChar[playerid][ccInStudio]) return 0;

    // Studio registrasi: kamera tetap di koordinat khusus dan selalu menghadap ke pemain (gaya clothes shop FiveM).
    if(gCustomChar[playerid][ccInRegCreator])
    {
        SetPlayerCameraPos(playerid, CUSTOMCHAR_REG_CAM_X, CUSTOMCHAR_REG_CAM_Y, CUSTOMCHAR_REG_CAM_Z);
        SetPlayerCameraLookAt(playerid,
            gCustomChar[playerid][ccAnchorX],
            gCustomChar[playerid][ccAnchorY],
            gCustomChar[playerid][ccAnchorZ] + CUSTOMCHAR_REG_LOOK_Z_OFF);
        return 1;
    }

    new Float:x = gCustomChar[playerid][ccAnchorX];
    new Float:y = gCustomChar[playerid][ccAnchorY];
    new Float:z = gCustomChar[playerid][ccAnchorZ];
    new Float:a = gCustomChar[playerid][ccAnchorA];
    new Float:dist = gCustomChar[playerid][ccCamFace] ? 1.15 : 2.65;
    new Float:camZ = gCustomChar[playerid][ccCamFace] ? (z + 0.68) : (z + 0.15);
    new Float:lookZ = gCustomChar[playerid][ccCamFace] ? (z + 0.64) : z;

    new Float:fwdX = -floatsin(a, degrees);
    new Float:fwdY = floatcos(a, degrees);

    SetPlayerCameraPos(playerid, x + fwdX * dist, y + fwdY * dist, camZ);
    SetPlayerCameraLookAt(playerid, x, y, lookZ);
    return 1;
}

public CustomChar_CamSync(playerid, session)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    if(!IsPlayerConnected(playerid) || !gCustomChar[playerid][ccInStudio]) return 0;
    if(session != gCustomCharSession[playerid]) return 0;

    SetPlayerPos(playerid, gCustomChar[playerid][ccAnchorX], gCustomChar[playerid][ccAnchorY], gCustomChar[playerid][ccAnchorZ]);
    CustomChar_UpdateCamera(playerid);
    if(gCustomChar[playerid][ccBoard])
        CustomChar_SetBoard(playerid, true);
    return 1;
}

stock CustomChar_Init()
{
    SX_SetAssetURL(CUSTOMCHAR_ASSET_URL);
    SXChar_RegisterAssets("1");

    // Hanya dff/txd yang tersedia di models/ yang didaftarkan. Carrier policestation*, board.dff/txd
    // dan customc.ifp sudah dihapus dari models/, jadi tidak didaftarkan lagi.

    CreateObject(1865, CUSTOMCHAR_INTERIOR_X, CUSTOMCHAR_INTERIOR_Y, CUSTOMCHAR_INTERIOR_Z, 0.0, 0.0, 0.0, 300.0);
    CreateObject(1915, CUSTOMCHAR_INTERIOR_X, CUSTOMCHAR_INTERIOR_Y, CUSTOMCHAR_INTERIOR_Z, 0.0, 0.0, 0.0, 300.0);
    CreateObject(1938, CUSTOMCHAR_INTERIOR_X, CUSTOMCHAR_INTERIOR_Y, CUSTOMCHAR_INTERIOR_Z, 0.0, 0.0, 0.0, 300.0);

    CustomChar_InitCef();
    printf("[custom_char] Prototype initialized (Asset URL: %s).", CUSTOMCHAR_ASSET_URL);
    return 1;
}

stock CustomChar_Open(playerid, pageId = CUSTOMCHAR_PAGE_CREATOR)
{
    if(!IsPlayerConnected(playerid) || !AccountData[playerid][IsLoggedIn])
        return 0;

    #if CUSTOMCHAR_PROTO_ADMIN_ONLY
        if(AccountData[playerid][pAdmin] < 1)
            return ShowTDN(playerid, NOTIFICATION_ERROR, "Perintah prototipe ini khusus admin.");
    #endif

    if(!SX_IsActive(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Plugin sampx.asi belum aktif di client Anda.");

    if(!CustomCharCefOk[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "CEF client belum siap.");

    if(IsPlayerInAnyVehicle(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Keluar dari kendaraan terlebih dahulu.");

    if(pageId < 0 || pageId >= CUSTOMCHAR_PAGE_COUNT)
        pageId = CUSTOMCHAR_PAGE_CREATOR;

    if(pageId == CUSTOMCHAR_PAGE_POLICE && !CustomChar_IsPoliceAuthorized(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Menu seragam polisi khusus anggota kepolisian (LSPD).");

    if(!gCustomChar[playerid][ccInStudio])
    {
        GetPlayerPos(playerid, gCustomChar[playerid][ccSavedX], gCustomChar[playerid][ccSavedY], gCustomChar[playerid][ccSavedZ]);
        GetPlayerFacingAngle(playerid, gCustomChar[playerid][ccSavedA]);
        gCustomChar[playerid][ccSavedVW] = GetPlayerVirtualWorld(playerid);
        gCustomChar[playerid][ccSavedInterior] = GetPlayerInterior(playerid);
        if(!gCustomChar[playerid][ccHasSessionSkin])
            gCustomChar[playerid][ccSavedSkin] = GetPlayerSkin(playerid);
        gCustomChar[playerid][ccInStudio] = true;

        RemoveFSToys(playerid);
        AllGuiHide(playerid);

        new Float:ix = CUSTOMCHAR_INTERIOR_X + CUSTOMCHAR_FLOOR_OFF_X;
        new Float:iy = CUSTOMCHAR_INTERIOR_Y + CUSTOMCHAR_FLOOR_OFF_Y;
        new Float:iz = CUSTOMCHAR_INTERIOR_Z + CUSTOMCHAR_FLOOR_OFF_Z;

        gCustomChar[playerid][ccAnchorX] = ix;
        gCustomChar[playerid][ccAnchorY] = iy;
        gCustomChar[playerid][ccAnchorZ] = iz;
        gCustomChar[playerid][ccAnchorA] = CUSTOMCHAR_FLOOR_ANGLE;
        gCustomChar[playerid][ccCamFace] = (pageId == CUSTOMCHAR_PAGE_BARBER);

        TogglePlayerControllable(playerid, false);
        CustomChar_TeleportSafe(playerid, ix, iy, iz, CUSTOMCHAR_FLOOR_ANGLE, CUSTOMCHAR_VW_BASE + playerid, 0);

        if(!gCustomChar[playerid][ccHasSessionSkin] || !SXChar_IsCustomSkin(GetPlayerSkin(playerid)))
        {
            new initSkin;
            if(pageId == CUSTOMCHAR_PAGE_POLICE)
                initSkin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE_POLICE : SXCHAR_SKIN_MALE_POLICE;
            else
                initSkin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;
            CustomChar_ResetData(playerid, initSkin);
            SXChar_InitPlayer(playerid, initSkin);
            CustomChar_ApplyPoliceUniform(playerid);
        }

        CustomChar_SetBoard(playerid, pageId == CUSTOMCHAR_PAGE_CREATOR);
        CustomChar_UpdateCamera(playerid);

        new session = ++gCustomCharSession[playerid];
        SetTimerEx("CustomChar_CamSync", 250, false, "ii", playerid, session);
    }

    if(pageId == CUSTOMCHAR_PAGE_POLICE && !CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]))
    {
        new copSkin = CustomChar_IsFemaleSkin(gCustomChar[playerid][ccSkin]) ? SXCHAR_SKIN_FEMALE_POLICE : SXCHAR_SKIN_MALE_POLICE;
        CustomChar_SetGender(playerid, copSkin);
    }

    gCustomChar[playerid][ccPage] = pageId;
    return CustomChar_ShowBrowser(playerid, pageId);
}

stock CustomChar_Close(playerid, bool:keepSessionSkin)
{
    if(!IsPlayerConnected(playerid) || !gCustomChar[playerid][ccInStudio])
        return 0;

    gCustomCharSession[playerid]++;
    gCustomChar[playerid][ccInStudio] = false;

    CustomChar_HideBrowser(playerid);
    CustomChar_SetBoard(playerid, false);

    if(keepSessionSkin)
    {
        gCustomChar[playerid][ccHasSessionSkin] = true;
    }
    else if(!gCustomChar[playerid][ccHasSessionSkin])
    {
        SXChar_Clear(playerid);
        if(gCustomChar[playerid][ccSavedSkin] > 0)
            SetPlayerSkin(playerid, gCustomChar[playerid][ccSavedSkin]);
    }

    CustomChar_TeleportSafe(
        playerid,
        gCustomChar[playerid][ccSavedX],
        gCustomChar[playerid][ccSavedY],
        gCustomChar[playerid][ccSavedZ],
        gCustomChar[playerid][ccSavedA],
        gCustomChar[playerid][ccSavedVW],
        gCustomChar[playerid][ccSavedInterior]
    );

    AttachPlayerToys(playerid);
    AllGuiShow(playerid);
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    return 1;
}

// Fallback assigns a valid legacy skin so clients without sampx.asi or CEF are never soft-locked during registration.
public CustomChar_OpenForRegistration(playerid)
{
    if(!IsPlayerConnected(playerid) || AccountData[playerid][pID] <= 0)
        return 0;

    if(!SX_IsActive(playerid) || !CustomCharCefOk[playerid])
    {
        new bool:isFemale = (AccountData[playerid][pGender] == 2);
        new fallbackSkin = isFemale
            ? __g_RandomSkinFemale[random(sizeof(__g_RandomSkinFemale))]
            : __g_RandomSkinMale[random(sizeof(__g_RandomSkinMale))];

        AccountData[playerid][pSkin] = fallbackSkin;
        AccountData[playerid][IsLoggedIn] = true;
        SetPlayerHealthEx(playerid, 100.0);
        SetPlayerArmourEx(playerid, 0.0);
        SetPlayerSkin(playerid, fallbackSkin);

        new query[160];
        mysql_format(g_SQL, query, sizeof query,
            "UPDATE `player_characters` SET `Char_Skin`=%d, `Char_Gender`=%d WHERE `pID`=%d",
            fallbackSkin, AccountData[playerid][pGender], AccountData[playerid][pID]
        );
        mysql_pquery(g_SQL, query);

        ShowTDN(playerid, NOTIFICATION_WARNING, "sampx/CEF belum aktif, karakter menggunakan tampilan default.");
        CSEnterSpawnSelector(playerid);
        ShowPlayerSpawnSelection(playerid);
        return 1;
    }

    new Float:ix = CUSTOMCHAR_REG_X;
    new Float:iy = CUSTOMCHAR_REG_Y;
    new Float:iz = CUSTOMCHAR_REG_Z;
    new initSkin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;

    gCustomChar[playerid][ccInRegCreator] = true;
    gCustomChar[playerid][ccEnteringReg] = true;
    gCustomChar[playerid][ccSavedSkin] = initSkin;
    gCustomChar[playerid][ccAnchorX] = ix;
    gCustomChar[playerid][ccAnchorY] = iy;
    gCustomChar[playerid][ccAnchorZ] = iz;
    gCustomChar[playerid][ccAnchorA] = CUSTOMCHAR_REG_ANGLE;
    gCustomChar[playerid][ccPage] = CUSTOMCHAR_PAGE_CREATOR;
    gCustomChar[playerid][ccCamFace] = false;

    CustomChar_ResetData(playerid, initSkin);
    SetSpawnInfo(playerid, NO_TEAM, initSkin, ix, iy, iz, CUSTOMCHAR_REG_ANGLE, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);
    TogglePlayerSpectating(playerid, false);
    return 1;
}

public CustomChar_HandleRegSpawn(playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS || !gCustomChar[playerid][ccInRegCreator])
        return 0;

    gCustomChar[playerid][ccEnteringReg] = false;
    gCustomChar[playerid][ccInStudio] = true;
    gCustomChar[playerid][ccHasSessionSkin] = false;
    gCustomChar[playerid][ccPage] = CUSTOMCHAR_PAGE_CREATOR;
    gCustomChar[playerid][ccCamFace] = false;

    new Float:ix = gCustomChar[playerid][ccAnchorX];
    new Float:iy = gCustomChar[playerid][ccAnchorY];
    new Float:iz = gCustomChar[playerid][ccAnchorZ];

    RemoveFSToys(playerid);
    AllGuiHide(playerid);
    TogglePlayerControllable(playerid, false);
    CustomChar_TeleportSafe(playerid, ix, iy, iz, CUSTOMCHAR_REG_ANGLE, CUSTOMCHAR_VW_BASE + playerid, CUSTOMCHAR_REG_INTERIOR);

    CustomChar_ApplyBatch(playerid);
    CustomChar_SetBoard(playerid, true);
    CustomChar_UpdateCamera(playerid);

    new session = ++gCustomCharSession[playerid];
    SetTimerEx("CustomChar_CamSync", 250, false, "ii", playerid, session);
    SetTimerEx("CustomChar_DeferredReapply", 1200, false, "ii", playerid, session);
    SetTimerEx("CustomChar_DeferredReapply", 2500, false, "ii", playerid, session);
    CustomChar_ShowBrowser(playerid, CUSTOMCHAR_PAGE_CREATOR);
    return 1;
}

stock CustomChar_ScheduleReapply(playerid, delayMs = 250)
{
    if(!IsPlayerConnected(playerid) || CustomCharReapplyPending[playerid])
        return 0;
    if(!gCustomChar[playerid][ccInStudio] && !gCustomChar[playerid][ccHasSavedCustom])
        return 0;

    CustomCharReapplyPending[playerid] = true;
    SetTimerEx("CustomChar_DeferredReapply", delayMs, false, "ii", playerid, gCustomCharSession[playerid]);
    return 1;
}

public CustomChar_DeferredReapply(playerid, session)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    CustomCharReapplyPending[playerid] = false;
    if(!IsPlayerConnected(playerid) || !SX_IsActive(playerid)) return 0;
    if(session != gCustomCharSession[playerid]) return 0;

    if(gCustomChar[playerid][ccInStudio])
        return CustomChar_ApplyBatch(playerid);
    if(gCustomChar[playerid][ccDataLoaded] && gCustomChar[playerid][ccHasSavedCustom])
        return CustomChar_ApplySaved(playerid);
    return 0;
}

stock CustomChar_FinishRegistration(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    CustomChar_Save(playerid);
    gCustomCharSession[playerid]++;
    gCustomChar[playerid][ccInRegCreator] = false;
    gCustomChar[playerid][ccEnteringReg] = false;
    gCustomChar[playerid][ccInStudio] = false;
    gCustomChar[playerid][ccHasSessionSkin] = true;

    CustomChar_HideBrowser(playerid);
    CustomChar_SetBoard(playerid, false);

    AccountData[playerid][IsLoggedIn] = true;
    SetPlayerHealthEx(playerid, 100.0);
    SetPlayerArmourEx(playerid, 0.0);

    ShowTDN(playerid, NOTIFICATION_SUCCESS, "Karakter berhasil disimpan! Silakan pilih lokasi spawn.");
    CSEnterSpawnSelector(playerid);
    ShowPlayerSpawnSelection(playerid);
    return 1;
}

static stock CustomChar_SaveShopBackup(playerid)
{
    gCustomCharShopBackup[playerid][bkHadCustom] = (gCustomChar[playerid][ccHasSavedCustom] || gCustomChar[playerid][ccHasSessionSkin]);
    gCustomCharShopBackup[playerid][bkSkin] = gCustomCharShopBackup[playerid][bkHadCustom] ? gCustomChar[playerid][ccSkin] : GetPlayerSkin(playerid);
    gCustomCharShopBackup[playerid][bkTone] = gCustomChar[playerid][ccTone];
    gCustomCharShopBackup[playerid][bkFace] = gCustomChar[playerid][ccFace];
    gCustomCharShopBackup[playerid][bkHairStyle] = gCustomChar[playerid][ccHairStyle];
    gCustomCharShopBackup[playerid][bkHairColorIdx] = gCustomChar[playerid][ccHairColorIdx];
    GetPlayerFacingAngle(playerid, gCustomCharShopBackup[playerid][bkAngle]);

    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        gCustomCharShopBackup[playerid][bkStyle][p] = gCustomChar[playerid][ccPartStyle][p];
        gCustomCharShopBackup[playerid][bkTex][p] = gCustomChar[playerid][ccPartTex][p];
        gCustomCharShopBackup[playerid][bkColor][p] = gCustomChar[playerid][ccPartColor][p];
    }
    return 1;
}

static stock CustomChar_RestoreShopBackup(playerid)
{
    gCustomChar[playerid][ccTone] = gCustomCharShopBackup[playerid][bkTone];
    gCustomChar[playerid][ccFace] = gCustomCharShopBackup[playerid][bkFace];
    gCustomChar[playerid][ccHairStyle] = gCustomCharShopBackup[playerid][bkHairStyle];
    gCustomChar[playerid][ccHairColorIdx] = gCustomCharShopBackup[playerid][bkHairColorIdx];

    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        gCustomChar[playerid][ccPartStyle][p] = gCustomCharShopBackup[playerid][bkStyle][p];
        gCustomChar[playerid][ccPartTex][p] = gCustomCharShopBackup[playerid][bkTex][p];
        gCustomChar[playerid][ccPartColor][p] = gCustomCharShopBackup[playerid][bkColor][p];
    }

    if(gCustomCharShopBackup[playerid][bkHadCustom] && SXChar_IsCustomSkin(gCustomCharShopBackup[playerid][bkSkin]))
    {
        gCustomChar[playerid][ccSkin] = gCustomCharShopBackup[playerid][bkSkin];
        CustomChar_ApplyBatch(playerid);
    }
    else
    {
        SXChar_Clear(playerid);
        if(gCustomCharShopBackup[playerid][bkSkin] > 0)
            SetPlayerSkin(playerid, gCustomCharShopBackup[playerid][bkSkin]);
    }
    return 1;
}

static stock bool:CustomChar_HasShopChanges(playerid)
{
    if(gCustomChar[playerid][ccSkin] != gCustomCharShopBackup[playerid][bkSkin]) return true;
    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        if(gCustomChar[playerid][ccPartStyle][p] != gCustomCharShopBackup[playerid][bkStyle][p]) return true;
        if(gCustomChar[playerid][ccPartTex][p] != gCustomCharShopBackup[playerid][bkTex][p]) return true;
        if(gCustomChar[playerid][ccPartColor][p] != gCustomCharShopBackup[playerid][bkColor][p]) return true;
    }
    return false;
}

stock bool:CustomChar_IsPartAllowedInMode(inPlaceMode, partId)
{
    switch(inPlaceMode)
    {
        case CUSTOMCHAR_INPLACE_SHOP:
        {
            switch(E_SXCHAR_PART:partId)
            {
                case SXCHAR_PART_SHIRT, SXCHAR_PART_PANTS, SXCHAR_PART_SHOES,
                     SXCHAR_PART_BACKPACK, SXCHAR_PART_WATCH, SXCHAR_PART_EARRING,
                     SXCHAR_PART_MASK, SXCHAR_PART_HAT, SXCHAR_PART_NECKLACE,
                     SXCHAR_PART_VEST, SXCHAR_PART_GLASSES: return true;
            }
            return false;
        }
        case CUSTOMCHAR_INPLACE_BARBER:
        {
            switch(E_SXCHAR_PART:partId)
            {
                case SXCHAR_PART_HAIR, SXCHAR_PART_BEARD,
                     SXCHAR_PART_EYEBROW, SXCHAR_PART_MAKEUP: return true;
            }
            return false;
        }
        case CUSTOMCHAR_INPLACE_TATTOO:
        {
            switch(E_SXCHAR_PART:partId)
            {
                case SXCHAR_PART_TATTOO_ARM_L, SXCHAR_PART_TATTOO_ARM_R,
                     SXCHAR_PART_TATTOO_LEG_L, SXCHAR_PART_TATTOO_LEG_R,
                     SXCHAR_PART_TATTOO_TORSO_FRONT, SXCHAR_PART_TATTOO_TORSO_BACK: return true;
            }
            return false;
        }
    }
    return true;
}

stock CustomChar_GetPartPrice(partId)
{
    switch(E_SXCHAR_PART:partId)
    {
        case SXCHAR_PART_HAIR:               return 100;
        case SXCHAR_PART_BEARD:              return 60;
        case SXCHAR_PART_EYEBROW:            return 50;
        case SXCHAR_PART_MAKEUP:             return 80;
        case SXCHAR_PART_SHIRT:              return 100;
        case SXCHAR_PART_PANTS:              return 120;
        case SXCHAR_PART_SHOES:              return 150;
        case SXCHAR_PART_BACKPACK:           return 300;
        case SXCHAR_PART_WATCH:              return 500;
        case SXCHAR_PART_EARRING:            return 200;
        case SXCHAR_PART_MASK:               return 150;
        case SXCHAR_PART_HAT:                return 180;
        case SXCHAR_PART_NECKLACE:           return 400;
        case SXCHAR_PART_VEST:               return 350;
        case SXCHAR_PART_GLASSES:            return 250;
        case SXCHAR_PART_TATTOO_ARM_L:       return 250;
        case SXCHAR_PART_TATTOO_ARM_R:       return 250;
        case SXCHAR_PART_TATTOO_LEG_L:       return 220;
        case SXCHAR_PART_TATTOO_LEG_R:       return 220;
        case SXCHAR_PART_TATTOO_TORSO_FRONT: return 350;
        case SXCHAR_PART_TATTOO_TORSO_BACK:  return 350;
        default:                             return 0;
    }
    return 0;
}

stock CustomChar_CalcShopTotal(playerid)
{
    new total = 0;
    new inPlaceMode = gCustomChar[playerid][ccInPlaceMode];
    for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
    {
        if(!CustomChar_IsPartAllowedInMode(inPlaceMode, p)) continue;

        new style = gCustomChar[playerid][ccPartStyle][p];
        new tex = gCustomChar[playerid][ccPartTex][p];
        if(style <= 0 || tex <= 0) continue;

        if(style != gCustomCharShopBackup[playerid][bkStyle][p] ||
           tex != gCustomCharShopBackup[playerid][bkTex][p] ||
           gCustomChar[playerid][ccPartColor][p] != gCustomCharShopBackup[playerid][bkColor][p])
        {
            total += CustomChar_GetPartPrice(p);
        }
    }
    return total;
}

static stock CustomChar_SetRelativeCamera(playerid, Float:angleOffset, Float:dist, Float:camZOff, Float:lookZOff)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new Float:camAngle = gCustomCharShopBackup[playerid][bkAngle] + angleOffset;
    new Float:fwdX = -floatsin(camAngle, degrees);
    new Float:fwdY = floatcos(camAngle, degrees);

    SetPlayerCameraPos(playerid, x + fwdX * dist, y + fwdY * dist, z + camZOff);
    SetPlayerCameraLookAt(playerid, x, y, z + lookZOff);
    return 1;
}

stock CustomChar_UpdateShopCamera(playerid)
{
    if(!IsPlayerConnected(playerid) || !gCustomChar[playerid][ccShopMode])
        return 0;

    new inPlaceMode = gCustomChar[playerid][ccInPlaceMode];
    new cam = gCustomChar[playerid][ccShopCamMode];

    if(inPlaceMode == CUSTOMCHAR_INPLACE_BARBER)
    {
        SetPlayerFacingAngle(playerid, gCustomCharShopBackup[playerid][bkAngle]);
        switch(cam)
        {
            case 1: CustomChar_SetRelativeCamera(playerid, 22.0, 1.38, 0.84, 0.65);  // Rambut (3/4 atas)
            case 2: CustomChar_SetRelativeCamera(playerid, 0.0, 0.85, 0.71, 0.68);   // Alis
            case 3: CustomChar_SetRelativeCamera(playerid, 0.0, 0.92, 0.58, 0.54);   // Jenggot
            case 4: CustomChar_SetRelativeCamera(playerid, 0.0, 0.90, 0.67, 0.63);   // Riasan / Makeup
            default: CustomChar_SetRelativeCamera(playerid, 0.0, 1.22, 0.68, 0.60);  // Semua / Wajah depan
        }
        return 1;
    }

    if(inPlaceMode == CUSTOMCHAR_INPLACE_TATTOO)
    {
        SetPlayerFacingAngle(playerid, gCustomCharShopBackup[playerid][bkAngle]);
        switch(cam)
        {
            case 1: CustomChar_SetRelativeCamera(playerid, 0.0, 1.78, 0.30, 0.16);    // Lengan (depan atas)
            case 2: CustomChar_SetRelativeCamera(playerid, 78.0, 1.35, 0.24, 0.12);   // Lengan kiri
            case 3: CustomChar_SetRelativeCamera(playerid, -78.0, 1.35, 0.24, 0.12);  // Lengan kanan
            case 4: CustomChar_SetRelativeCamera(playerid, 0.0, 1.68, -0.30, -0.52);  // Kaki (depan)
            case 5: CustomChar_SetRelativeCamera(playerid, 32.0, 1.55, -0.30, -0.52); // Kaki kiri
            case 6: CustomChar_SetRelativeCamera(playerid, -32.0, 1.55, -0.30, -0.52);// Kaki kanan
            case 7: CustomChar_SetRelativeCamera(playerid, 0.0, 1.42, 0.28, 0.20);    // Dada (depan)
            case 8: CustomChar_SetRelativeCamera(playerid, 180.0, 1.52, 0.28, 0.20);  // Punggung (belakang)
            default: CustomChar_SetRelativeCamera(playerid, 0.0, 2.65, 0.15, 0.0);    // Semua / Badan penuh
        }
        return 1;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    switch(cam)
    {
        case 1:
        {
            SetPlayerCameraPos(playerid, x, y + 1.15, z + 0.70);
            SetPlayerCameraLookAt(playerid, x, y, z + 0.62);
        }
        case 2:
        {
            SetPlayerCameraPos(playerid, x + 0.85, y + 1.15, z + 0.12);
            SetPlayerCameraLookAt(playerid, x + 0.15, y, z + 0.02);
        }
        case 3:
        {
            SetPlayerCameraPos(playerid, x, y + 1.45, z - 0.30);
            SetPlayerCameraLookAt(playerid, x, y, z - 0.68);
        }
        default:
        {
            SetPlayerCameraPos(playerid, x, y + 2.5, z - 0.25);
            SetPlayerCameraLookAt(playerid, x, y - 1.0, z + 0.15);
        }
    }
    return 1;
}

stock CustomChar_OpenInPlace(playerid, inPlaceMode)
{
    if(!CustomChar_CanOpenShop(playerid) || !AccountData[playerid][IsLoggedIn])
        return 0;
    if(gCustomChar[playerid][ccInStudio] || gCustomChar[playerid][ccInRegCreator])
        return 0;
    if(IsPlayerInAnyVehicle(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Keluar dari kendaraan terlebih dahulu.");

    new pageId = CUSTOMCHAR_PAGE_SHOP;
    switch(inPlaceMode)
    {
        case CUSTOMCHAR_INPLACE_BARBER: pageId = CUSTOMCHAR_PAGE_BARBER;
        case CUSTOMCHAR_INPLACE_TATTOO: pageId = CUSTOMCHAR_PAGE_TATTOO;
        default:
        {
            inPlaceMode = CUSTOMCHAR_INPLACE_SHOP;
            pageId = CUSTOMCHAR_PAGE_SHOP;
        }
    }

    if(inPlaceMode != CUSTOMCHAR_INPLACE_SHOP && CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]) && gCustomChar[playerid][ccHasSavedCustom])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Lepas seragam polisi terlebih dahulu untuk mengakses layanan ini.");

    CustomChar_SaveShopBackup(playerid);

    if(!gCustomCharShopBackup[playerid][bkHadCustom] || !SXChar_IsCustomSkin(gCustomChar[playerid][ccSkin]))
    {
        new initSkin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;
        CustomChar_ResetData(playerid, initSkin);
    }
    else if(CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]) && !CustomChar_IsPoliceAuthorized(playerid))
    {
        new civSkin = (AccountData[playerid][pGender] == 2) ? SXCHAR_SKIN_FEMALE : SXCHAR_SKIN_MALE;
        gCustomChar[playerid][ccSkin] = civSkin;
        CustomChar_ResetPoliceData(playerid);
    }

    gCustomChar[playerid][ccInStudio] = true;
    gCustomChar[playerid][ccShopMode] = true;
    gCustomChar[playerid][ccInPlaceMode] = inPlaceMode;
    gCustomChar[playerid][ccShopOpenTick] = GetTickCount();
    gCustomChar[playerid][ccShopCamMode] = 0;
    gCustomChar[playerid][ccPage] = pageId;
    gCustomChar[playerid][ccCamFace] = (inPlaceMode == CUSTOMCHAR_INPLACE_BARBER);
    gCustomChar[playerid][ccBoard] = false;

    RemoveFSToys(playerid);
    AllGuiHide(playerid);
    TogglePlayerControllable(playerid, false);
    CustomChar_ApplyBatch(playerid);

    if(inPlaceMode == CUSTOMCHAR_INPLACE_SHOP)
        ClothesShop_SetCamera(playerid);
    else
        CustomChar_UpdateShopCamera(playerid);

    return CustomChar_ShowBrowser(playerid, pageId);
}

public CustomChar_OpenShopInPlace(playerid)
{
    return CustomChar_OpenInPlace(playerid, CUSTOMCHAR_INPLACE_SHOP);
}

public CustomChar_OpenBarberInPlace(playerid)
{
    if(!SX_IsActive(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Plugin sampx.asi belum aktif di client Anda.");
    if(!CustomCharCefOk[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "UI Barbershop belum siap. Pastikan CEF client aktif lalu coba lagi.");
    return CustomChar_OpenInPlace(playerid, CUSTOMCHAR_INPLACE_BARBER);
}

public CustomChar_OpenTattooInPlace(playerid)
{
    if(!SX_IsActive(playerid))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Plugin sampx.asi belum aktif di client Anda.");
    if(!CustomCharCefOk[playerid])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "UI Studio Tato belum siap. Pastikan CEF client aktif lalu coba lagi.");
    return CustomChar_OpenInPlace(playerid, CUSTOMCHAR_INPLACE_TATTOO);
}

public CustomChar_CloseShopInPlace(playerid, bool:purchase)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS || !gCustomChar[playerid][ccShopMode])
        return 0;

    new inPlaceMode = gCustomChar[playerid][ccInPlaceMode];
    new label[24];
    new bool:playBuyAnim = false;
    switch(inPlaceMode)
    {
        case CUSTOMCHAR_INPLACE_BARBER: label = "perawatan";
        case CUSTOMCHAR_INPLACE_TATTOO: label = "tato";
        default:                         label = "pakaian";
    }

    if(purchase)
    {
        if(inPlaceMode == CUSTOMCHAR_INPLACE_BARBER || inPlaceMode == CUSTOMCHAR_INPLACE_TATTOO)
        {
            for(new p = 0; p < _:SXCHAR_PART_COUNT; p++)
            {
                if(CustomChar_IsPartAllowedInMode(inPlaceMode, p)) continue;
                gCustomChar[playerid][ccPartStyle][p] = gCustomCharShopBackup[playerid][bkStyle][p];
                gCustomChar[playerid][ccPartTex][p] = gCustomCharShopBackup[playerid][bkTex][p];
                gCustomChar[playerid][ccPartColor][p] = gCustomCharShopBackup[playerid][bkColor][p];
            }
        }

        new totalPrice = CustomChar_CalcShopTotal(playerid);
        if(!CustomChar_HasShopChanges(playerid))
        {
            ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Tidak ada perubahan %s yang dipilih.", label));
        }
        else if(totalPrice > 0 && AccountData[playerid][pMoney] < totalPrice)
        {
            ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Uang tidak mencukupi (Total: $%d).", totalPrice));
            return 0;
        }
        else
        {
            if(totalPrice > 0)
                TakePlayerMoneyEx(playerid, totalPrice);
            CustomChar_Save(playerid);
            gCustomChar[playerid][ccHasSessionSkin] = true;
            playBuyAnim = true;
            if(totalPrice > 0)
                ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Perubahan %s berhasil dibeli dan disimpan (Total: $%d).", label, totalPrice));
            else
                ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Perubahan %s berhasil disimpan ($0).", label));
        }
    }
    else
    {
        // Batal: mode preview harus sudah NONE sebelum restore. Jika masih BARBER/TATTOO, ApplyBatch di dalam
        // CustomChar_RestoreShopBackup merender versi preview (celana/atasan/hat ter-strip) dan tertinggal di client.
        if(inPlaceMode == CUSTOMCHAR_INPLACE_BARBER || inPlaceMode == CUSTOMCHAR_INPLACE_TATTOO)
            gCustomChar[playerid][ccInPlaceMode] = CUSTOMCHAR_INPLACE_NONE;

        CustomChar_RestoreShopBackup(playerid);
    }

    gCustomCharSession[playerid]++;
    gCustomChar[playerid][ccShopMode] = false;
    gCustomChar[playerid][ccInPlaceMode] = CUSTOMCHAR_INPLACE_NONE;
    gCustomChar[playerid][ccShopOpenTick] = 0;
    gCustomChar[playerid][ccInStudio] = false;
    gCustomChar[playerid][ccShopCamMode] = 0;
    gCustomChar[playerid][ccPage] = CUSTOMCHAR_PAGE_CREATOR;

    if(purchase && (inPlaceMode == CUSTOMCHAR_INPLACE_BARBER || inPlaceMode == CUSTOMCHAR_INPLACE_TATTOO))
    {
        printf("[custom_char] close inPlace=%d pid=%d restore shirt=%d/%d pants=%d/%d shoes=%d/%d hair=%d/%d",
            inPlaceMode, playerid,
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_SHIRT], gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHIRT],
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_PANTS], gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_PANTS],
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_SHOES], gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_SHOES],
            gCustomChar[playerid][ccPartStyle][_:SXCHAR_PART_HAIR], gCustomChar[playerid][ccPartTex][_:SXCHAR_PART_HAIR]
        );
        CustomChar_ResyncPedAfterPurchase(playerid);
        CustomChar_ScheduleReapply(playerid, 250);
    }
    else if(!purchase && (inPlaceMode == CUSTOMCHAR_INPLACE_BARBER || inPlaceMode == CUSTOMCHAR_INPLACE_TATTOO)
        && gCustomCharShopBackup[playerid][bkHadCustom] && SXChar_IsCustomSkin(gCustomCharShopBackup[playerid][bkSkin]))
    {
        // Batal: bersihkan override tekstur preview (pmclr) lalu render ulang penuh, sama seperti jalur beli
        CustomChar_ResyncPedAfterPurchase(playerid);
        CustomChar_ScheduleReapply(playerid, 250);
    }

    // Animasi dimainkan setelah resync: SetPlayerSkin akan menghentikan animasi yang sedang berjalan.
    if(playBuyAnim)
        ApplyAnimation(playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0, SYNC_ALL);

    CustomChar_HideBrowser(playerid);
    SetPlayerFacingAngle(playerid, gCustomCharShopBackup[playerid][bkAngle]);
    AttachPlayerToys(playerid);
    AllGuiShow(playerid);
    SetCameraBehindPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    return 1;
}

public CustomChar_OnPlayerSpawn(playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    return CustomChar_ApplySaved(playerid);
}

// Restores saved world state before main.pwn calls UpdateAccountData so studio coords/skins never leak to MySQL.
stock CustomChar_RestoreForDisconnect(playerid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;

    gCustomCharSession[playerid]++;
    if(gCustomChar[playerid][ccBoard])
        CustomChar_SetBoard(playerid, false);

    if(gCustomChar[playerid][ccInRegCreator])
    {
        gCustomChar[playerid][ccInRegCreator] = false;
        gCustomChar[playerid][ccEnteringReg] = false;
        gCustomChar[playerid][ccInStudio] = false;
        SXChar_Clear(playerid);
        return 1;
    }

    if(gCustomChar[playerid][ccShopMode])
    {
        gCustomChar[playerid][ccInPlaceMode] = CUSTOMCHAR_INPLACE_NONE;
        gCustomChar[playerid][ccShopMode] = false;
        gCustomChar[playerid][ccInStudio] = false;
        CustomChar_RestoreShopBackup(playerid);
        return 1;
    }

    if(gCustomChar[playerid][ccInStudio])
    {
        gCustomChar[playerid][ccInStudio] = false;
        SetPlayerVirtualWorld(playerid, gCustomChar[playerid][ccSavedVW]);
        SetPlayerInterior(playerid, gCustomChar[playerid][ccSavedInterior]);
        SetPlayerPos(playerid, gCustomChar[playerid][ccSavedX], gCustomChar[playerid][ccSavedY], gCustomChar[playerid][ccSavedZ]);
        SetPlayerFacingAngle(playerid, gCustomChar[playerid][ccSavedA]);
    }

    if(!gCustomChar[playerid][ccHasSavedCustom] && (gCustomChar[playerid][ccHasSessionSkin] || gCustomChar[playerid][ccSavedSkin] > 0))
    {
        SXChar_Clear(playerid);
        if(gCustomChar[playerid][ccSavedSkin] > 0)
            SetPlayerSkin(playerid, gCustomChar[playerid][ccSavedSkin]);
    }
    return 1;
}

stock CustomChar_SetGender(playerid, skin)
{
    if(!SXChar_IsCustomSkin(skin)) return 0;
    CustomChar_ResetData(playerid, skin);
    SXChar_SetGender(playerid, skin);
    CustomChar_ApplyPoliceUniform(playerid);
    if(gCustomChar[playerid][ccBoard])
        CustomChar_SetBoard(playerid, true);
    return 1;
}

stock CustomChar_SetTone(playerid, tone)
{
    if(tone < 1) tone = 1;
    if(tone > 5) tone = 5;
    gCustomChar[playerid][ccTone] = tone;
    SXChar_SetSkinTone(playerid, tone);
    CustomChar_ApplyPoliceUniform(playerid);
    return 1;
}

stock CustomChar_ApplyPart(playerid, partId, style, tex, colorIdx = 0)
{
    new valueMax = (partId >= CUSTOMCHAR_PART_COP_SHIRT && partId <= CUSTOMCHAR_PART_COP_CORPS)
        ? CUSTOMCHAR_COP_VALUE_MAX
        : CUSTOMCHAR_PART_VALUE_MAX;
    if(style > valueMax || tex > valueMax) return 0;

    if(partId >= CUSTOMCHAR_PART_COP_SHIRT && partId <= CUSTOMCHAR_PART_COP_CORPS)
    {
        if(!CustomChar_IsPoliceAuthorized(playerid) || !CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]))
            return 0;
        return CustomChar_ApplyPolicePart(playerid, partId, style, tex);
    }

    if(partId < 0 || partId >= _:SXCHAR_PART_COUNT)
        return 0;

    if(gCustomChar[playerid][ccShopMode] && !CustomChar_IsPartAllowedInMode(gCustomChar[playerid][ccInPlaceMode], partId))
        return 0;

    if(style < 0) style = 0;
    if(tex < 0) tex = 0;

    new color = 0xFFFFFFFF;
    if(partId == _:SXCHAR_PART_HAIR)
    {
        gCustomChar[playerid][ccHairStyle] = style;
        if(style > 0)
        {
            // Hair styles use 9 pre-colored PNGs (1..9.png); white color avoids darkening them.
            new hairTex = (tex >= 1 && tex <= 9) ? tex : ((colorIdx >= 1 && colorIdx <= 9) ? colorIdx : 1);
            tex = hairTex;
            gCustomChar[playerid][ccHairColorIdx] = hairTex;
        }
        else
        {
            tex = 0;
            gCustomChar[playerid][ccHairColorIdx] = 0;
        }
        color = 0xFFFFFFFF;
    }
    else if(partId == _:SXCHAR_PART_FACE)
    {
        if(tex >= 1 && tex <= 25)
        {
            gCustomChar[playerid][ccFace] = tex;
            new newTone = ((tex - 1) / 5) + 1;
            if(newTone != gCustomChar[playerid][ccTone])
            {
                gCustomChar[playerid][ccTone] = newTone;
                SXChar_SetSkinTone(playerid, newTone);
            }
        }
    }

    gCustomChar[playerid][ccPartStyle][partId] = style;
    gCustomChar[playerid][ccPartTex][partId] = tex;
    gCustomChar[playerid][ccPartColor][partId] = color;

    SXChar_SetPart(playerid, E_SXCHAR_PART:partId, style, tex, color);
    if(CustomChar_IsPoliceSkin(gCustomChar[playerid][ccSkin]))
        CustomChar_ApplyPoliceUniform(playerid);
    else if(partId >= _:SXCHAR_PART_TATTOO_ARM_L && partId <= _:SXCHAR_PART_TATTOO_TORSO_BACK)
        CustomChar_ApplyTattooLayers(playerid);
    else if(partId == _:SXCHAR_PART_SHIRT)
        CustomChar_ApplyTattooLayers(playerid);
    return 1;
}

hook OnPlayerStreamIn(playerid, forplayerid)
{
    if(0 <= playerid < MAX_PLAYERS && 0 <= forplayerid < MAX_PLAYERS)
    {
        if((gCustomChar[playerid][ccHasSavedCustom] || gCustomChar[playerid][ccHasSessionSkin]) && SX_IsActive(forplayerid))
            SX_SyncPlayerPedTextures(playerid, forplayerid);
    }
    return 1;
}

hook OnPlayerConnect(playerid)
{
    gCustomCharSession[playerid]++;
    CustomCharCefOk[playerid] = false;
    CustomCharBrowser[playerid] = false;
    CustomCharReady[playerid] = false;
    CustomCharReapplyPending[playerid] = false;
    CustomCharCarrierFailed[playerid] = false;
    CustomChar_ResetRuntime(playerid);
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    gCustomCharSession[playerid]++;
    CustomCharCefOk[playerid] = false;
    CustomCharBrowser[playerid] = false;
    CustomCharReady[playerid] = false;
    CustomCharReapplyPending[playerid] = false;
    CustomCharCarrierFailed[playerid] = false;
    CustomChar_ResetRuntime(playerid);
    return 1;
}

public SX_OnPlayerReady(playerid, client)
{
    if(client == SX_CLIENT_NONE)
        return 1;

    printf("[custom_char] player %d sampx ready (client=%d).", playerid, client);
    CustomChar_ApplySaved(playerid);

    foreach(new i : Player)
    {
        if(i == playerid) continue;
        if((gCustomChar[i][ccHasSavedCustom] || gCustomChar[i][ccHasSessionSkin]) && SX_HasPlayerPedTextures(i))
            SX_SyncPlayerPedTextures(i, playerid);
    }
    return 1;
}

static stock bool:CustomChar_IsCarrierFile(const file[])
{
    return (!strcmp(file, "male.dff", true) || !strcmp(file, "male.txd", true) ||
        !strcmp(file, "female.dff", true) || !strcmp(file, "female.txd", true) ||
        !strcmp(file, "male_police.dff", true) || !strcmp(file, "male_police.txd", true) ||
        !strcmp(file, "female_police.dff", true) || !strcmp(file, "female_police.txd", true));
}

public SX_OnPlayerFileStatus(playerid, const file[], success)
{
    new bool:isCarrier = CustomChar_IsCarrierFile(file);
    if(!success)
    {
        printf("[custom_char] pid=%d FAILED asset '%s'.", playerid, file);
        if(isCarrier && !CustomCharCarrierFailed[playerid])
        {
            CustomCharCarrierFailed[playerid] = true;
            if(IsPlayerConnected(playerid))
                ShowTDN(playerid, NOTIFICATION_ERROR, "Model skin custom gagal diunduh dari server aset.");
        }
        return 1;
    }

    if(isCarrier)
        printf("[custom_char] pid=%d carrier ready '%s'.", playerid, file);

    CustomChar_ScheduleReapply(playerid, 250);
    return 1;
}

#include "core/custom_char/custom_char_police"
#include "core/custom_char/custom_char_cef"
#include "core/custom_char/custom_char_cmds"
