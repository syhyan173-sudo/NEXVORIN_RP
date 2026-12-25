#include <YSI_Coding/y_hooks>

#define MAX_SHOPS 100

forward ShowWarung1UI(playerid);
forward ShowElectronicShopUI(playerid);

enum E_SHOP
{
    shopType,
    Float:shopPos[3],
    shopVw,
    shopInt,

    //not save
    STREAMER_TAG_PICKUP:shopPickup,
    STREAMER_TAG_3D_TEXT_LABEL:shopLabel,
    STREAMER_TAG_MAP_ICON:shopIcon
};
new ShopData[MAX_SHOPS][E_SHOP],
    Iterator:Shops<MAX_SHOPS>;

enum e_MarketCatalog
{
    e_shopName[32],
    e_shopModel,
    e_shopPrice
};

new g_MarketDetails[][e_MarketCatalog] =
{
	/* warung */
    {"Nasi Uduk", 2769, 650},
    {"Air Mineral", 19570, 650},
	{"Skateboard", 19878, 870},
    {"Pancingan", 18632, 80},
    {"Udud", 19896, 310},
	{"Baseball Bat", 336, 950},
	{"Knife", 335, 950},
	{"Golf Stick", 333, 950},
	{"Pool Cue", 338, 950},
    {"Hunting Rifle", 357, 1200},
	{"Hunting Ammo", 2358, 700},
	{"Obeng", 19627, 620},
	{"Pilox", 365, 780},
    {"Senter", 18641, 520},
	{"Cangkul", 2228, 500},
	{"Pancingan", 18632, 980},
	{"Umpan", 1603, 100},

    {"Ember", 19468, 500},
	{"Toll Card", 19792, 1500}
};

enum e_ElectronicStuff
{
    e_shopName[32],
    e_shopModel,
    e_shopPrice
};

new g_ElectronicDetails[][e_ElectronicStuff] =
{
	/* elektronik */
	{"Smartphone", 19942, 2105},
	{"Radio", 19942, 2000},
	{"Earphone", 19423, 1800},
	{"Boombox", 2103, 3690},
	{"Vape", 19823, 6300},
    {"Saldo E-Toll", 19792, 1}
};


Shop_Nearest(playerid)
{
    foreach(new i : Shops) if (IsPlayerInRangeOfPoint(playerid, 3.0, ShopData[i][shopPos][0], ShopData[i][shopPos][1], ShopData[i][shopPos][2]))
	{
		if (GetPlayerInterior(playerid) == ShopData[i][shopInt] && GetPlayerVirtualWorld(playerid) == ShopData[i][shopVw])
			return i;
	}
	return -1;
}


Shop_Refresh(sid)
{
    if(sid != -1)
    {
        Streamer_SetItemPos(STREAMER_TYPE_3D_TEXT_LABEL, ShopData[sid][shopLabel], ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2] + 0.65);
        Streamer_SetIntData(STREAMER_TYPE_3D_TEXT_LABEL, ShopData[sid][shopLabel], E_STREAMER_WORLD_ID, ShopData[sid][shopVw]);
		Streamer_SetIntData(STREAMER_TYPE_3D_TEXT_LABEL, ShopData[sid][shopLabel], E_STREAMER_INTERIOR_ID, ShopData[sid][shopInt]);

        Streamer_SetItemPos(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2]);
        Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_WORLD_ID, ShopData[sid][shopVw]);
		Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_INTERIOR_ID, ShopData[sid][shopInt]);

        Streamer_SetItemPos(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2]);
        Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_WORLD_ID, ShopData[sid][shopVw]);
		Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_INTERIOR_ID, ShopData[sid][shopInt]);

        switch(ShopData[sid][shopType])
        {
            case 1:
            {
                Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_TYPE, 17);
                Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_MODEL_ID, 2992);
            }
            case 2:
            {
                Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_TYPE, 45);
                Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_MODEL_ID, 1275);
            }
            case 3:
            {
                Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_TYPE, 48);
                Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_MODEL_ID, 1277);
            }
            case 4:
            {
                Streamer_SetIntData(STREAMER_TYPE_MAP_ICON, ShopData[sid][shopIcon], E_STREAMER_TYPE, 6);
                Streamer_SetIntData(STREAMER_TYPE_PICKUP, ShopData[sid][shopPickup], E_STREAMER_MODEL_ID, 1242);
            }
        }
    }
}

Shop_Rebuild(sid)
{
    if(sid != -1)
    {
        ShopData[sid][shopLabel] = CreateDynamic3DTextLabel(""GREEN"[ALT]"WHITE" untuk akses katalog", 0x00FF00A6, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2] + 0.65, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 10.0, -1, 0);
        
        switch(ShopData[sid][shopType])
        {
            case 1:
            {
                ShopData[sid][shopIcon] = CreateDynamicMapIcon(ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], 17, 0, ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 1000.00, MAPICON_LOCAL, -1, 0);
                ShopData[sid][shopPickup] = CreateDynamicPickup(2992, 23, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 5.5,-1, 0);
            }
            case 2:
            {
                ShopData[sid][shopIcon] = CreateDynamicMapIcon(ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], 45, 0, ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 1000.00, MAPICON_LOCAL, -1, 0);
                ShopData[sid][shopPickup] = CreateDynamicPickup(1275, 23, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 5.5,-1, 0);
            }
            case 3:
            {
                ShopData[sid][shopIcon] = CreateDynamicMapIcon(ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], 48, 0, ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 1000.00, MAPICON_LOCAL, -1, 0);
                ShopData[sid][shopPickup] = CreateDynamicPickup(1277, 23, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 5.5,-1, 0);
            }
            case 4:
            {
                ShopData[sid][shopIcon] = CreateDynamicMapIcon(ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], 6, 0, ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 1000.00, MAPICON_LOCAL, -1, 0);
                ShopData[sid][shopPickup] = CreateDynamicPickup(1242, 23, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], ShopData[sid][shopVw], ShopData[sid][shopInt], -1, 5.5,-1, 0);
            }
        }
    }
}

Shop_Save(sid)
{
    new dquery[522];
	mysql_format(g_SQL, dquery, sizeof(dquery), "UPDATE `shops` SET `type`=%d, `shopX`='%f', `shopY`='%f', `shopZ`='%f', `shopVw`=%d, `shopInt`=%d WHERE `ID`= %d",
	ShopData[sid][shopType], ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2], ShopData[sid][shopVw], ShopData[sid][shopInt], sid);
	mysql_pquery(g_SQL, dquery);
}

forward OnShopsCreated(playerid, sid);
public OnShopsCreated(playerid, sid)
{
	Shop_Save(sid);

    SendStaffMessage(Y_LIGHTRED, "AdmCmd: %s membuat shop dengan ID: %d.", AccountData[playerid][pAdminname], sid);
	return 1;
}

forward LoadShops();
public LoadShops()
{
    new rows = cache_num_rows();
 	if(rows)
  	{
   		new sid;
		for(new i; i < rows; i++)
		{
  			cache_get_value_name_int(i, "ID", sid);
		    cache_get_value_name_int(i, "type", ShopData[sid][shopType]);
		    cache_get_value_name_float(i, "shopX", ShopData[sid][shopPos][0]);
		    cache_get_value_name_float(i, "shopY", ShopData[sid][shopPos][1]);
		    cache_get_value_name_float(i, "shopZ", ShopData[sid][shopPos][2]);
		    cache_get_value_name_int(i, "shopVw", ShopData[sid][shopVw]);
		    cache_get_value_name_int(i, "shopInt", ShopData[sid][shopInt]);
			
			Shop_Rebuild(sid);
			Iter_Add(Shops, sid);
	    }
	    printf("[Dynamic Shops] Jumlah total Shops yang dimuat: %d.", rows);
	}
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if(newkeys & KEY_WALK && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        if(!AccountData[playerid][pKnockdown])
		{
            foreach(new sid : Shops)
            {
                if(IsPlayerInRangeOfPoint(playerid, 2.0, ShopData[sid][shopPos][0], ShopData[sid][shopPos][1], ShopData[sid][shopPos][2]))
                {
                    switch(ShopData[sid][shopType])
                    {
                        case 1:
                        {
                            ShowTargetUI(playerid, TARGET_WARUNG);
                        }
                        case 2: //clothes
                        {
                            ShowClothesShopUI(playerid, CLOTH_SKIN);
                        }
                        case 3:
                        {
                            ShowTargetUI(playerid, TARGET_ELEKTRONIK);
                        }
                        case 4: //ammunation
                        {
                            if(AccountData[playerid][pFirearmLicTime] == 0) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Carry Concealed Weapon License!");
                            
                            Dialog_Show(playerid, "AmmunationCatalog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Ammunation", 
                            "Nama Item\tPeluru\tHarga\n\
                            Katana\t-\t$46,500\n\
                            "GRAY"Colt 45\t"GRAY"250\t"GRAY"$155,000\n\
                            Silenced Pistol\t250\t$155,000\n\
                            "GRAY"Desert Eagle\t"GRAY"250\t"GRAY"$180,000\n\
                            Shotgun\t350\t$285,000\n\
                            "GRAY"Uzi\t"GRAY"500\t"GRAY"$267,000\n\
                            MP5\t500\t$426,000\n\
                            "GRAY"Tec 9\t"GRAY"500\t"GRAY"$267,000", "Beli", "Batal");
                        }
                    }
                }
            }
        }
    }
    return 1;
}


