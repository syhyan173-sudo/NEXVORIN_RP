#if defined _CUSTOM_CHAR_POLICE_INC
    #endinput
#endif
#define _CUSTOM_CHAR_POLICE_INC

static stock CustomChar_ApplyPoliceCorps(playerid, corps)
{
    new mat[36];
    for(new i = 1; i <= 4; i++)
    {
        format(mat, sizeof mat, "horizon_f_cop_torso%d", i);
        SX_ResetPlayerPedTexture(playerid, mat);
    }
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_pants1");
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_short1");
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_boot1");
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_boot2");
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat2");
    SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat3");
    for(new i = 1; i <= 3; i++)
    {
        format(mat, sizeof mat, "horizon_f_cop_vest%d", i);
        SX_ResetPlayerPedTexture(playerid, mat);
    }

    switch(corps)
    {
        case 1:
        {
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_torso4", "272/corps/goe/fantasy_f_cop_torso4.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_pants1", "272/corps/goe/fantasy_f_cop_pants1.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_boot2", "272/corps/goe/fantasy_f_cop_boot2.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_hat3", "272/corps/goe/fantasy_f_cop_hat3.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_vest2", "272/corps/goe/fantasy_f_cop_vest2.png");
        }
        case 2:
        {
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_torso3", "272/corps/psp/fantasy_f_cop_torso3.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_torso4", "272/corps/psp/fantasy_f_cop_torso4.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_pants1", "272/corps/psp/fantasy_f_cop_pants1.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_boot2", "272/corps/psp/fantasy_f_cop_boot2.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_vest1", "272/corps/psp/fantasy_f_cop_vest1.png");
        }
        case 3:
        {
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_torso1", "272/corps/training/fantasy_f_cop_torso1.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_torso3", "272/corps/training/fantasy_f_cop_torso3.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_short1", "272/corps/training/fantasy_f_cop_short1.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_boot1", "272/corps/training/fantasy_f_cop_boot1.png");
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_hat2", "272/corps/training/fantasy_f_cop_hat2.png");
        }
    }
    return 1;
}

stock CustomChar_ApplyPoliceUniform(playerid)
{
    new skin = gCustomChar[playerid][ccSkin];
    if(!CustomChar_IsPoliceSkin(skin))
        return 0;

    new bool:fem = CustomChar_IsFemaleSkin(skin);
    new g = fem ? 272 : 271;
    new mat[36], tex[64];

    SX_BeginPlayerPedBatch(playerid);

    if(fem && gCustomChar[playerid][ccCopCorps] > 0)
    {
        CustomChar_ApplyPoliceCorps(playerid, gCustomChar[playerid][ccCopCorps]);
        SX_CommitPlayerPedBatch(playerid, false);
        return 1;
    }

    for(new i = 1; i <= 4; i++)
    {
        format(mat, sizeof mat, fem ? "horizon_f_cop_torso%d" : "horizon_m_cop_torso%d", i);
        if(gCustomChar[playerid][ccCopShirtStyle] == i && gCustomChar[playerid][ccCopShirtTex] > 0)
        {
            format(tex, sizeof tex, "%d/tshirts/%d/%d.png", g, i, gCustomChar[playerid][ccCopShirtTex]);
            SX_SetPlayerPedTexture(playerid, mat, tex);
        }
        else
            SX_ResetPlayerPedTexture(playerid, mat);
    }

    new pMat[32], sMat[32];
    pMat = fem ? "horizon_f_cop_pants1" : "horizon_m_cop_pants1";
    sMat = fem ? "horizon_f_cop_short1" : "horizon_m_cop_short1";
    if(gCustomChar[playerid][ccCopPantsStyle] == 1 && gCustomChar[playerid][ccCopPantsTex] > 0)
    {
        format(tex, sizeof tex, "%d/pants/1/%d.png", g, gCustomChar[playerid][ccCopPantsTex]);
        SX_SetPlayerPedTexture(playerid, pMat, tex);
        SX_ResetPlayerPedTexture(playerid, sMat);
    }
    else if(gCustomChar[playerid][ccCopPantsStyle] == 2 && gCustomChar[playerid][ccCopPantsTex] > 0)
    {
        format(tex, sizeof tex, "%d/pants/2/%d.png", g, gCustomChar[playerid][ccCopPantsTex]);
        SX_SetPlayerPedTexture(playerid, sMat, tex);
        SX_ResetPlayerPedTexture(playerid, pMat);
    }
    else
    {
        SX_ResetPlayerPedTexture(playerid, pMat);
        SX_ResetPlayerPedTexture(playerid, sMat);
    }

    for(new i = 1; i <= 2; i++)
    {
        format(mat, sizeof mat, fem ? "horizon_f_cop_boot%d" : "horizon_m_cop_boot%d", i);
        if(gCustomChar[playerid][ccCopBoot] == i)
        {
            format(tex, sizeof tex, "%d/boot/%d/1.png", g, i);
            SX_SetPlayerPedTexture(playerid, mat, tex);
        }
        else
            SX_ResetPlayerPedTexture(playerid, mat);
    }

    if(fem)
    {
        if(gCustomChar[playerid][ccCopHatStyle] == 1 && gCustomChar[playerid][ccCopHatTex] > 0)
        {
            format(tex, sizeof tex, "272/hat/1/%d.png", gCustomChar[playerid][ccCopHatTex]);
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_hat2", tex);
            SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat3");
        }
        else if(gCustomChar[playerid][ccCopHatStyle] == 2 && gCustomChar[playerid][ccCopHatTex] > 0)
        {
            format(tex, sizeof tex, "272/hat/2/%d.png", gCustomChar[playerid][ccCopHatTex]);
            SX_SetPlayerPedTexture(playerid, "horizon_f_cop_hat3", tex);
            SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat2");
        }
        else
        {
            SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat2");
            SX_ResetPlayerPedTexture(playerid, "horizon_f_cop_hat3");
        }
    }
    else
    {
        for(new i = 1; i <= 3; i++)
        {
            format(mat, sizeof mat, "horizon_m_cop_hat%d", i);
            if(gCustomChar[playerid][ccCopHatStyle] == i && gCustomChar[playerid][ccCopHatTex] > 0)
            {
                format(tex, sizeof tex, "271/hat/%d/%d.png", i, gCustomChar[playerid][ccCopHatTex]);
                SX_SetPlayerPedTexture(playerid, mat, tex);
            }
            else
                SX_ResetPlayerPedTexture(playerid, mat);
        }
    }

    for(new i = 1; i <= 3; i++)
    {
        format(mat, sizeof mat, fem ? "horizon_f_cop_vest%d" : "horizon_m_cop_vest%d", i);
        if(gCustomChar[playerid][ccCopVestStyle] == i && gCustomChar[playerid][ccCopVestTex] > 0)
        {
            format(tex, sizeof tex, "%d/vest/%d/%d.png", g, i, gCustomChar[playerid][ccCopVestTex]);
            SX_SetPlayerPedTexture(playerid, mat, tex);
        }
        else
            SX_ResetPlayerPedTexture(playerid, mat);
    }

    if(!fem)
    {
        if(gCustomChar[playerid][ccCopBelt] > 0)
            SX_SetPlayerPedTexture(playerid, "horizon_m_cop_belt1", "271/belt/1/1.png");
        else
            SX_ResetPlayerPedTexture(playerid, "horizon_m_cop_belt1");
    }

    SX_CommitPlayerPedBatch(playerid, false);
    return 1;
}

stock CustomChar_ApplyPolicePart(playerid, partId, style, tex)
{
    if(partId != CUSTOMCHAR_PART_COP_CORPS)
        gCustomChar[playerid][ccCopCorps] = 0;

    switch(partId)
    {
        case CUSTOMCHAR_PART_COP_SHIRT:
        {
            gCustomChar[playerid][ccCopShirtStyle] = (tex > 0) ? style : 0;
            gCustomChar[playerid][ccCopShirtTex] = (tex > 0) ? tex : 1;
        }
        case CUSTOMCHAR_PART_COP_PANTS:
        {
            gCustomChar[playerid][ccCopPantsStyle] = (tex > 0) ? style : 0;
            gCustomChar[playerid][ccCopPantsTex] = (tex > 0) ? tex : 1;
        }
        case CUSTOMCHAR_PART_COP_BOOT:
        {
            gCustomChar[playerid][ccCopBoot] = (tex > 0) ? style : 0;
        }
        case CUSTOMCHAR_PART_COP_HAT:
        {
            gCustomChar[playerid][ccCopHatStyle] = (tex > 0) ? style : 0;
            gCustomChar[playerid][ccCopHatTex] = (tex > 0) ? tex : 1;
        }
        case CUSTOMCHAR_PART_COP_VEST:
        {
            gCustomChar[playerid][ccCopVestStyle] = (tex > 0) ? style : 0;
            gCustomChar[playerid][ccCopVestTex] = (tex > 0) ? tex : 1;
        }
        case CUSTOMCHAR_PART_COP_BELT:
        {
            gCustomChar[playerid][ccCopBelt] = (tex > 0) ? 1 : 0;
        }
        case CUSTOMCHAR_PART_COP_CORPS:
        {
            gCustomChar[playerid][ccCopCorps] = (style >= 0 && style <= 3) ? style : 0;
        }
        default: return 0;
    }

    return CustomChar_ApplyPoliceUniform(playerid);
}
