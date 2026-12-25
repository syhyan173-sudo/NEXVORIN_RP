
new Male_Skin[] = {1, 2, 3, 4, 5, 6, 7, 8, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 33, 34, 35, 36, 37, 42, 43, 44, 45, 46, 47, 48, 49, 50, 
    51, 52, 57, 58, 59, 60, 61, 62, 66, 67, 68, 72, 73, 78, 79, 80, 81, 82, 83, 84, 86, 94, 95, 96, 97, 98, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 
    110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 132, 133, 134, 135, 136, 137, 142, 143, 144, 146, 147, 149, 153, 154, 155, 
    156, 158, 159, 160, 161, 162, 167, 168, 170, 171, 173, 174, 175, 176, 177, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 200, 202, 203, 204, 206, 208, 
    209, 210, 212, 213, 217, 220, 221, 222, 223, 228, 229, 230, 234, 235, 236, 239, 240, 241, 242, 247, 248, 249, 250, 253, 254, 255, 258, 259, 260, 261, 262, 264, 268, 
    269, 270, 271, 272, 273, 289, 290, 291, 292, 293, 294, 295, 296, 297, 299, 303, 304, 305};

new Female_Skin[] = {9, 10, 11, 12, 13, 31, 38, 39, 40, 41, 53, 54, 55, 56, 63, 64, 65, 69, 75, 76, 77, 85, 88, 89, 90, 91, 93, 129, 130, 131, 138, 140, 141, 145, 148, 
    150, 151, 152, 157, 169, 178, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 201, 205, 207, 211, 214, 215, 216, 219, 224, 225, 226, 231, 232, 233, 237, 238, 243, 244, 
    245, 246, 251, 256, 257, 263, 298};

new Hat_Model[] = {1254, 19517, 19516, 19274, 19518, 19519, 19077, 18640, 1598, 19200, 19141, 18964, 18965, 18966, 19320, 18895, 18901, 18979, 19136, 18978, 18953, 18954, 18961, 18893, 18910, 19114, 19115, 19116, 
    18645, 18977, 19100, 19099, 18897, 18947, 18969, 19137, 18944, 18945, 19068, 18951, 18962, 19066, 19064, 19065, 19528, 19069, 19096, 19098, 18968, 18935, 18934, 18933, 18929, 18926, 18973, 18972, 18971,
    19488, 18967, 18927, 18932, 18950, 18928, 18948, 18946, 18930, 18931, 18949, 2053, 2052, 2054, 19521, 19161, 19520, 19553, 19487, 19352, 19331, 19330, 19558, 19162, 19067, 19160, 18638,
    18639, 19093, 19094, 19095, 19097, 19113, 18891, 18892, 18893, 18896, 18898, 18900, 18902, 18904, 18906, 18907, 18908, 19423, 19424, 18975, 19421, 
    18941, 18942, 18943, 19422, 19163, 18894, 19107, 19106, 18976, 18957, 18903, 18952, 18899, 18636, 19801, 19579};

new Glasses_Model[] = {19085, 19025, 19026, 19031, 19028, 19023, 19010, 19024, 19138, 19007, 19035, 19034, 19033, 19032, 19030, 19029, 19027, 19006, 19014, 19008, 19009, 19011, 19012, 19021, 19013, 19015, 19016, 19017, 19018, 
    19019, 19020, 19139, 19140};

new Accessories_Model[] = {954, 19626, 19054, 19055, 19057, 19058, 19056, 18632, 1485, 902, 19092, 19773, 19555, 19556, 19348, 18634, 18637, 18641, 19777, 1242, 19515, 19904, 19142, 11712, 19847, 19341, 19343, 19344, 19345, 19527, 19578, 
    19590, 2803, 19591, 19039, 19043, 325, 19319, 19317, 19318, 19625, 19038, 19036, 18919, 18912, 18913, 18914, 18915, 18916, 18917, 18918, 18911, 18920, 18974, 19472, 11704, 19037, 19557, 19942, 367, 19623, 336, 
    334, 2045, 321, 322, 19086, 18633, 19079, 339, 18635, 19631, 18642, 19347, 18875, 19627, 18644, 19610, 337, 19622, 19878, 18749, 1608, 19315, 1609, 19833};

new Bag_Model[] = {1279, 19559, 11745, 2919, 1550, 371, 19624, 1210, 11738, 3026};


#define CLOTH_PRICE_SKIN    200
#define CLOTH_PRICE_ITEM    100

GetClothMax(playerid, type)
{
    switch(type)
    {
        case CLOTH_SKIN:  return (AccountData[playerid][pGender] == 1) ? sizeof(Male_Skin) : sizeof(Female_Skin);
        case CLOTH_TOYS:  return sizeof(Accessories_Model);
        case CLOTH_HAT:   return sizeof(Hat_Model);
        case CLOTH_TAS:   return sizeof(Bag_Model);
        case CLOTH_GLASS: return sizeof(Glasses_Model);
    }
    return 0;
}

ClothesShop_GetPrice(type)
{
    return (type == CLOTH_SKIN) ? CLOTH_PRICE_SKIN : CLOTH_PRICE_ITEM;
}

ClothesShop_GetModel(playerid, type, index)
{
    switch(type)
    {
        case CLOTH_SKIN:  return (AccountData[playerid][pGender] == 1) ? Male_Skin[index] : Female_Skin[index];
        case CLOTH_TOYS:  return Accessories_Model[index];
        case CLOTH_HAT:   return Hat_Model[index];
        case CLOTH_TAS:   return Bag_Model[index];
        case CLOTH_GLASS: return Glasses_Model[index];
    }
    return 0;
}

ClothesShop_SetCamera(playerid)
{
    static Float:X, Float:Y, Float:Z;
    GetPlayerPos(playerid, X, Y, Z);

    SetPlayerCameraPos(playerid, X, Y + 2.5, Z - 0.25);
    SetPlayerCameraLookAt(playerid, X, Y - 1.0, Z + 0.15);
    SetPlayerFacingAngle(playerid, 357.9849);
    return 1;
}

ClothesShop_Preview(playerid, type, index)
{
    switch(type)
    {
        case CLOTH_SKIN:
        {
            SetPlayerSkin(playerid, ClothesShop_GetModel(playerid, type, index));
        }
        case CLOTH_TOYS:
        {
            RemovePlayerAttachedObject(playerid, 2);
            SetPlayerAttachedObject(playerid, 9, Accessories_Model[index], 2, -0.392, 0.362, 0.000, 0.000, 0.000, 0.000, 1.000, 1.000, 1.000);
        }
        case CLOTH_HAT:
        {
            RemovePlayerAttachedObject(playerid, 0);
            SetPlayerAttachedObject(playerid, 9, Hat_Model[index], 2, 0.356, 0.005, -0.004, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
        }
        case CLOTH_TAS:
        {
            RemovePlayerAttachedObject(playerid, 3);
            SetPlayerAttachedObject(playerid, 9, Bag_Model[index], 1, -0.392, 0.362, 0.000, 0.000, 0.000, 0.000, 1.000, 1.000, 1.000);
        }
        case CLOTH_GLASS:
        {
            RemovePlayerAttachedObject(playerid, 1);
            SetPlayerAttachedObject(playerid, 9, Glasses_Model[index], 1, -0.392, 0.362, 0.000, 0.000, 0.000, 0.000, 1.000, 1.000, 1.000);
        }
    }
    return 1;
}

ClothesShop_ResetPreview(playerid)
{
    RemovePlayerAttachedObject(playerid, 9);
    SetPlayerSkin(playerid, AccountData[playerid][pSkin]);
    return 1;
}

ClothesShop_SaveToy(playerid, slot)
{
    new cols[640], query[1024];

    format(cols, sizeof(cols),
        "`Slot%d_Model` = %d, `Slot%d_Bone` = %d, `Slot%d_XPos` = '%.3f', `Slot%d_YPos` = '%.3f', `Slot%d_ZPos` = '%.3f', `Slot%d_XRot` = '%.3f', `Slot%d_YRot` = '%.3f', `Slot%d_ZRot` = '%.3f', `Slot%d_XScale` = '%.3f', `Slot%d_YScale` = '%.3f', `Slot%d_ZScale` = '%.3f'",
        slot, pToys[playerid][slot][toy_model],
        slot, pToys[playerid][slot][toy_bone],
        slot, pToys[playerid][slot][toy_x],
        slot, pToys[playerid][slot][toy_y],
        slot, pToys[playerid][slot][toy_z],
        slot, pToys[playerid][slot][toy_rx],
        slot, pToys[playerid][slot][toy_ry],
        slot, pToys[playerid][slot][toy_rz],
        slot, pToys[playerid][slot][toy_sx],
        slot, pToys[playerid][slot][toy_sy],
        slot, pToys[playerid][slot][toy_sz]);

    if(!AccountData[playerid][pIsToyInsertedOnMysql])
    {
        mysql_format(g_SQL, query, sizeof(query),
            "INSERT INTO `player_toys` SET `Owner` = '%e', %s", AccountData[playerid][pName], cols);
        mysql_pquery(g_SQL, query);

        AccountData[playerid][pIsToyInsertedOnMysql] = true;
    }
    else
    {
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `player_toys` SET %s WHERE `Owner` = '%e'", cols, AccountData[playerid][pName]);
        mysql_pquery(g_SQL, query);
    }
    return 1;
}

ClothesShop_StoreToy(playerid, slot, model, bone)
{
    pToys[playerid][slot][toy_model] = model;
    pToys[playerid][slot][toy_bone] = bone;
    pToys[playerid][slot][toy_x] = 0.2;
    pToys[playerid][slot][toy_y] = 0.0;
    pToys[playerid][slot][toy_z] = 0.0;
    pToys[playerid][slot][toy_rx] = 0.0;
    pToys[playerid][slot][toy_ry] = 0.0;
    pToys[playerid][slot][toy_rz] = 0.0;
    pToys[playerid][slot][toy_sx] = 1.0;
    pToys[playerid][slot][toy_sy] = 1.0;
    pToys[playerid][slot][toy_sz] = 1.0;

    return ClothesShop_SaveToy(playerid, slot);
}

ClothesShop_Purchase(playerid, type, index)
{
    if(index < 0 || index >= GetClothMax(playerid, type))
        return 0;

    new price = ClothesShop_GetPrice(type);

    if(AccountData[playerid][pMoney] < price)
    {
        ShowTDN(playerid, NOTIFICATION_ERROR, sprintf("Uang tidak mencukupi ($%d)", price));
        return 0;
    }

    TakePlayerMoneyEx(playerid, price);

    switch(type)
    {
        case CLOTH_SKIN:
        {
            new model = ClothesShop_GetModel(playerid, type, index);

            AccountData[playerid][pSkin] = model;
            SetPlayerSkin(playerid, model);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda membeli Skin seharga ~g~$%d", price));
        }
        case CLOTH_TOYS:
        {
            new model = Accessories_Model[index];

            SetPlayerAttachedObject(playerid, 2, model, 1, 0.3, 0.5, 0.0, 90.0, 90.0, 0.0, 1.0, 1.0, 1.0, 0, 0);
            ClothesShop_StoreToy(playerid, 2, model, 1);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda membeli Aksesoris seharga ~g~$%d", price));
        }
        case CLOTH_HAT:
        {
            new model = Hat_Model[index];

            SetPlayerAttachedObject(playerid, 0, model, 1, 0.3, 0.5, 0.0, 90.0, 90.0, 0.0, 1.0, 1.0, 1.0, 0, 0);
            ClothesShop_StoreToy(playerid, 2, model, 1);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda membeli Topi seharga ~g~$%d", price));
        }
        case CLOTH_TAS:
        {
            new model = Bag_Model[index];

            if(index == 2)
                SetPlayerAttachedObject(playerid, 3, model, 1, 0.3, 0.5, 0.0, 90.0, 90.0, 0.0, 0.60, 0.40, 0.25, 0, 0);
            else
                SetPlayerAttachedObject(playerid, 3, model, 1, 0.3, 0.5, 0.0, 90.0, 90.0, 0.0, 1.0, 1.0, 1.0, 0, 0);

            ClothesShop_StoreToy(playerid, 3, model, 1);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda membeli Tas seharga ~g~$%d", price));
        }
        case CLOTH_GLASS:
        {
            new model = Glasses_Model[index];

            SetPlayerAttachedObject(playerid, 1, model, 2, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 0, 0);
            ClothesShop_StoreToy(playerid, 1, model, 2);
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda membeli Kacamata seharga ~g~$%d", price));
        }
    }

    RemovePlayerAttachedObject(playerid, 9);
    ApplyAnimation(playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0, SYNC_ALL);
    return 1;
}
