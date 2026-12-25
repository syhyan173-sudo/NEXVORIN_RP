#if defined _sampx_char_included
    #endinput
#endif
#define _sampx_char_included

#if !defined _sampx_included
    #error Include <sampx> before <sampx_char>
#endif

#if !defined SXCHAR_EXT
    #define SXCHAR_EXT ".png"
#endif

#if !defined SXCHAR_PREFIX
    #define SXCHAR_PREFIX "clothes/"
#endif

#define SXCHAR_SKIN_MALE            7
#define SXCHAR_SKIN_FEMALE          9
#define SXCHAR_SKIN_MALE_POLICE     271
#define SXCHAR_SKIN_FEMALE_POLICE   272

enum E_SXCHAR_PART {
    SXCHAR_PART_FACE = 0,
    SXCHAR_PART_HAIR,
    SXCHAR_PART_BEARD,
    SXCHAR_PART_EYEBROW,
    SXCHAR_PART_MAKEUP,
    SXCHAR_PART_SHIRT,
    SXCHAR_PART_PANTS,
    SXCHAR_PART_SHOES,
    SXCHAR_PART_UNDERWEAR,
    SXCHAR_PART_BACKPACK,
    SXCHAR_PART_WATCH,
    SXCHAR_PART_EARRING,
    SXCHAR_PART_MASK,
    SXCHAR_PART_HAT,
    SXCHAR_PART_NECKLACE,
    SXCHAR_PART_VEST,
    SXCHAR_PART_GLASSES,
    SXCHAR_PART_TATTOO_ARM_L,
    SXCHAR_PART_TATTOO_ARM_R,
    SXCHAR_PART_TATTOO_LEG_L,
    SXCHAR_PART_TATTOO_LEG_R,
    SXCHAR_PART_TATTOO_TORSO_FRONT,
    SXCHAR_PART_TATTOO_TORSO_BACK,
    SXCHAR_PART_COUNT
}

enum E_SXCHAR_STATE {
    sxCharSkin,
    sxCharTone,
    sxCharPartStyle[SXCHAR_PART_COUNT],
    sxCharPartTex[SXCHAR_PART_COUNT],
    sxCharPartColor[SXCHAR_PART_COUNT]
}

static gSXChar_State[MAX_PLAYERS][E_SXCHAR_STATE];

stock SXChar_RegisterAssets(const version[] = "1")
{
    SX_AddCarrierSkin(SXCHAR_SKIN_MALE, "male.dff", "male.txd");
    SX_AddCarrierSkin(SXCHAR_SKIN_FEMALE, "female.dff", "female.txd");
    SX_AddCarrierSkin(SXCHAR_SKIN_MALE_POLICE, "male_police.dff", "male_police.txd");
    SX_AddCarrierSkin(SXCHAR_SKIN_FEMALE_POLICE, "female_police.dff", "female_police.txd");
    SX_SetPedTexConfig(version, SXCHAR_PREFIX);
}

stock bool:SXChar_IsCustomSkin(skin)
{
    return (skin == SXCHAR_SKIN_MALE || skin == SXCHAR_SKIN_FEMALE ||
            skin == SXCHAR_SKIN_MALE_POLICE || skin == SXCHAR_SKIN_FEMALE_POLICE);
}

stock bool:SXChar_IsFemale(skin)
{
    return (skin == SXCHAR_SKIN_FEMALE || skin == SXCHAR_SKIN_FEMALE_POLICE);
}

static stock SXChar_ResetState(playerid, skin = SXCHAR_SKIN_MALE)
{
    gSXChar_State[playerid][sxCharSkin] = skin;
    gSXChar_State[playerid][sxCharTone] = 1;
    for (new i = 0; i < _:SXCHAR_PART_COUNT; i++) {
        gSXChar_State[playerid][sxCharPartStyle][E_SXCHAR_PART:i] = 0;
        gSXChar_State[playerid][sxCharPartTex][E_SXCHAR_PART:i] = 0;
        gSXChar_State[playerid][sxCharPartColor][E_SXCHAR_PART:i] = 0xFFFFFFFF;
    }
    gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_FACE] = 1;
    gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_FACE] = 1;
    if (!SXChar_IsFemale(skin)) {
        gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_UNDERWEAR] = 1;
        gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_UNDERWEAR] = 1;
    } else {
        gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_SHIRT] = 1;
        gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_SHIRT] = 1;
        gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_PANTS] = 1;
        gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_PANTS] = 1;
    }
}

static stock SXChar_EmitSkinPart(playerid, const mat[], const folder[], tone)
{
    new path[96];
    format(path, sizeof path, "%s/%d%s", folder, tone, SXCHAR_EXT);
    SX_SetPlayerPedTexture(playerid, mat, path);
}

static stock SXChar_ApplyBodyBase(playerid, skin, tone, shirtStyle, pantsStyle, shoeStyle)
{
    new bool:fem = SXChar_IsFemale(skin);
    new torsoDir[16], legDir[16], feetDir[16];
    if (fem) {
        torsoDir = "9/torso";
        legDir = "9/leg";
        feetDir = "9/feet";
    } else {
        torsoDir = "7/torso";
        legDir = "7/leg";
        feetDir = "7/feet";
    }

    SXChar_EmitSkinPart(playerid, "body.hand", torsoDir, tone);

    new bool:hideTorso1 = (!fem && shirtStyle >= 1 && shirtStyle <= 4) || (fem && (shirtStyle == 3 || shirtStyle == 5 || shirtStyle == 6));
    new bool:hideTorso2 = (!fem && shirtStyle == 3) || (fem && shirtStyle >= 2 && shirtStyle <= 6);
    new bool:hideTorso3 = (!fem && shirtStyle == 3) || (fem && (shirtStyle == 5 || shirtStyle == 6));
    new bool:hideShoulders = (!fem && shirtStyle >= 2 && shirtStyle <= 4) || (fem && (shirtStyle == 3 || shirtStyle == 5 || shirtStyle == 6));
    new bool:hideArms = (!fem && (shirtStyle == 3 || shirtStyle == 4)) || (fem && shirtStyle == 6);

    if (hideTorso1) SX_ResetPlayerPedTexture(playerid, "body.torso1");
    else SXChar_EmitSkinPart(playerid, "body.torso1", torsoDir, tone);

    if (hideTorso2) SX_ResetPlayerPedTexture(playerid, "body.torso2");
    else SXChar_EmitSkinPart(playerid, "body.torso2", torsoDir, tone);

    if (hideTorso3) SX_ResetPlayerPedTexture(playerid, "body.torso3");
    else SXChar_EmitSkinPart(playerid, "body.torso3", torsoDir, tone);

    if (fem) {
        if (shirtStyle >= 4 && shirtStyle <= 6) SX_ResetPlayerPedTexture(playerid, "body.torso4");
        else SXChar_EmitSkinPart(playerid, "body.torso4", torsoDir, tone);
    }

    if (hideShoulders) {
        SX_ResetPlayerPedTexture(playerid, "body.shoulderleft");
        SX_ResetPlayerPedTexture(playerid, "body.shoulderright");
    } else {
        SXChar_EmitSkinPart(playerid, "body.shoulderleft", torsoDir, tone);
        SXChar_EmitSkinPart(playerid, "body.shoulderright", torsoDir, tone);
    }

    if (hideArms) {
        SX_ResetPlayerPedTexture(playerid, "body.armleft");
        SX_ResetPlayerPedTexture(playerid, "body.armright");
    } else {
        SXChar_EmitSkinPart(playerid, "body.armleft", torsoDir, tone);
        SXChar_EmitSkinPart(playerid, "body.armright", torsoDir, tone);
    }

    new bool:hideLeg1 = (!fem && pantsStyle >= 1 && pantsStyle <= 7);
    new bool:hideLeg2 = (!fem && pantsStyle >= 1 && pantsStyle <= 4);
    new bool:hideLeg3 = (!fem && (pantsStyle == 1 || pantsStyle == 2 || pantsStyle == 4));
    new bool:hideAnkle = (!fem && shoeStyle == 6);

    if (hideLeg1) { SX_ResetPlayerPedTexture(playerid, "body.legleft1"); SX_ResetPlayerPedTexture(playerid, "body.legright1"); }
    else { SXChar_EmitSkinPart(playerid, "body.legleft1", legDir, tone); SXChar_EmitSkinPart(playerid, "body.legright1", legDir, tone); }

    if (hideLeg2) { SX_ResetPlayerPedTexture(playerid, "body.legleft2"); SX_ResetPlayerPedTexture(playerid, "body.legright2"); }
    else { SXChar_EmitSkinPart(playerid, "body.legleft2", legDir, tone); SXChar_EmitSkinPart(playerid, "body.legright2", legDir, tone); }

    if (hideLeg3) { SX_ResetPlayerPedTexture(playerid, "body.legleft3"); SX_ResetPlayerPedTexture(playerid, "body.legright3"); }
    else { SXChar_EmitSkinPart(playerid, "body.legleft3", legDir, tone); SXChar_EmitSkinPart(playerid, "body.legright3", legDir, tone); }

    SXChar_EmitSkinPart(playerid, "body.legleft4", legDir, tone);
    SXChar_EmitSkinPart(playerid, "body.legright4", legDir, tone);

    if (hideAnkle) { SX_ResetPlayerPedTexture(playerid, "body.legleft5"); SX_ResetPlayerPedTexture(playerid, "body.legright5"); }
    else { SXChar_EmitSkinPart(playerid, "body.legleft5", legDir, tone); SXChar_EmitSkinPart(playerid, "body.legright5", legDir, tone); }

    if (fem) {
        SXChar_EmitSkinPart(playerid, "body.legleft6", legDir, tone);
        SXChar_EmitSkinPart(playerid, "body.legright6", legDir, tone);
        SXChar_EmitSkinPart(playerid, "body.feets", feetDir, tone);
        SXChar_EmitSkinPart(playerid, "body.feets2", feetDir, tone);
    } else {
        new bool:hideFeet = (shoeStyle >= 3 && shoeStyle <= 7);
        if (hideFeet) {
            SX_ResetPlayerPedTexture(playerid, "body.feetleft");
            SX_ResetPlayerPedTexture(playerid, "body.feetright");
        } else {
            SXChar_EmitSkinPart(playerid, "body.feetleft", feetDir, tone);
            SXChar_EmitSkinPart(playerid, "body.feetright", feetDir, tone);
        }
    }
}

static stock SXChar_FormatSimpleSlot(dest[], size, const prefix[], style, tex)
{
    format(dest, size, "%s/%d/%d%s", prefix, style, tex, SXCHAR_EXT);
}

static stock SXChar_ApplySinglePart(playerid, skin, E_SXCHAR_PART:part, style, tex, color)
{
    new bool:fem = SXChar_IsFemale(skin);
    new g = fem ? 9 : 7;
    new mat[32], path[96];

    if (tex <= 0 || style <= 0) {
        switch (part) {
            case SXCHAR_PART_HAIR: for (new i = 1; i <= 6; i++) { format(mat, sizeof mat, fem ? "horizon_f_hair%d" : "horizon_m_hair%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_BEARD: for (new i = 1; i <= 5; i++) { format(mat, sizeof mat, "body.beards%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_EYEBROW: for (new i = 1; i <= 5; i++) { format(mat, sizeof mat, "body.eyebrown%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_MAKEUP: for (new i = 1; i <= 5; i++) { format(mat, sizeof mat, "body.makeup%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_SHIRT: for (new i = 1; i <= (fem ? 5 : 4); i++) { format(mat, sizeof mat, fem ? "horizon_f_torso%d" : "horizon_m_torso%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_HAT: SX_ResetPlayerPedTexture(playerid, "horizon_m_hat1");
            case SXCHAR_PART_GLASSES: { SX_ResetPlayerPedTexture(playerid, "horizon_m_glasse1"); SX_ResetPlayerPedTexture(playerid, "horizon_m_glasse2"); }
            case SXCHAR_PART_MASK: { SX_ResetPlayerPedTexture(playerid, fem ? "horizon_f_mask1" : "horizon_m_mask1"); SX_ResetPlayerPedTexture(playerid, fem ? "horizon_f_mask2" : "horizon_m_mask2"); }
            case SXCHAR_PART_BACKPACK: SX_ResetPlayerPedTexture(playerid, fem ? "horizon_f_backpack1" : "horizon_m_backpack1");
            case SXCHAR_PART_NECKLACE: SX_ResetPlayerPedTexture(playerid, "horizon_m_necklace1");
            case SXCHAR_PART_VEST: SX_ResetPlayerPedTexture(playerid, "horizon_m_vest");
            case SXCHAR_PART_TATTOO_ARM_L: SX_ResetPlayerPedTexture(playerid, "horizon_tatto_arm_l");
            case SXCHAR_PART_TATTOO_ARM_R: SX_ResetPlayerPedTexture(playerid, "horizon_tatto_arm_r");
            case SXCHAR_PART_TATTOO_TORSO_FRONT: SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_front");
            case SXCHAR_PART_TATTOO_TORSO_BACK: SX_ResetPlayerPedTexture(playerid, "horizon_tatto_torso_back");
            case SXCHAR_PART_TATTOO_LEG_L: for (new i = 1; i <= (fem ? 6 : 5); i++) { format(mat, sizeof mat, "horizon_tatto_leg_l_%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
            case SXCHAR_PART_TATTOO_LEG_R: for (new i = 1; i <= (fem ? 6 : 5); i++) { format(mat, sizeof mat, "horizon_tatto_leg_r_%d", i); SX_ResetPlayerPedTexture(playerid, mat); }
        }
        return;
    }

    switch (part) {
        case SXCHAR_PART_FACE: {
            format(mat, sizeof mat, "body.head%d", style);
            format(path, sizeof path, "7/heads/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_HAIR: {
            if (gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_HAT] > 0 && !fem) return;
            format(mat, sizeof mat, fem ? "horizon_f_hair%d" : "horizon_m_hair%d", style);
            format(path, sizeof path, "%d/hair/%d/%d%s", g, style, tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_BEARD: {
            if (fem) return;
            format(mat, sizeof mat, "body.beards%d", style);
            format(path, sizeof path, "7/beards/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_EYEBROW: {
            format(mat, sizeof mat, "body.eyebrown%d", style);
            format(path, sizeof path, "7/eyebrown/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_MAKEUP: {
            if (!fem) return;
            format(mat, sizeof mat, "body.makeup%d", style);
            format(path, sizeof path, "9/makeup/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_UNDERWEAR: {
            if (fem) return;
            if (gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_PANTS] > 0) return;
            format(path, sizeof path, "7/underwear/1/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_m_underwear", path, color);
        }
        case SXCHAR_PART_SHIRT: {
            if (fem) {
                if (style == 1) mat = "horizon_f_bikinitop";
                else format(mat, sizeof mat, "horizon_f_torso%d", style - 1);
            } else {
                format(mat, sizeof mat, "horizon_m_torso%d", style);
            }
            format(path, sizeof path, "%d/tshirts/%d/%d%s", g, style, tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_PANTS: {
            if (fem) {
                if (style == 1) mat = "horizon_f_bikinibotton";
                else if (style == 6) mat = "horizon_f_short1";
                else format(mat, sizeof mat, "horizon_f_pants%d", style == 4 ? 4 : (style == 5 ? 5 : style - 1));
            } else {
                if (style <= 4) format(mat, sizeof mat, "horizon_m_pants%d", style);
                else format(mat, sizeof mat, "horizon_m_short%d", style - 4);
            }
            format(path, sizeof path, "%d/pants/%d/%d%s", g, style, tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_SHOES: {
            if (fem) {
                if (style <= 3) format(mat, sizeof mat, "horizon_f_slipper%d", style);
                else format(mat, sizeof mat, "horizon_f_boot%d", style == 7 ? 5 : (style - 3));
                format(path, sizeof path, "9/boot/%d/%d%s", style > 3 ? (style - 3) : 1, tex, SXCHAR_EXT);
            } else {
                if (style <= 3) {
                    format(mat, sizeof mat, "horizon_m_slipper%d", style);
                    format(path, sizeof path, "7/slipper/%d/%d%s", style, tex, SXCHAR_EXT);
                } else {
                    format(mat, sizeof mat, "horizon_m_boot%d", style - 3);
                    format(path, sizeof path, "7/boot/%d/%d%s", style - 3, tex, SXCHAR_EXT);
                }
            }
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_BACKPACK: {
            SXChar_FormatSimpleSlot(path, sizeof path, fem ? "9/backpack" : "7/backpack", style, tex);
            SX_SetPlayerPedTexture(playerid, fem ? "horizon_f_backpack1" : "horizon_m_backpack1", path, color);
        }
        case SXCHAR_PART_WATCH: {
            format(mat, sizeof mat, fem ? "horizon_f_clock%d" : "horizon_m_clock%d", style);
            SXChar_FormatSimpleSlot(path, sizeof path, fem ? "9/clock" : "7/clock", style, tex);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_EARRING: {
            format(mat, sizeof mat, fem ? "horizon_f_ear%d" : "horizon_m_ear%d", style);
            SXChar_FormatSimpleSlot(path, sizeof path, fem ? "9/ear" : "7/ear", style, tex);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_MASK: {
            format(mat, sizeof mat, fem ? "horizon_f_mask%d" : "horizon_m_mask%d", style);
            SXChar_FormatSimpleSlot(path, sizeof path, "7/mask", style, tex);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_HAT: {
            SXChar_FormatSimpleSlot(path, sizeof path, "7/hat", style, tex);
            SX_SetPlayerPedTexture(playerid, "horizon_m_hat1", path, color);
        }
        case SXCHAR_PART_NECKLACE: {
            SXChar_FormatSimpleSlot(path, sizeof path, "7/necklace", style, tex);
            SX_SetPlayerPedTexture(playerid, "horizon_m_necklace1", path, color);
        }
        case SXCHAR_PART_VEST: {
            SXChar_FormatSimpleSlot(path, sizeof path, "7/vest", style, tex);
            SX_SetPlayerPedTexture(playerid, "horizon_m_vest", path, color);
        }
        case SXCHAR_PART_GLASSES: {
            format(mat, sizeof mat, "horizon_m_glasse%d", style);
            SXChar_FormatSimpleSlot(path, sizeof path, "7/glasse", style, tex);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_TATTOO_ARM_L: {
            format(path, sizeof path, "7/tattoo/arms/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_arm_l", path, color);
        }
        case SXCHAR_PART_TATTOO_ARM_R: {
            format(path, sizeof path, "7/tattoo/arms/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_arm_r", path, color);
        }
        case SXCHAR_PART_TATTOO_TORSO_FRONT: {
            new shirtSt = gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_SHIRT];
            if (!fem && (shirtSt == 1 || shirtSt == 4)) return;
            format(path, sizeof path, "7/tattoo/torso_chest/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_front", path, color);
        }
        case SXCHAR_PART_TATTOO_TORSO_BACK: {
            new shirtSt = gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_SHIRT];
            if (!fem && (shirtSt == 1 || shirtSt == 4)) return;
            format(path, sizeof path, "7/tattoo/torso_back/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, "horizon_tatto_torso_back", path, color);
        }
        case SXCHAR_PART_TATTOO_LEG_L: {
            format(mat, sizeof mat, "horizon_tatto_leg_l_%d", style);
            format(path, sizeof path, "7/tattoo/legs_top/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        case SXCHAR_PART_TATTOO_LEG_R: {
            format(mat, sizeof mat, "horizon_tatto_leg_r_%d", style);
            format(path, sizeof path, "7/tattoo/legs_top/%d%s", tex, SXCHAR_EXT);
            SX_SetPlayerPedTexture(playerid, mat, path, color);
        }
        default: {}
    }
}

stock SXChar_Apply(playerid)
{
    new skin = gSXChar_State[playerid][sxCharSkin];
    if (!SXChar_IsCustomSkin(skin)) skin = SXCHAR_SKIN_MALE;
    SetPlayerSkin(playerid, skin);

    new tone = gSXChar_State[playerid][sxCharTone];
    new shirtStyle = gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_SHIRT] > 0 ? gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_SHIRT] : 0;
    new pantsStyle = gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_PANTS] > 0 ? gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_PANTS] : 0;
    new shoeStyle = gSXChar_State[playerid][sxCharPartTex][SXCHAR_PART_SHOES] > 0 ? gSXChar_State[playerid][sxCharPartStyle][SXCHAR_PART_SHOES] : 0;

    SX_BeginPlayerPedBatch(playerid);
    SXChar_ApplyBodyBase(playerid, skin, tone, shirtStyle, pantsStyle, shoeStyle);
    for (new p = 0; p < _:SXCHAR_PART_COUNT; p++) {
        new style = gSXChar_State[playerid][sxCharPartStyle][E_SXCHAR_PART:p];
        new tex = gSXChar_State[playerid][sxCharPartTex][E_SXCHAR_PART:p];
        new color = gSXChar_State[playerid][sxCharPartColor][E_SXCHAR_PART:p];
        if (style > 0 && tex > 0) {
            SXChar_ApplySinglePart(playerid, skin, E_SXCHAR_PART:p, style, tex, color);
        }
    }
    SX_CommitPlayerPedBatch(playerid, true);
    return 1;
}

stock SXChar_InitPlayer(playerid, skin = SXCHAR_SKIN_MALE)
{
    SXChar_ResetState(playerid, skin);
    return SXChar_Apply(playerid);
}

stock SXChar_SetGender(playerid, skin)
{
    if (!SXChar_IsCustomSkin(skin)) return 0;
    SXChar_ResetState(playerid, skin);
    return SXChar_Apply(playerid);
}

stock SXChar_SetSkinTone(playerid, tone)
{
    if (tone < 1) tone = 1;
    gSXChar_State[playerid][sxCharTone] = tone;
    return SXChar_Apply(playerid);
}

stock SXChar_SetPart(playerid, E_SXCHAR_PART:part, style, tex, color = 0xFFFFFFFF)
{
    if (part < E_SXCHAR_PART:0 || part >= SXCHAR_PART_COUNT) return 0;
    gSXChar_State[playerid][sxCharPartStyle][part] = style;
    gSXChar_State[playerid][sxCharPartTex][part] = tex;
    gSXChar_State[playerid][sxCharPartColor][part] = color;
    return SXChar_Apply(playerid);
}

stock SXChar_PreviewPart(playerid, const material[], const texture[], color = 0xFFFFFFFF)
{
    return SX_SetPlayerPedTextureFor(playerid, playerid, material, texture, color);
}

stock SXChar_CancelPreview(playerid)
{
    return SX_SyncPlayerPedTextures(playerid, playerid);
}

stock SXChar_LoadState(playerid, skin, tone, const styles[], const texs[], const colors[], bool:apply = true)
{
    if (!SXChar_IsCustomSkin(skin)) skin = SXCHAR_SKIN_MALE;
    gSXChar_State[playerid][sxCharSkin] = skin;
    gSXChar_State[playerid][sxCharTone] = (tone < 1) ? 1 : tone;
    for (new i = 0; i < _:SXCHAR_PART_COUNT; i++) {
        gSXChar_State[playerid][sxCharPartStyle][E_SXCHAR_PART:i] = styles[i];
        gSXChar_State[playerid][sxCharPartTex][E_SXCHAR_PART:i] = texs[i];
        gSXChar_State[playerid][sxCharPartColor][E_SXCHAR_PART:i] = colors[i];
    }
    return apply ? SXChar_Apply(playerid) : 1;
}

stock SXChar_Clear(playerid)
{
    return SX_ClearPlayerPedTextures(playerid);
}
