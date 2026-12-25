#include <YSI_Coding/y_hooks>

#define MAX_LEXIT 1000

new 
    STREAMER_TAG_CP:CarDealerCP,

    STREAMER_TAG_CP:AsuransiCP,

    STREAMER_TAG_AREA:RPSchoolZone,
    STREAMER_TAG_OBJECT:RPSchoolText,

    //bool:g_TailorRightOpen,

    STREAMER_TAG_OBJECT:BankVault,
    STREAMER_TAG_3D_TEXT_LABEL:BankRobStatusLabel,

    STREAMER_TAG_3D_TEXT_LABEL:g_FarmerLabel,
    STREAMER_TAG_3D_TEXT_LABEL:g_ComponentLabel,


    STREAMER_TAG_AREA:AirportGreenZone,

    STREAMER_TAG_AREA:FarmingZone1,
    STREAMER_TAG_AREA:FarmingZone2,
    STREAMER_TAG_AREA:FarmingZone3,
    STREAMER_TAG_AREA:FarmingFruitZone,

    STREAMER_TAG_AREA:AreaSantaiZone,
    STREAMER_TAG_AREA:KonserMusicZone,
    STREAMER_TAG_AREA:PDCMusicZone,

    STREAMER_TAG_AREA:Miner_TakeStoneArea[sizeof(__g_MinerTakeStone)],
    STREAMER_TAG_AREA:Miner_WashStoneArea,
    STREAMER_TAG_AREA:Miner_SmeltStoneArea,

    STREAMER_TAG_AREA:Butcher_TakeChickArea,
    STREAMER_TAG_AREA:Butcher_CutChickArea,
    STREAMER_TAG_AREA:Butcher_PackChickArea,

    STREAMER_TAG_AREA:Oilman_TakeOilArea[sizeof(__g_OilTakePos)],
    STREAMER_TAG_AREA:Oilman_MixingOilArea[sizeof(__g_OilMixingPos)],
    STREAMER_TAG_AREA:Oilman_RefinedArea,

    STREAMER_TAG_AREA:Fisherman_TakeFish,
    STREAMER_TAG_CP:Fisherman_BoatCP,

    STREAMER_TAG_CP:PelautStartLV,
    STREAMER_TAG_CP:PelautStartLS,

    STREAMER_TAG_AREA:Porter_StartArea,

    STREAMER_TAG_AREA:LumberCutLogArea[sizeof(__g_CutLog)],
    STREAMER_TAG_AREA:LumberPackArea[sizeof(__g_PackLog)],

    STREAMER_TAG_AREA:MilkerProcessArea[sizeof(__g_MilkProcessPos)],

    STREAMER_TAG_AREA:Penjahit_TakeWoolArea,
    STREAMER_TAG_AREA:PenjahitFabricArea[sizeof(__g_MakeFabric)],
    STREAMER_TAG_AREA:PenjahitJahitArea[sizeof(__g_MakeClothes)],

    STREAMER_TAG_OBJECT:LSPDAcademyGate,
    bool:g_LSPDAcademyGateOpened,

    bool:g_DisnakerDoorOpened,
    STREAMER_TAG_AREA:DisnakerDoorSensor,
    STREAMER_TAG_OBJECT:DisnakerDoor[2],

    bool:g_PutriDeliDoorOpened,
    STREAMER_TAG_AREA:PutriDeliDoorSensor,
    STREAMER_TAG_OBJECT:PutriDeliDoor[2],
    
    bool:g_SriMersingFDoorOpened,
    STREAMER_TAG_AREA:SriMersingFDoorSensor,
    bool:g_SriMersingBDoorOpened,
    STREAMER_TAG_AREA:SriMersingBDoorSensor,
    STREAMER_TAG_OBJECT:SriMersingDoor[4],
    
    bool:g_sBoxDoorOpened,
    STREAMER_TAG_AREA:sBoxDoorSensor,
    STREAMER_TAG_OBJECT:sBoxDoor[2],
    
    bool:g_PenjahitDoorOpened,
    STREAMER_TAG_AREA:PenjahitDoorSensor,
    STREAMER_TAG_OBJECT:PenjahitDoor[2],

    bool:g_RSLeftDoorOpened,
    bool:g_RSRightDoorOpened,
    bool:g_RSBackDoorOpened,
    STREAMER_TAG_AREA:RSLeftDoorSensor,
    STREAMER_TAG_AREA:RSRightDoorSensor,
    STREAMER_TAG_AREA:RSBackDoorSensor,
    STREAMER_TAG_OBJECT:RSDoor[6],
    
    STREAMER_TAG_AREA:EMS_BedPos[sizeof(__g_BedPos)];

//iterators
new 
    Iterator:PeLabelExit<MAX_LEXIT>;

new STREAMER_TAG_3D_TEXT_LABEL:PlayerLabelExit[MAX_LEXIT];

new Float:__g_GasPumpLoc[][3] =
{
    {-1826.1365,135.4456,15.3093},
    {-1827.3057,135.3554,15.3093},
    {1942.0054,-1775.6212,13.3906},
    {1941.9496,-1773.2562,13.3906},
    {1938.9218,-1773.2375,13.3828},
    {1939.0602,-1775.5587,13.3906},
    {656.7482,-570.3331,16.3359},
    {656.7169,-559.6761,16.3359},
    {654.5762,-559.7827,16.3359},
    {654.6103,-570.4913,16.3359},
    {-1610.1063,-2720.4148,48.5391},
    {-1611.0909,-2721.6318,48.5391},
    {-1607.7657,-2717.2554,48.5391},
    {-1606.8579,-2715.9397,48.5391},
    {-1604.4913,-2712.8027,48.5335},
    {-1603.5839,-2711.5012,48.5335},
    {-1601.1996,-2708.3735,48.5391},
    {-1600.2355,-2707.1313,48.5391},
    {-2247.3862,-2559.3633,31.9219},
    {-2245.9978,-2560.0300,31.9219},
    {-2242.4219,-2561.9707,31.9219},
    {-2241.0112,-2562.6003,31.9219},
    {-97.9221,-1173.3942,2.3911},
    {-96.1238,-1174.0770,2.3387},
    {-90.9591,-1176.2719,2.1795},
    {-89.2355,-1176.9580,2.1280},
    {-84.3961,-1165.3840,2.2380},
    {-86.0244,-1164.5387,2.2369},
    {-91.1845,-1162.1592,2.2460},
    {-92.9578,-1161.4288,2.2119},
    {1379.4380,459.7512,19.9839},
    {1383.9420,457.9529,19.9986},
    {1380.1157,461.5264,20.0623},
    {1384.5535,459.4971,20.0624},
    {-2409.3193,970.9178,45.3016},
    {-2409.3760,976.2313,45.2969},
    {-2409.4150,981.6394,45.2969},
    {-2412.4526,981.4411,45.2969},
    {-2412.5876,976.2273,45.2969},
    {-2412.4958,970.7640,45.2969},
    {-1664.6053,416.0013,7.1797},
    {-1669.0374,411.6378,7.1797},
    {-1674.3929,406.3891,7.1797},
    {-1678.4847,402.2149,7.1797},
    {-1680.3030,403.9763,7.1797},
    {-1676.1698,408.1084,7.1797},
    {-1670.6017,413.2598,7.1797},
    {-1666.5291,417.8644,7.1797},
    {-1671.3170,422.6615,7.1797},
    {-1675.6462,418.2252,7.1797},
    {-1680.9011,412.9570,7.1797},
    {-1685.1774,408.8246,7.1797},
    {-1686.8708,410.6203,7.1797},
    {-1682.8536,414.6105,7.1797},
    {-1677.5645,420.0285,7.1797},
    {-1673.0499,424.3636,7.1797},
    {2120.7734,926.5634,10.8203},
    {2114.8333,926.6227,10.8203},
    {2109.0239,926.7670,10.8203},
    {2109.0750,924.2640,10.8203},
    {2114.9360,924.4465,10.8203},
    {2120.8613,924.5010,10.8203},
    {2120.6921,915.7863,10.8203},
    {2114.8677,915.8232,10.8203},
    {2109.0171,915.7261,10.8203},
    {2109.0386,913.3179,10.8203},
    {2114.8779,913.5323,10.8203},
    {2120.8533,913.5173,10.8203},
    {-2025.4119,156.7410,28.8359},
    {-2027.7198,156.7926,28.8359},
    {-737.1257,2743.6580,47.3266},
    {-737.0552,2745.9063,47.3266},
    {75.1046,1218.8502,18.8221},
    {72.4562,1219.6635,18.8183},
    {69.2709,1220.4227,18.8064},
    {66.5878,1221.2931,18.8199},
    {602.9976,1707.8370,7.0922},
    {603.9360,1706.6132,7.0922},
    {606.3970,1703.0121,7.0995},
    {607.3939,1701.4779,7.0922},
    {609.7972,1698.0864,7.0922},
    {610.8420,1696.3627,7.0922},
    {613.2617,1693.1293,7.0922},
    {614.1649,1691.5063,7.0922},
    {616.6318,1688.2274,7.0922},
    {617.7126,1686.6324,7.0922},
    {620.0844,1683.2865,7.0922},
    {621.1713,1681.5356,7.0922},
    {623.5208,1678.4962,7.0922},
    {624.4994,1676.9287,7.0922},
    {1008.8644,-937.3472,42.2797},
    {1006.1509,-937.7299,42.2797},
    {1001.8756,-938.3301,42.2797},
    {999.0380,-938.7355,42.2797},
    {998.6432,-936.3448,42.2797},
    {1001.5916,-935.9311,42.2797},
    {1005.7913,-935.3421,42.2797},
    {1008.5472,-934.9543,42.2797},
    {54.4710,-306.5020,1.6403},
    {54.4650,-312.1057,1.6404},
    {52.1974,-312.1374,1.6975},
    {52.1975,-306.5461,1.6975},
    {2645.2563,1100.3795,10.9609},
    {2639.9265,1100.3806,10.9609},
    {2634.6191,1100.3649,10.9609},
    {2634.6296,1111.1655,10.9609},
    {2639.8420,1111.1700,10.9609},
    {2645.2461,1111.1698,10.9609},
    {-1465.0095,1861.3320,32.6398},
    {-1477.6851,1860.5088,32.6328},
    {-1477.9027,1868.0790,32.6398},
    {-1465.4794,1869.0483,32.6328},
    {-1326.8601,2686.3557,50.0625},
    {-1327.2151,2684.8340,50.0625},
    {-1327.7240,2681.0122,50.0625},
    {-1327.9141,2679.3386,50.0625},
    {-1328.5188,2675.6401,50.0625},
    {-1328.7196,2673.9390,50.0625},
    {-1329.0305,2670.2429,50.0625},
    {-1329.3096,2668.3770,50.0625},
    {1590.3710,2205.6401,10.8203},
    {1596.0963,2205.6367,10.8203},
    {1601.9835,2205.6438,10.8203},
    {1601.9976,2203.3682,10.8203},
    {1596.1243,2203.3672,10.8203},
    {1590.3240,2203.3638,10.8203},
    {1590.3799,2194.8335,10.8203},
    {1596.1210,2194.8337,10.8203},
    {1602.0131,2194.8367,10.8203},
    {1602.0011,2192.5652,10.8203},
    {1596.1174,2192.5640,10.8203},
    {1590.3502,2192.5615,10.8203}
};

new STREAMER_TAG_AREA:GasPumpArea[sizeof(__g_GasPumpLoc)];
forward GasPumpShowHint(playerid);
/*
new Float:BennysLVAreaPoints[] = {
    -59.1268,-1124.2974,
    -57.8042,-1119.2799,
    -36.8368,-1127.6652
};*/

new Float:AirportGreenZonePoints[] = {
    1807.6920,-2231.0347,
    1807.6720,-2342.1152,
    1359.0895,-2368.6873,
    1361.4047,-2204.0667
};

new Float:FarmingZone1Points[] = {
    -326.5422,-1312.5914,
    -267.7631,-1310.5787,
    -210.7340,-1308.5919,
    -160.8558,-1299.2610,
    -163.7526,-1330.4385,
    -163.4685,-1342.3496,
    -164.2732,-1368.0691,
    -162.9311,-1392.5737,
    -158.6863,-1416.4041,
    -273.7257,-1433.4932,
    -333.5458,-1433.8040,
    -328.5420,-1374.7395,
    -324.6108,-1345.8428,
    -326.5422,-1312.5914
};

new Float:FarmingZone2Points[] = {
    -336.1881,-1465.8601,
    -274.1329,-1465.8363,
    -242.0341,-1465.9004,
    -210.8846,-1465.7716,
    -210.8239,-1496.3890,
    -210.8122,-1559.4760,
    -273.1469,-1559.6786,
    -305.0318,-1559.7067,
    -333.4580,-1560.8357,
    -338.0981,-1529.1604,
    -338.3006,-1493.3085
};

new Float:FarmingZone3Points[] = {
    -400.4246,-1401.1951,
    -371.7427,-1380.1797,
    -363.0264,-1351.9346,
    -352.5082,-1321.4351,
    -346.8655,-1291.3608,
    -340.6685,-1262.0256,
    -360.4930,-1265.7692,
    -406.6977,-1273.4542,
    -435.5148,-1278.0302,
    -467.6897,-1286.8334,
    -500.2994,-1288.1132,
    -529.2067,-1286.4628,
    -560.7270,-1286.7174,
    -592.1779,-1286.7192,
    -592.2961,-1319.0254,
    -592.2871,-1348.1022,
    -592.2476,-1365.1831,
    -592.2761,-1380.3379,
    -592.2804,-1410.3859,
    -553.5673,-1441.0657,
    -529.2413,-1423.7784,
    -504.7486,-1413.7004,
    -482.6187,-1411.1017,
    -461.8249,-1409.1080,
    -442.4775,-1406.7712,
    -420.3277,-1403.7703
};

new Float:FarmingFruitPoints[] = {
    -277.3616,-1003.1321,
    -245.6616,-971.7176,
    -230.1860,-951.7639,
    -248.0340,-934.8511,
    -277.3081,-908.6822,
    -293.7511,-892.7662,
    -310.8699,-910.7489,
    -331.3307,-931.0640,
    -340.3831,-940.1583,
    -316.2074,-964.5222,
    -300.1815,-980.6424
};

new Float:AreaSantaiZonePoints[] = {
    434.9454,-1975.3125,
    380.6761,-1975.1884,
    380.9133,-1932.6625,
    389.2097,-1932.4968,
    389.2099,-1912.8756,
    435.1371,-1913.0262
};

new Float:KonserZoneMusic[] = {
    1037.8229,-1937.4438,
    1035.2466,-1844.9012,
    990.8073,-1835.3180,
    901.3717,-1819.2495,
    890.7999,-1952.9771
};

new Float:PDCZoneMusic[] = {
    624.9281,-1815.9751,
    618.2664,-1948.4258,
    678.2966,-1938.2852,
    682.3563,-1811.6625
};


forward ResetLabelExit(LabelExit);
public ResetLabelExit(LabelExit)
{
    if(DestroyDynamic3DTextLabel(PlayerLabelExit[LabelExit]))
        PlayerLabelExit[LabelExit] = STREAMER_TAG_3D_TEXT_LABEL: INVALID_STREAMER_ID;
    Iter_Remove(PeLabelExit, LabelExit);
    return 1;
}

static bool:IsFactionItemValid(slot)
{
    new bool:itemExists = false;
    for(new i = 0; i < sizeof(g_aInventoryItems); i++) 
    {
        if(!strcmp(FactionBrankas[slot][factionBrankasTemp], g_aInventoryItems[i][e_InventoryItem], true)) {
            itemExists = true;
            break;
        }
 
    }
 
    if(!itemExists) 
    {
        FactionBrankas[slot][factionBrankasExists] = false;
        FactionBrankas[slot][factionBrankasModel] = 0;
        FactionBrankas[slot][factionBrankasQuant] = 0;
        FactionBrankas[slot][factionBrankasFID] = FACTION_NONE;
 
        FactionBrankas[slot][factionBrankasTemp][0] = EOS;
 
        static invstr[555];
        mysql_format(g_SQL, invstr, sizeof(invstr), "DELETE FROM `faction_brankas` WHERE `ID`=%d", FactionBrankas[slot][factionBrankasID]);
        mysql_pquery(g_SQL, invstr);
    }
 
    return itemExists;
}

forward LoadFactionBrankas();
public LoadFactionBrankas()
{
    if(cache_num_rows() > 0)
    {
        new totalInvalidItems = 0;
        for(new x; x < cache_num_rows(); x++)
        {
            if(!FactionBrankas[x][factionBrankasExists])
            {
                FactionBrankas[x][factionBrankasExists] = true;
                cache_get_value_name_int(x, "ID", FactionBrankas[x][factionBrankasID]);
                cache_get_value_name_int(x, "FID", FactionBrankas[x][factionBrankasFID]);
                cache_get_value_name(x, "Item", FactionBrankas[x][factionBrankasTemp]);
                cache_get_value_name_int(x, "Model", FactionBrankas[x][factionBrankasModel]);
                cache_get_value_name_int(x, "Quantity", FactionBrankas[x][factionBrankasQuant]);

                if(!IsFactionItemValid(x)) 
                {
                    totalInvalidItems++;
                }
            }
        }
    }
    return 1;
}

forward LoadServerStuffs();
public LoadServerStuffs()
{
    cache_get_value_name_int(0, "rusunreset", RusunExpired);
    cache_get_value_name_int(0, "taxtiming", FactBadTaxTime);
    cache_get_value_name_int(0, "polisimoneyvault", PolisiMoneyVault);
    cache_get_value_name_int(0, "emsmoneyvault", EMSMoneyVault);
    cache_get_value_name_int(0, "putridelimoneyvault", PutrideliMoneyVault);
    cache_get_value_name_int(0, "pemermoneyvault", PemerMoneyVault);
    cache_get_value_name_int(0, "bennysmoneyvault", BennysMoneyVault);
    cache_get_value_name_int(0, "ubermoneyvault", UberMoneyVault);
    cache_get_value_name_int(0, "dinarbucksmoneyvault", DinarbucksMoneyVault);
    cache_get_value_name_int(0, "fox11moneyvault", Fox11MoneyVault);
    cache_get_value_name_int(0, "automaxmoneyvault", AutomaxMoneyVault);
    cache_get_value_name_int(0, "handovermoneyvault", HandoverMoneyVault);
    cache_get_value_name_int(0, "srimersingmoneyvault", SriMersingMoneyVault);
    cache_get_value_name_int(0, "texaschickenmoneyvault", TexasChickenMoneyVault);
    
    printf("[Stuffs] Server Stuff berhasil dimuat...");
    return 1;
}

hook OnGameModeInit()
{
    static sxtsw, jjhs[512];
    sxtsw = CreateDynamicObject(18766, 698.091186, 905.486694, -37.313617, 0.000000, 90.000000, 119.799972, 0, 0, -1, 200.00, 200.00); 
    SetDynamicObjectMaterial(sxtsw, 0, 17079, "cuntwland", "stones256", 0x00000000);
    CreateDynamicObject(1497, 696.468688, 907.318908, -39.027435, -0.000013, 0.000007, -59.999977, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(1497, 697.973876, 904.711914, -39.027435, 0.000013, -0.000007, 119.999954, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(19834, 697.495300, 905.317260, -37.765472, 0.000000, -63.199966, 119.999961, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(1228, 693.077575, 906.369140, -39.921718, -5.199998, 0.000000, 90.000000, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(1228, 692.261718, 909.421203, -40.046817, -5.199998, 0.000000, 43.899993, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(1228, 696.637329, 902.800964, -39.556652, -0.299998, 0.000000, 360.000000, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(1238, 692.571472, 907.688476, -40.044639, -4.299999, -7.099998, 0.000000, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(3461, 698.653930, 902.139709, -37.519275, 0.000000, 0.000000, 0.000000, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(3577, 697.045410, 897.784423, -39.162036, 0.000000, -4.000000, 0.000000, 0, 0, -1, 200.00, 200.00); 
    CreateDynamicObject(19967, 698.320739, 904.038024, -40.069160, 0.000000, 0.000000, 300.000000, 0, 0, -1, 200.00, 200.00); 
    
    RPSchoolZone = CreateDynamicSphere(1054.6622,2445.7090,301.5000, 100.00, 256, 0, -1);

    RPSchoolText = CreateDynamicObject(4735, 1035.140502, 2457.628662, 307.712280, 0.000000, 0.000000, 90.699989, 256, 0, -1, 200.00, 200.00); 
    SetDynamicObjectMaterial(RPSchoolText, 0, 10765, "airportgnd_sfse", "black64", 0x00000000);
    SetDynamicObjectMaterialText(RPSchoolText, 0, "Roleplay School\nJum'at, 09 Juli 2021\nBersama Minimalst - mhyunata", 120, "Arial", 15, 1, 0xFFFFFFFF, 0x00000000, 1);

    CreateDynamicPickup(1239, 23, 2238.5657,1595.6613,1019.3632, 777, 1, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Chip Purchasing Counter]\n"WHITE"Gunakan "YELLOW"'/buychip' "WHITE"untuk membeli chip casino", Y_CYAN, 2238.5657,1595.6613,1019.3632+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 777, 1, -1, 10.00, -1, 0);
    
    CreateDynamicPickup(1239, 23, 2231.1189,1595.9353,1019.3696, 777, 1, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Redeeming]\n"WHITE"Gunakan "YELLOW"'/redeemchip' "WHITE"untuk menukar chip casino", Y_CYAN, 2231.1189,1595.9353,1019.3696+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 777, 1, -1, 10.00, -1, 0);

    g_SriMersingFDoorOpened = false;
    SriMersingFDoorSensor = CreateDynamicSphere(-310.8187,1303.3573,54.7098, 4.25, 0, 0, -1);
    SriMersingDoor[0] = CreateDynamicObject(1569, -312.357177, 1302.924804, 53.688583, 0.000000, 0.000082, 0.000000, 0, 0, -1, 200.00, 200.00); // dkanan
    SriMersingDoor[1] = CreateDynamicObject(1569, -309.357238, 1302.944824, 53.688583, 0.000000, -0.000082, 179.999496, 0, 0, -1, 200.00, 200.00); // dkiri
    
    g_sBoxDoorOpened = false;
    sBoxDoorSensor = CreateDynamicSphere(442.4587,-1807.7310,6.1309, 4.25, 0, 0, -1);
    sBoxDoor[0] = CreateDynamicObject(3089, 442.841583, -1809.264404, 6.447765, 0.000000, 0.000000, 90.000000, 0, 0, -1, 200.0, 200.0); // kanan tutup
    SetDynamicObjectMaterial(sBoxDoor[0], 0, 14581, "ab_mafiasuitea", "barbersmir1", 0x00000000);
    SetDynamicObjectMaterial(sBoxDoor[0], 1, 10765, "airportgnd_sfse", "black64", 0x00000000);
    SetDynamicObjectMaterial(sBoxDoor[0], 2, 10765, "airportgnd_sfse", "white", 0x00000000);
    sBoxDoor[1] = CreateDynamicObject(3089, 442.841583, -1806.294311, 6.447765, 0.000000, 0.000000, 270.000000, 0, 0, -1, 200.0, 200.0); // kiri tutup
    SetDynamicObjectMaterial(sBoxDoor[1], 0, 14581, "ab_mafiasuitea", "barbersmir1", 0x00000000);
    SetDynamicObjectMaterial(sBoxDoor[1], 1, 10765, "airportgnd_sfse", "black64", 0x00000000);
    SetDynamicObjectMaterial(sBoxDoor[1], 2, 10765, "airportgnd_sfse", "white", 0x00000000);
    
    g_PenjahitDoorOpened = false;
    PenjahitDoorSensor = CreateDynamicSphere(2530.3674,2027.4543,11.1719, 4.25, 0, 0, -1);
    PenjahitDoor[0] = CreateDynamicObject(1569, 2530.833740, 2025.922119, 10.170944, 0.000082, 0.000000, 91.499748, 0, 0, -1, 200.00, 200.00); // kanan close
    PenjahitDoor[1] = CreateDynamicObject(1569, 2530.744873, 2028.920654, 10.170944, -0.000082, 0.000000, -88.499748, 0, 0, -1, 200.00, 200.00); // kiri close

    g_RSLeftDoorOpened = false;
    g_RSRightDoorOpened = false;
    g_RSBackDoorOpened = false;
    RSLeftDoorSensor = CreateDynamicSphere(1733.2405,-1133.5540,24.1073, 4.25, 0, 0, -1);
    RSRightDoorSensor = CreateDynamicSphere(1736.6779,-1133.5703,24.1073, 4.25, 0, 0, -1);
    RSBackDoorSensor = CreateDynamicSphere(1786.2725,-1096.2190,24.0913, 4.25, 0, 0, -1);
    RSDoor[0] = CreateDynamicObject(1569, 1731.708740, -1133.150390, 23.107053, 0.000000, 0.000060, 0.000000, 0, 0, -1, 200.00, 200.00);
    RSDoor[1] = CreateDynamicObject(1569, 1734.708618, -1133.130371, 23.107053, 0.000000, -0.000060, 179.999633, 0, 0, -1, 200.00, 200.00);
    RSDoor[2] = CreateDynamicObject(1569, 1735.219970, -1133.150390, 23.107053, 0.000000, 0.000067, 0.000000, 0, 0, -1, 200.00, 200.00);
    RSDoor[3] = CreateDynamicObject(1569, 1738.219848, -1133.130371, 23.107053, 0.000000, -0.000067, 179.999588, 0, 0, -1, 200.00, 200.00);
    RSDoor[4] = CreateDynamicObject(1569, 1784.720703, -1096.661621, 23.107053, 0.000000, 0.000029, 0.000000, 0, 0, -1, 200.00, 200.00);
    SetDynamicObjectMaterial(RSDoor[4], 0, 10713, "gayclub_sfs", "CJ_PIZZA_DOOR", 0x00000000);
    SetDynamicObjectMaterial(RSDoor[4], 1, 1419, "break_fence3", "CJ_FRAME_Glass", 0x00000000);
    RSDoor[5] = CreateDynamicObject(1569, 1787.720581, -1096.641601, 23.107053, 0.000000, -0.000029, 179.999816, 0, 0, -1, 200.00, 200.00);
    SetDynamicObjectMaterial(RSDoor[5], 0, 10713, "gayclub_sfs", "CJ_PIZZA_DOOR", 0x00000000);
    SetDynamicObjectMaterial(RSDoor[5], 1, 1419, "break_fence3", "CJ_FRAME_Glass", 0x00000000);


    AirportGreenZone = CreateDynamicPolygon(AirportGreenZonePoints, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(AirportGreenZonePoints), 0, 0, -1);

    FarmingZone1 = CreateDynamicPolygon(FarmingZone1Points, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(FarmingZone1Points), 0, 0, -1);
    FarmingZone2 = CreateDynamicPolygon(FarmingZone2Points, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(FarmingZone2Points), 0, 0, -1);
    FarmingZone3 = CreateDynamicPolygon(FarmingZone3Points, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(FarmingZone3Points), 0, 0, -1);
    FarmingFruitZone = CreateDynamicPolygon(FarmingFruitPoints, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(FarmingFruitPoints), 0, 0, -1);
    
    AreaSantaiZone = CreateDynamicPolygon(AreaSantaiZonePoints, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(AreaSantaiZonePoints), 0, 0, -1);
    
    KonserMusicZone = CreateDynamicPolygon(KonserZoneMusic, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(KonserZoneMusic), 0, 0, -1);
    
    PDCMusicZone = CreateDynamicPolygon(PDCZoneMusic, -FLOAT_INFINITY, FLOAT_INFINITY, sizeof(PDCZoneMusic), 0, 0, -1);

    CreateDynamicPickup(1239, 23, 583.3827,-1813.6401,6.9772, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Pedagang]\n"WHITE"Gunakan "YELLOW"'/cook' "WHITE"untuk masak!", Y_NEXVORIN, 583.3827,-1813.6401,6.9772+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    CreateDynamicPickup(1239, 23, 585.4623,-1811.3076,6.9772, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Pedagang]\n"WHITE"Gunakan "YELLOW"'/slice' "WHITE"untuk memotong!", Y_NEXVORIN, 585.4623,-1811.3076,6.9772+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
    
    CreateDynamicPickup(1239, 23, 2479.1294,-1963.1271,16.7578, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Gunakan "YELLOW"'/megamall' "WHITE"untuk akses mega mall", Y_WHITE, 2479.1294,-1963.1271,16.7578+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.0, -1, 0);
    CreateDynamicPickup(1239, 23, -1881.4132,823.1917,35.1767, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Gunakan "YELLOW"'/megamall' "WHITE"untuk akses mega mall", Y_WHITE, -1881.4132,823.1917,35.1767+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.0, -1, 0);
    
    CreateDynamicPickup(1276, 23, 795.0921,1687.0704,5.2813, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Pawn Shop]\n"WHITE"Gunakan "YELLOW"'/pawn' "WHITE"untuk akses pawn shop", 0xc0c0c8A6, 795.0921,1687.0704,5.2813+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    CreateDynamic3DTextLabel("[Penyewaan Gudang]\n"WHITE"Gunakan "GREEN""WHITE"untuk menyewa gudang", Y_NEXVORIN, 1370.0455,1582.6353,17.0003, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 99, 3, -1, 10.00, -1, 0);
    CreateDynamic3DTextLabel("[Klaim Slip Gaji]\n"WHITE"Gunakan "GREEN""WHITE"untuk klaim slip gaji", Y_NEXVORIN, 1376.0095,1595.9996,15.6703, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 99, 3, -1, 10.00, -1, 0);
    
    CreateDynamic3DTextLabel("[Mobile Data Terminal]\n"WHITE"Gunakan "YELLOW"'/mdt' "WHITE"untuk akses MDT", Y_NEXVORIN, 2651.7434,637.2467,10.9184+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamic3DTextLabel("[Mobile Data Terminal]\n"WHITE"Gunakan "YELLOW"'/mdt' "WHITE"untuk akses MDT", Y_NEXVORIN, 934.5219,2443.4302,10.9001+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamic3DTextLabel("[Mobile Data Terminal]\n"WHITE"Gunakan "YELLOW"'/mdt' "WHITE"untuk akses MDT", Y_NEXVORIN, 242.6550,1845.5930,8.7578+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 69, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 2651.7434,637.2467,10.9184, 0, 0, -1, 30.00, -1, 0);
    CreateDynamicPickup(1239, 23, 934.5219,2443.4302,10.9001, 0, 0, -1, 30.00, -1, 0);
    CreateDynamicPickup(1239, 23, 242.6550,1845.5930,8.7578, 69, 0, -1, 30.00, -1, 0);

    CreateDynamic3DTextLabel("[Police Helicopter Spawn Point]\n"WHITE"Gunakan "YELLOW"'/spawnheli' "WHITE"untuk akses Police Air Support Maverick", Y_NEXVORIN, 977.2639,2478.5715,23.2101+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 977.2639,2478.5715,23.2101, 0, 0, -1, 30.00, -1, 0);

    CreateDynamic3DTextLabel("[SA News Heli Spawn Point]\n"WHITE"Gunakan "YELLOW"'/spawnsanewsheli' "WHITE"untuk akses News Chopper", Y_NEXVORIN, 734.7684,-1381.4521,25.6922+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 734.7684,-1381.4521,25.6922, 0, 0, -1, 30.00, -1, 0);

    CreateDynamic3DTextLabel("[Police Boat Spawn Point]\n"WHITE"Gunakan "YELLOW"'/spawnboat' "WHITE"untuk akses Police Boat Marine Unit", Y_NEXVORIN, 2938.5337,-2051.8362,3.5480+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 2938.5337,-2051.8362,3.5480, 0, 0, -1, 30.00, -1, 0);

    CreateDynamic3DTextLabel("[EMS Heli Spawn Point]\n"WHITE"Gunakan "YELLOW"'/emsheli' "WHITE"untuk akses EMS Helipad", Y_NEXVORIN, 1780.3328,-1112.9495,38.1213+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 1780.3328,-1112.9495,38.1213, 0, 0, -1, 30.00, -1, 0);

    CreateDynamic3DTextLabel("[Impound Lot]\n"WHITE"Gunakan "GREEN"'ALT'"WHITE"untuk akses menu impound", Y_NEXVORIN, 2611.1616,613.9148,10.8731+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    CreateDynamicPickup(1239, 23, 2611.1616,613.9148,10.8731, 0, 0, -1, 30.00, -1, 0);

    CreateDynamicPickup(1239, 23, -168.2616,1032.5665,19.7344, 0, 0, -1, 30.00, -1, 0);

    CreateDynamicPickup(1274, 23, 2801.6724,-2547.5388,13.9350, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Hunting Selling Point]\n"WHITE"Drop item disini untuk menjualnya!", Y_NEXVORIN, 2801.6724,-2547.5388,13.9350+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);


    CreateDynamicPickup(1239, 23, -381.9745,-1438.8531,25.7266, 0, 0, -1, 30.00, -1, 0);
    format(jjhs, sizeof(jjhs), "[Toko Bibit]\n"WHITE"Gunakan "GREEN""WHITE"untuk beli bibit\n\nCabai: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Padi: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Tebu: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Strawberry: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Jeruk: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Anggur: "RED"$%s"GRAY"/pcs => "GREEN"$%s"GRAY"/pcs\n"WHITE"Drop tanaman hasil panen disini untuk dijual!", FormatMoney(OldChiliSalary), FormatMoney(ChiliSalary), FormatMoney(OldRiceSalary), FormatMoney(RiceSalary), FormatMoney(OldSugarSalary), FormatMoney(SugarSalary),
        FormatMoney(OldStrawberrySalary), FormatMoney(StrawberrySalary), FormatMoney(OldJerukSalary), FormatMoney(JerukSalary), FormatMoney(OldAnggurSalary), FormatMoney(AnggurSalary));
    g_FarmerLabel = CreateDynamic3DTextLabel(jjhs, Y_NEXVORIN, -381.9745,-1438.8531,25.7266+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    CreateDynamicPickup(1239, 23, -347.8932,-1046.3129,59.8125, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("[Toko Bibit]\n"WHITE"Gunakan "GREEN""WHITE"untuk beli bibit", Y_NEXVORIN, -347.8932,-1046.3129,59.8125+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    
    for(new x; x < sizeof(__g_MinerTakeStone); x++)
    {
        Miner_TakeStoneArea[x] = CreateDynamicSphere(__g_MinerTakeStone[x][0], __g_MinerTakeStone[x][1], __g_MinerTakeStone[x][2] - 0.2, 3.0, 0, 0, -1);
        CreateDynamicObject(3930, __g_MinerTakeStone[x][0], __g_MinerTakeStone[x][1], __g_MinerTakeStone[x][2], __g_MinerTakeStone[x][3], 0.000000, 0.000000, -1, -1, -1, 400.00, 400.00);
    }
    Miner_WashStoneArea = CreateDynamicCircle(-2.3599,1361.3862, 15.00, 0, 0, -1);
    Miner_SmeltStoneArea = CreateDynamicCircle(2151.9377,-2263.2871, 8.00, 0, 0, -1);

    CreateDynamicPickup(1212, 23, 2730.1418,-2344.6802,13.6328, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Tembaga disini untuk dijual!", X11_GREEN, 2730.1418,-2344.6802,13.6328+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    CreateDynamicPickup(1212, 23, 2700.1089,-2344.0027,13.6328, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Besi disini untuk dijual!", X11_GREEN, 2700.1089,-2344.0027,13.6328+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    CreateDynamicPickup(1212, 23, 2670.6033,-2343.5896,13.6328, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Emas disini untuk dijual!", X11_GREEN, 2670.6033,-2343.5896,13.6328+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    CreateDynamicPickup(1212, 23, 2611.6851,-2365.8826,13.6157, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Berlian disini untuk dijual!", X11_GREEN, 2611.6851,-2365.8826,13.6157+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    
    Butcher_TakeChickArea = CreateDynamicCircle(-2087.1978,-2422.1245, 6.25, 0, 0, -1);
    Butcher_CutChickArea = CreateDynamicCircle(-2078.7065,-2431.0396, 6.25, 0, 0, -1);
    Butcher_PackChickArea = CreateDynamicCircle(-2067.4421,-2439.2791, 6.25, 0, 0, -1);

    CreateDynamicPickup(1212, 23, 2402.4326,-1502.1382,23.8349, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Ayam Kemas disini untuk dijual!", X11_GREEN, 2402.4326,-1502.1382,23.8349+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    for(new x; x < sizeof(__g_OilTakePos); x++)
    {
        Oilman_TakeOilArea[x] = CreateDynamicSphere(__g_OilTakePos[x][0], __g_OilTakePos[x][1], __g_OilTakePos[x][2] - 0.2, 3.0, 0, 0, -1);
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"colect oil", Y_NEXVORIN, __g_OilTakePos[x][0], __g_OilTakePos[x][1], __g_OilTakePos[x][2] + 0.2, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    }
    for(new x; x < sizeof(__g_OilMixingPos); x++)
    {
        Oilman_MixingOilArea[x] = CreateDynamicSphere(__g_OilMixingPos[x][0], __g_OilMixingPos[x][1], __g_OilMixingPos[x][2] - 0.2, 3.0, 0, 0, -1);
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"mixing oil", Y_NEXVORIN, __g_OilMixingPos[x][0], __g_OilMixingPos[x][1], __g_OilMixingPos[x][2] + 0.2, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    }

    Oilman_RefinedArea = CreateDynamicSphere(486.6990, 1534.5759, 1.0032, 8.0, 0, 0, -1);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"refined oil", Y_NEXVORIN, 486.6990, 1534.5759, 1.0032+0.2, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);


    CreateDynamicPickup(1212, 23, 2527.0134,-2134.8589,13.5469, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Minyak disini untuk dijual!", X11_GREEN, 2527.0134,-2134.8589,13.5469+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    CreateDynamicPickup(1212, 23, -2057.6643,-2464.8784,31.1797, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Ikan disini untuk dijual!", X11_GREEN, -2057.6643,-2464.8784,31.1797+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    Porter_StartArea = CreateDynamicSphere(2388.9077,586.0323,7.9351, 3.25, 0, 0, -1);

    for(new x; x < sizeof(PorterDropCoord); x++)
    {
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"letakkan barang", Y_NEXVORIN, PorterDropCoord[x][0], PorterDropCoord[x][1], PorterDropCoord[x][2], 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    }

    //pelaut //nonaktif

    //lumberjack
    CreateDynamicPickup(1275, 23, -491.5486,-193.8380,78.3525, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"akses locker tukang kayu", Y_NEXVORIN, -491.5486,-193.8380,78.3525+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    
    for(new x; x < 6; x++)
    {
        CreateDynamicPickup(19468, 23, __g_FarmWellPos[x][0], __g_FarmWellPos[x][1], __g_FarmWellPos[x][2], 0, 0, -1, 30.00, -1, 0);
        CreateDynamic3DTextLabel("[ (ALT) "YELLOW"untuk menggunakan sumur dan mengisi air "GREEN"]", X11_GREEN, __g_FarmWellPos[x][0], __g_FarmWellPos[x][1], __g_FarmWellPos[x][2] + 0.45, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
    }

    for(new x; x < sizeof(__g_CutLog); x++)
    {
        LumberCutLogArea[x] = CreateDynamicSphere(__g_CutLog[x][0], __g_CutLog[x][1], __g_CutLog[x][2], 3.0, 0, 0, -1);
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"gergaji kayu", Y_NEXVORIN, __g_CutLog[x][0], __g_CutLog[x][1], __g_CutLog[x][2], 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    }

    for(new x; x < sizeof(__g_PackLog); x++)
    {
        LumberPackArea[x] = CreateDynamicSphere(__g_PackLog[x][0], __g_PackLog[x][1], __g_PackLog[x][2], 3.0, 0, 0, -1);
        CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"kemas kayu", Y_NEXVORIN, __g_PackLog[x][0], __g_PackLog[x][1], __g_PackLog[x][2], 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);
    }

    CreateDynamicPickup(1212, 23, -1688.4254,-17.4925,3.5547, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Papan disini untuk dijual!", X11_GREEN, -1688.4254,-17.4925,3.5547+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    //peternak
    CreateDynamicPickup(1275, 23, -1460.4857,2000.1849,48.2871, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"Mulai bekerja sebagai Peternak", Y_NEXVORIN, -1460.4857,2000.1849,48.2871, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 10.00, -1, 0);

    for(new x; x < sizeof(__g_MilkProcessPos); x++)
    {
        MilkerProcessArea[x] = CreateDynamicSphere(__g_MilkProcessPos[x][0], __g_MilkProcessPos[x][1], __g_MilkProcessPos[x][2], 3.0, 0, 0, -1);
    }

    CreateDynamicPickup(1212, 23, -19.2178,1175.9481,19.5634, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Susu Fermentasi disini untuk dijual!", X11_GREEN, -19.2178,1175.9481,19.5634+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    //penjahit
    CreateDynamicPickup(1275, 23, 2556.8508,2023.0450,10.8256, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"akses locker penjahit", Y_NEXVORIN, 2556.8508,2023.0450,10.8256+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    Penjahit_TakeWoolArea = CreateDynamicCircle(1938.5723,165.7293, 6.25, 0, 0, -1);

    for(new x; x < sizeof(__g_MakeFabric); x++)
    {
        PenjahitFabricArea[x] = CreateDynamicSphere(__g_MakeFabric[x][0], __g_MakeFabric[x][1], __g_MakeFabric[x][2], 3.0, 0, 0, -1);
    }

    for(new x; x < sizeof(__g_MakeClothes); x++)
    {
        PenjahitJahitArea[x] = CreateDynamicSphere(__g_MakeClothes[x][0], __g_MakeClothes[x][1], __g_MakeClothes[x][2], 3.0, 0, 0, -1);
    }

    CreateDynamicPickup(1212, 23, -2491.6301,2363.1802,10.2727, 0, 0, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel("Drop Pakaian disini untuk dijual!", X11_GREEN, -2491.6301,2363.1802,10.2727+0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    GM[g_ComponentStock] = 100000;
	GM[g_ComponentPrice] = 10;

    format(jjhs, sizeof(jjhs), "[Gudang Komponen]\n"WHITE"Harga: "GREEN"$%s/komponen\n"WHITE"Stock: "YELLOW"%d/100000\n"WHITE"Gunakan "YELLOW"'/buycomponent' "WHITE"untuk membeli komponen", FormatMoney(GM[g_ComponentPrice]), GM[g_ComponentStock]);
    g_ComponentLabel = CreateDynamic3DTextLabel(jjhs, Y_NEXVORIN, -168.2616,1032.5665,19.7344+0.65, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    CarDealerCP = CreateDynamicCP(397.3322,-1329.0055,14.8170, 1.5, 0, 0, -1, 15.0, -1, 0);
    AsuransiCP = CreateDynamicCP(663.7497,-552.2784,16.3359, 1.5, 0, 0, -1, 15.0, -1, 0);

    BankVault = CreateDynamicObject(19799, 1444.822631, -1124.319946, 24.488027, 0.000000, 0.000000, 579.799987, 0, 0, -1, 200.00, 200.00);
    BankRobStatusLabel = CreateDynamic3DTextLabel("Pacific Standard Public Deposit Bank\n"YELLOW"/robbank\n\n"WHITE"Status: "GREEN"Ready", Y_WHITE, 1447.3456,-1123.2587,23.9590, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);

    CreateDynamic3DTextLabel("[Pengepul Sampah]\n"WHITE"Gunakan "YELLOW"'/sellbottle' "WHITE"untuk jual semua botol ($0.50/pcs)\nGunakan "YELLOW"/sellplastic "WHITE"untuk jual semua plastik ($0.50/pcs)", Y_NEXVORIN, 2180.6221,-1985.8651,13.5506, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    for(new x; x < sizeof(HintPickup); x++)
    {
        CreateDynamicPickup(1239, 23, HintPickup[x][0],HintPickup[x][1],HintPickup[x][2], 0, 0, -1, 20.0, -1, 0);
        CreateDynamic3DTextLabel("Selamat datang di "NEXVORIN"Nexvorin Roleplay\n"YELLOW"'/help' "WHITE"~> Petunjuk & bantuan.\n\
        "YELLOW"'/ask' "WHITE"~> Hanya untuk bertanya seputar server & fitur.\n\
        "YELLOW"'/report' "WHITE"~> Melaporkan bug atau player yang melanggar aturan", Y_WHITE, HintPickup[x][0],HintPickup[x][1],HintPickup[x][2]+1.0, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.0, -1, 0);
    }
    
    CreateDynamicPickup(371, 23, -2237.6172,-1744.6632,480.8505, 0, 0, -1, 20.0, -1, 0);
    CreateDynamic3DTextLabel("[Mount Chilliad Skydiving Point]\n"WHITE"Gunakan "YELLOW"'/skydive' "WHITE"untuk mulai terjun payung.\n[Harga]: "DARKGREEN"$650", Y_NEXVORIN, -2237.6172,-1744.6632,480.8505, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
    
    CreateDynamicPickup(371, 23, 767.2671,-22.9374,1000.5859, 2001, 6, -1, 20.0, -1, 0);
    CreateDynamic3DTextLabel("[Cobra GYM]\n"WHITE"Gunakan "YELLOW"'/fs' "WHITE"untuk belajar bela diri.\n[Harga]: "DARKGREEN"$5,000", Y_NEXVORIN, 767.2671,-22.9374,1000.5859, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 2001, 6, -1, 10.00, -1, 0);
    
    CreateDynamicPickup(1212, 23, 1477.2319,-31.4594,9.0832, 87, 1, -1, 30.00, -1, 0);
    CreateDynamic3DTextLabel(""GREEN"[ALT] "WHITE"untuk akses pencucian uang", Y_NEXVORIN, 1477.2319,-31.4594,9.0832+0.65, 3.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 87, 1, -1, 3.0, -1, 0);
    
    //menu pemerintah
    CreateDynamic3DTextLabel("[Menu Pemerintah]\n"GREEN"[ALT]"WHITE" menu pemerintah", X11_GOLD, 1376.8889,1576.3877,17.0003, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 99, 3, -1, 10.00, -1, 0);
    
    //starterpack
    CreateDynamicActor(16, 1673.7609, -2245.7959, 13.5637, 270.7065, 1, 100.0, 0, 0, -1, 300.00, -1, 0);
    CreateDynamic3DTextLabel("[Starterpack Point]\n"GREEN"[ALT]"WHITE" untuk mengambil starterpack", X11_GOLD, 1673.7609, -2245.7959, 13.5637, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
    
    //ems
    for(new x; x < sizeof(__g_BedPos); x++)
    {
        EMS_BedPos[x] = CreateDynamicSphere(__g_BedPos[x][0], __g_BedPos[x][1], __g_BedPos[x][2], 3.0, 0, 0, -1);
    }

    for(new x; x < sizeof(__g_GasPumpLoc); x++)
    {
        GasPumpArea[x] = CreateDynamicSphere(__g_GasPumpLoc[x][0], __g_GasPumpLoc[x][1], __g_GasPumpLoc[x][2], 3.0, 0, 0, -1);
    }
    CreateDynamic3DTextLabel("[Self Treatment]\n"GREEN"[ALT]"WHITE" untuk self treatment", X11_GOLD, 1320.4727,742.9070,10.8784, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);

    //shop
    CreateDynamic3DTextLabel("[Paramedis Shop]\n"GREEN"[ALT]"WHITE" untuk melihat katalog", 0xFF1A1AFF, 1311.6096,726.8907,10.8714, 10.00, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0, -1, 10.00, -1, 0);
    return 1;
}

stock bool:GasPumpInOtherArea(playerid, STREAMER_TAG_AREA:exceptarea)
{
    for(new x; x < sizeof(GasPumpArea); x++)
    {
        if(GasPumpArea[x] != exceptarea && IsPlayerInDynamicArea(playerid, GasPumpArea[x]))
            return true;
    }
    return false;
}

hook OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 1;

    for(new x; x < sizeof(GasPumpArea); x++)
    {
        if(areaid == GasPumpArea[x])
        {
            GasPumpShowHint(playerid);
            break;
        }
    }
    return 1;
}

hook OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid)
{
    for(new x; x < sizeof(GasPumpArea); x++)
    {
        if(areaid == GasPumpArea[x])
        {
            if(!GasPumpInOtherArea(playerid, areaid))
                HideNotifBox(playerid);
            break;
        }
    }
    return 1;
}

hook OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
    if(checkpointid == CarDealerCP)
    {
        ShowNotifBox(playerid, "Akses Showroom", "ALT");
    }

    if(checkpointid == AsuransiCP)
    {
        ShowNotifBox(playerid, "Akses Asuransi", "ALT");
    }
    return 1;
}

hook OnPlayerLeaveDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
    if(checkpointid == CarDealerCP)
    {
        HideNotifBox(playerid);
        PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
    }

    if(checkpointid == AsuransiCP)
    {
        HideNotifBox(playerid);
        PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
    }
    return 1;
}