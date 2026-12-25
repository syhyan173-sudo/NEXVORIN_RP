#include <YSI_Coding/y_hooks>

#define MODIF_PER_PAGE (5)

new MainModifName[][] =
{
    "Perbaikan Mesin",
    "Perbaikan Body",
    "Perbaikan Ban",
    "Ganti Warna",
    "Paintjob",
    "Upgrade Mesin",
    "Upgrade Body",
    "Modifikasi/Addons"
};

new AddonModifName[][] =
{
    "Ganti Ban",
    "Spoiler",
    "Hood",
    "Vents",
    "Lights",
    "Exhausts",
    "Front Bumpers",
    "Rear Bumpers",
    "Roofs",
    "Sideskirts",
    "Bullbars",
    "Stereo",
    "Hydraulic",
    "Nitro Level 1",
    "Nitro Level 2",
    "Nitro Level 3",
    "Neon"
};

enum
{
    MODIF_MAIN,
    MODIF_ADDONS
};

new ModifType[MAX_PLAYERS];
new ModifPage[MAX_PLAYERS];


stock UpdateModifPage(playerid)
{
    new index, str[64], name[48];
    new carid = AccountData[playerid][pTempVehIterID];
    new total = (ModifType[playerid] == MODIF_MAIN) ? sizeof(MainModifName) : sizeof(AddonModifName);

    for(new i; i < MODIF_PER_PAGE; i++)
    {
        index = (ModifPage[playerid] * MODIF_PER_PAGE) + i;

        if(index >= total)
        {
            ModifCefPushField(playerid, i * 2, "");
            ModifCefPushField(playerid, i * 2 + 1, "");
            continue;
        }

        str[0] = EOS;
        if(ModifType[playerid] == MODIF_MAIN)
        {
            format(name, sizeof name, "%s", MainModifName[index]);
            switch(index)
            {
                case 0: format(str, sizeof str, "%d Komponen", CountEngineCompoCost(carid));
                case 1: format(str, sizeof str, "%d Komponen", CountBodyCompoCost(carid));
                case 2: format(str, sizeof str, "%d Komponen", CountTiresCompoCost(carid));
                case 3: format(str, sizeof str, "75 Komponen");
                case 4: format(str, sizeof str, "100 Komponen");
                case 5: format(str, sizeof str, "%d Komponen", CountUpgradeEngineCompo(carid));
                case 6: format(str, sizeof str, "250 Komponen");
                case 7: format(str, sizeof str, "50 Komponen");
            }
        }
        else // MODIF_ADDONS
        {
            format(name, sizeof name, "%s", AddonModifName[index]);
            format(str, sizeof str, "50 Komponen");
        }

        ModifCefPushField(playerid, i * 2, name);
        ModifCefPushField(playerid, i * 2 + 1, str);
    }

    new maxpage = (total - 1) / MODIF_PER_PAGE;
    ModifCefPushPage(playerid, ModifPage[playerid] + 1, maxpage + 1);
    return 1;
}

ModifCefAction(playerid, action)
{
    if(action == 12) // tutup
    {
        HideModifCef(playerid);

        ModifType[playerid] = MODIF_MAIN;
        ModifPage[playerid] = 0;
        return 1;
    }
    if(action == 10 || action == 11)
    {
        new maxpage;

        if(ModifType[playerid] == MODIF_MAIN)
            maxpage = (sizeof(MainModifName) - 1) / MODIF_PER_PAGE;
        else
            maxpage = (sizeof(AddonModifName) - 1) / MODIF_PER_PAGE;

        if(action == 10)
        {
            if(ModifPage[playerid] <= 0)
                ModifPage[playerid] = maxpage;
            else
                ModifPage[playerid]--;
        }
        else
        {
            if(ModifPage[playerid] >= maxpage)
                ModifPage[playerid] = 0;
            else
                ModifPage[playerid]++;
        }
        UpdateModifPage(playerid);
        return 1;
    }
    if(action >= 0 && action < MODIF_PER_PAGE)
        HandleModifClick(playerid, action);

    return 1;
}


HandleModifClick(playerid, slot)
{
    new index = (ModifPage[playerid] * MODIF_PER_PAGE) + slot;

    new carid = AccountData[playerid][pTempVehIterID];

    if(ModifType[playerid] == MODIF_MAIN)
    {
        if(index >= sizeof(MainModifName))
            return 1;

        switch(index)
        {
            case 0: 
            {
                if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");
                if(Inventory_Count(playerid, "Komponen") < CountEngineCompoCost(carid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");
                new brokenObeng = RandomEx(0, 100);
                switch(brokenObeng)
                {
                    case 99:
                    {
                        Inventory_Remove(playerid, "Obeng");
                        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                    }
                }

                Inventory_Remove(playerid, "Komponen", CountEngineCompoCost(carid));

                AccountData[playerid][pTempValue] = CountEngineCompoCost(carid);
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];

                ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                ShowItemBox(playerid, "Komponen", sprintf("Removed %dx", CountEngineCompoCost(carid)), 2040, 5);

                AccountData[playerid][pActivityTime] = 1;
                PB_SetLabel(playerid, "MEMPERBAIKI");
                ShowProgressBar(playerid);

                Inventory_Close(playerid);

                pMechRepairEngineTimer[playerid] = true;

                HideModifCef(playerid);
            }
            case 1: 
            {
                if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");
                if(Inventory_Count(playerid, "Komponen") < CountBodyCompoCost(carid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");
                
                new brokenObeng = RandomEx(0, 100);
                switch(brokenObeng)
                {
                    case 99:
                    {
                        Inventory_Remove(playerid, "Obeng");
                        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                    }
                }

                Inventory_Remove(playerid, "Komponen", CountBodyCompoCost(carid));
                AccountData[playerid][pTempValue] = CountBodyCompoCost(carid);
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];

                ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                ShowItemBox(playerid, "Komponen", sprintf("Removed %dx", CountBodyCompoCost(carid)), 2040, 5);


                AccountData[playerid][pActivityTime] = 1;
                PB_SetLabel(playerid, "MEMPERBAIKI");
                ShowProgressBar(playerid);

                Inventory_Close(playerid);

                pMechRepairBodyTimer[playerid] = true;
                
                HideModifCef(playerid);
            }
            case 2: 
            {
                if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");
                if(Inventory_Count(playerid, "Komponen") < CountTiresCompoCost(carid)) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");

                new brokenObeng = RandomEx(0, 100);
                switch(brokenObeng)
                {
                    case 99:
                    {
                        Inventory_Remove(playerid, "Obeng");
                        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                    }
                }

                Inventory_Remove(playerid, "Komponen", CountTiresCompoCost(carid));
        
                AccountData[playerid][pTempValue] = CountTiresCompoCost(carid);
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];
                ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                ShowItemBox(playerid, "Komponen", sprintf("Removed %dx", CountTiresCompoCost(carid)), 2040, 5);
        
                AccountData[playerid][pActivityTime] = 1;
                PB_SetLabel(playerid, "MEMPERBAIKI");
                ShowProgressBar(playerid);

                Inventory_Close(playerid);

                pMechRepairTiresTimer[playerid] = true;
                
                HideModifCef(playerid);
            }
            case 3: 
            {
                if(Inventory_Count(playerid, "Komponen") < 75) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");
            
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
                
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicRespray", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Repaint", 
                ""WHITE"Mohon masukkan warna primary dan warna secondary untuk kendaraan ini\n\
                Format: "YELLOW"[color 1] [color 2]\n\
                "WHITE"Contoh: "YELLOW"255 42", "Input", "Batal");
            }
            case 4: 
            {
                if(Inventory_Count(playerid, "Komponen") < 100) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");
            
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];
                
                HideModifCef(playerid);
                
                Dialog_Show(playerid, "MechanicPaintjob", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Paintjob", "Mohon masukkan ID Paintjob:\n\
                Contoh: 0 - 2\n\
                Peringatan: Masukkan 3 apabila ingin menghapus paintjob!", "Set", "Batal");
            }
            case 5: 
            {
                if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");

                new brokenObeng = RandomEx(0, 100);

                if(PlayerVehicle[carid][pVehMaxHealth] == 1000.00) //level 1
                {
                    if(Inventory_Count(playerid, "Komponen") < 200) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");
                    
                    switch(brokenObeng)
                    {
                        case 99:
                        {
                            Inventory_Remove(playerid, "Obeng");
                            return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                        }
                    }

                    Inventory_Remove(playerid, "Komponen", 200);

                    AccountData[playerid][pTempValue] = 200;
                    AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];

                    ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                    ShowItemBox(playerid, "Komponen", "Removed 150x", 2040, 5);

                    AccountData[playerid][pActivityTime] = 1;
                    PB_SetLabel(playerid, "MENINGKATKAN");
                    ShowProgressBar(playerid);

                    Inventory_Close(playerid);

                    pMechUpgradeEngine[playerid] = true;

                    HideModifCef(playerid);
                }
                else if(PlayerVehicle[carid][pVehMaxHealth] == 1500.00) //level 2
                {
                    if(Inventory_Count(playerid, "Komponen") < 250) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");

                    switch(brokenObeng)
                    {
                        case 99:
                        {
                            Inventory_Remove(playerid, "Obeng");
                            return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                        }
                    }

                    Inventory_Remove(playerid, "Komponen", 250);

                    AccountData[playerid][pTempValue] = 250;
                    AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];

                    ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                    ShowItemBox(playerid, "Komponen", "Removed 250x", 2040, 5);

                    AccountData[playerid][pActivityTime] = 1;
                    PB_SetLabel(playerid, "MENINGKATKAN");
                    ShowProgressBar(playerid);

                    Inventory_Close(playerid);

                    pMechUpgradeEngine[playerid] = true;

                    HideModifCef(playerid);
                }

                else if(PlayerVehicle[carid][pVehMaxHealth] == 2000.00) //level 3
                {
                    ShowTDN(playerid, NOTIFICATION_ERROR, "Kendaraan ini sudah mencapai maksimal level mesin!");
                    HideModifCef(playerid);
                    return 1;
                }
            }
            case 6: 
            {
                if(PlayerVehicle[carid][pVehBodyUpgraded])  return ShowTDN(playerid, NOTIFICATION_ERROR, "Body kendaraan ini sudah ditingkatkan!");
                if(!PlayerHasItem(playerid, "Obeng")) return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki Obeng!");
                if(Inventory_Count(playerid, "Komponen") < 250) return ShowTDN(playerid, NOTIFICATION_ERROR, "Komponen anda tidak cukup!");

                new brokenObeng = RandomEx(0, 100);
                switch(brokenObeng)
                {
                    case 99:
                    {
                        Inventory_Remove(playerid, "Obeng");
                        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah merusak Obeng secara tidak sengaja.");
                    }
                }

                Inventory_Remove(playerid, "Komponen", 250);

                AccountData[playerid][pTempValue] = 250;
                AccountData[playerid][pTempVehID] = PlayerVehicle[carid][pVehPhysic];

                ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 5.00, true, false, false, false, 0, SYNC_ALL);
                ShowItemBox(playerid, "Komponen", "Removed 250x", 2040, 5);

                AccountData[playerid][pActivityTime] = 1;
                PB_SetLabel(playerid, "MENINGKATKAN");
                ShowProgressBar(playerid);

                Inventory_Close(playerid);

                pMechUpgradeBody[playerid] = true;

                HideModifCef(playerid);
            }
            case 7: 
            {
                ModifType[playerid] = MODIF_ADDONS;
                ModifPage[playerid] = 0;
                UpdateModifPage(playerid);
            }
        }
    }
    else if(ModifType[playerid] == MODIF_ADDONS)
    {
        if(index >= sizeof(AddonModifName))
            return 1;
            
        switch(index)
        {
            case 0: //ganti ban
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModWheel", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Ban", 
                "Offroad\n"GRAY"Mega\nWires\n"GRAY"Twist\nGrove\n"GRAY"Import\nAtomic\n"GRAY"Ahab\nVirtual\n"GRAY"Access\nTrance\n"GRAY"Shadow\nRimshine\n"GRAY"Classic\nCutter\n"GRAY"Switch\nDollar", "Pilih", "Batal");
            }
            case 1: //spoiler
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModSpoiler", DIALOG_STYLE_TABLIST_HEADERS,""NEXVORIN"Nexvorin Roleplay "WHITE"- Spoiler",
                "Spoiler\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Win\tTransfender\n\
                "GRAY"Fury\t"GRAY"Transfender\n\
                Alpha\tTransfender\n\
                "GRAY"Pro\t"GRAY"Transfender\n\
                Champ\tTransfender\n\
                "GRAY"Race\t"GRAY"Transfender\n\
                Drag\tTransfender","Pilih","Batal");
            }
            case 2: //hood
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModHood", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Hood", "Fury\n"GRAY"Champ\nRace\n"GRAY"Worx", "Pilih", "Batal");
            }
            case 3: //vent
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModVent", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Vent", "Oval\n"GRAY"Square", "Pilih", "Batal");
            }
            case 4: //lights
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModLight", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Light", "Round\n"GRAY"Square", "Pilih", "Batal");
            }
            case 5: //exhaust
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModExhaust", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Exhaust", 
                "Exhaust\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Chromer\tLoco Low\n\
                "GRAY"Slamin\t"GRAY"Loco Low\n\
                Large\tTransfender\n\
                "GRAY"Medium\t"GRAY"Transfender\n\
                Small\tTransfender\n\
                "GRAY"Twin\t"GRAY"Transfender\n\
                Upswept\tTransfender", "Pilih", "Batal");
            }
            case 6: //front bumper
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModFrontBump", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Front Bumpers", 
                "Front Bumper\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Chromer\tLoco Low\n\
                "GRAY"Slamin\t"GRAY"Loco Low", "Pilih", "Batal");
            }
            case 7: //rear bumper
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModRearBump", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Rear Bumpers", 
                "Rear Bumper\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Chromer\tLoco Low\n\
                "GRAY"Slamin\t"GRAY"Loco Low", "Pilih", "Batal");
            }
            case 8: //roofs
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModRoofs", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Roofs", 
                "Roof\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Hardtop\tLoco Low\n\
                "GRAY"Softtop\t"GRAY"Loco Low\n\
                Scoop\tTransfender", "Pilih", "Batal");
            }
            case 9: //sideskirts
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModSideskirt", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Sideskirts", 
                "Sideskirts\tJenis Modshop\n\
                Alien\tWheel Arch\n\
                "GRAY"X-Flow\t"GRAY"Wheel Arch\n\
                Chrome Strip\tLoco Low\n\
                "GRAY"Chrome Flames\t"GRAY"Loco Low\n\
                Chrome Arches\tLoco Low\n\
                "GRAY"Chrome Trim\t"GRAY"Loco Low\n\
                Wheelcovers\tLoco Low\n\
                "GRAY"General\t"GRAY"Transfender", "Pilih", "Batal");
            }
            case 10: //bullbars
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, "MechanicModBullbar", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Bullbars", "Chrome Grill\n"GRAY"Chrome Bars\nChrome Lights\n"GRAY"Chrome Bullbar", "Pilih", "Batal");
            }
            case 11:  //stereo
            {
                HideModifCef(playerid);

                AccountData[playerid][pMechTempComp1] = 1086;
                AccountData[playerid][pMechTempComp2] = 0;
                
                new vehicleid = AccountData[playerid][pTempVehID];

                if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                

                AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
                SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
                if(AccountData[playerid][pMechTempComp2] != 0)
                {
                    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                    AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
                    SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
                }

                Inventory_Remove(playerid, "Komponen", 50);

                PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang stereo pada kendaraan ini senilai ~b~50 Komponen.");
                AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
            }
            case 12: //hydraulic
            {
                HideModifCef(playerid);

                AccountData[playerid][pMechTempComp1] = 1087;
                AccountData[playerid][pMechTempComp2] = 0;

                new vehicleid = AccountData[playerid][pTempVehID];

                if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                

                AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
                SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
                if(AccountData[playerid][pMechTempComp2] != 0)
                {
                    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                    AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
                    SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
                }
                
                Inventory_Remove(playerid, "Komponen", 50);

                PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang hydraulic pada kendaraan ini senilai ~b~50 Komponen.");
                AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
            }
            case 13: //nitro lv1
            {
                HideModifCef(playerid);

                AccountData[playerid][pMechTempComp1] = 1009;
                AccountData[playerid][pMechTempComp2] = 0;

                new vehicleid = AccountData[playerid][pTempVehID];
                if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                

                AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
                SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
                if(AccountData[playerid][pMechTempComp2] != 0)
                {
                    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                    AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
                    SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
                }

                Inventory_Remove(playerid, "Komponen", 50);

                PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang nitro level 1 pada kendaraan ini senilai ~b~50 Komponen.");
                AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
            }
            case 14: //nitro lv2
            {
                HideModifCef(playerid);

                AccountData[playerid][pMechTempComp1] = 1008;
                AccountData[playerid][pMechTempComp2] = 0;

                new vehicleid = AccountData[playerid][pTempVehID];
                if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                
                AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
                SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
                if(AccountData[playerid][pMechTempComp2] != 0)
                {
                    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                    AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
                    SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
                }

                Inventory_Remove(playerid, "Komponen", 50);

                PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang nitro level 2 pada kendaraan ini senilai ~b~50 Komponen.");
                AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
            }
            case 15: //nitro lv3
            {
                HideModifCef(playerid);

                AccountData[playerid][pMechTempComp1] = 1010;
                AccountData[playerid][pMechTempComp2] = 0;

                new vehicleid = AccountData[playerid][pTempVehID];
                if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp1])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                

                AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp1]);
                SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp1]);
                if(AccountData[playerid][pMechTempComp2] != 0)
                {
                    if(!IsComponentidCompatible(GetVehicleModel(vehicleid), AccountData[playerid][pMechTempComp2])) return ShowTDN(playerid, NOTIFICATION_ERROR, "Jenis kendaraan ini tidak cocok dengan modifikasi tersebut!");
                    AddVehicleComponent(vehicleid, AccountData[playerid][pMechTempComp2]);
                    SavePVComponents(vehicleid, AccountData[playerid][pMechTempComp2]);
                }
        
                Inventory_Remove(playerid, "Komponen", 50);

                PlayerPlaySound(playerid, 1133, 0.0, 0.0, 0.0);
                ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memasang nitro level 3 pada kendaraan ini senilai ~b~50 Komponen.");
                AccountData[playerid][pTempVehID] = INVALID_VEHICLE_ID;
                AccountData[playerid][pMechTempComp1] = 0;
                AccountData[playerid][pMechTempComp2] = 0;
            }
            case 16: //neon
            {
                HideModifCef(playerid);

                Dialog_Show(playerid, MechanicModNeon, DIALOG_STYLE_LIST,""NEXVORIN"Nexvorin Roleplay "WHITE"- Neon","Merah\n"GRAY"Biru\nHijau\n"GRAY"Kuning\nPink\n"GRAY"Putih\n"RED"(Hapus Neon)","Pilih","Batal");
            }
        }
    }
    return 1;
}

new pv_spoiler[20][1] =
{
	{1000},
	{1001},
	{1002},
	{1003},
	{1014},
	{1015},
	{1016},
	{1023},
	{1058},
	{1060},
	{1049},
	{1050},
	{1138},
	{1139},
	{1146},
	{1147},
	{1158},
	{1162},
	{1163},
	{1164}
};
new pv_nitro[3][1] =
{
    {1008},
    {1009},
    {1010}
};
new pv_fbumper[23][1] =
{
    {1117},
    {1152},
    {1153},
    {1155},
    {1157},
    {1160},
    {1165},
    {1166},
    {1169},
    {1170},
    {1171},
    {1172},
    {1173},
    {1174},
    {1175},
    {1179},
    {1181},
    {1182},
    {1185},
    {1188},
    {1189},
    {1190},
    {1191}
};
new pv_rbumper[22][1] =
{
    {1140},
    {1141},
    {1148},
    {1149},
    {1150},
    {1151},
    {1154},
    {1156},
    {1159},
    {1161},
    {1167},
    {1168},
    {1176},
    {1177},
    {1178},
    {1180},
    {1183},
    {1184},
    {1186},
    {1187},
    {1192},
    {1193}
};
new pv_exhaust[28][1] =
{
    {1018},
    {1019},
    {1020},
    {1021},
    {1022},
    {1028},
    {1029},
    {1037},
    {1043},
    {1044},
    {1045},
    {1046},
    {1059},
    {1064},
    {1065},
    {1066},
    {1089},
    {1092},
    {1104},
    {1105},
    {1113},
    {1114},
    {1126},
    {1127},
    {1129},
    {1132},
    {1135},
    {1136}
};
new pv_bventr[2][1] =
{
    {1142},
    {1144}
};
new pv_bventl[2][1] =
{
    {1143},
    {1145}
};
new pv_bscoop[4][1] =
{
	{1004},
	{1005},
	{1011},
	{1012}
};
new pv_roof[17][1] =
{
    {1006},
    {1032},
    {1033},
    {1035},
    {1038},
    {1053},
    {1054},
    {1055},
    {1061},
    {1067},
    {1068},
    {1088},
    {1091},
    {1103},
    {1128},
    {1130},
    {1131}
};
new pv_lskirt[21][1] =
{
    {1007},
    {1026},
    {1031},
    {1036},
    {1039},
    {1042},
    {1047},
    {1048},
    {1056},
    {1057},
    {1069},
    {1070},
    {1090},
    {1093},
    {1106},
    {1108},
    {1118},
    {1119},
    {1133},
    {1122},
    {1134}
};
new pv_rskirt[21][1] =
{
    {1017},
    {1027},
    {1030},
    {1040},
    {1041},
    {1051},
    {1052},
    {1062},
    {1063},
    {1071},
    {1072},
    {1094},
    {1095},
    {1099},
    {1101},
    {1102},
    {1107},
    {1120},
    {1121},
    {1124},
    {1137}
};
new pv_hydraulics[1][1] =
{
    {1087}
};
new pv_base[1][1] =
{
    {1086}
};
new pv_rbbars[4][1] =
{
    {1109},
    {1110},
    {1123},
    {1125}
};
new pv_fbbars[2][1] =
{
    {1115},
    {1116}
};
new pv_wheels[17][1] =
{
    {1025},
    {1073},
    {1074},
    {1075},
    {1076},
    {1077},
    {1078},
    {1079},
    {1080},
    {1081},
    {1082},
    {1083},
    {1084},
    {1085},
    {1096},
    {1097},
    {1098}
};
new pv_lights[2][1] =
{
	{1013},
	{1024}
};

CountEngineCompoCost(pvid)
{
    new Float:compocost;
    if(Iter_Contains(Vehicle, PlayerVehicle[pvid][pVehPhysic]))
    {
        if(PlayerVehicle[pvid][pVehMaxHealth] == 1000.00)
        {
            compocost = (PlayerVehicle[pvid][pVehMaxHealth] - PlayerVehicle[pvid][pVehHealth])/5;
        }
        else if(PlayerVehicle[pvid][pVehMaxHealth] == 1500.00)
        {
            compocost = (PlayerVehicle[pvid][pVehMaxHealth] - PlayerVehicle[pvid][pVehHealth])/7;
        }
        else if(PlayerVehicle[pvid][pVehMaxHealth] == 2000.00)
        {
            compocost = (PlayerVehicle[pvid][pVehMaxHealth] - PlayerVehicle[pvid][pVehHealth])/10;
        }
    }
    return floatround(compocost);
}

CountBodyCompoCost(pvid)
{
    new compo = 0;
    
    static panels, doors, lights, tires;
    if(Iter_Contains(Vehicle, PlayerVehicle[pvid][pVehPhysic]))
    {
        Compat_GetVehicleDamageStatus(PlayerVehicle[pvid][pVehPhysic], panels, doors, lights, tires);

        new
            spoiler = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_SPOILER),
            hood = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_HOOD),
            roof = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_ROOF),
            lamps =  GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_LAMPS),
            exhaust =  GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_EXHAUST),
            fbumper = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_FRONT_BUMPER),
            rbumper = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_REAR_BUMPER),
            rvent = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_VENT_RIGHT),
            lvent = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_VENT_LEFT);

        if(panels > 0)
        {
            compo += 25;
            if(spoiler >= 1000) compo += 5;
            if(hood >= 1000) compo += 5;
            if(roof >= 1000) compo += 5;
            if(exhaust>= 1000) compo += 5; // total 45
        }
        if(doors > 0)
        {
            compo += 25;
            if(rvent >= 1000) compo += 5;
            if(lvent >= 1000) compo += 5; // total 35
        }
        if(lights > 0)
        {
            compo += 25;
            if(lamps>= 1000) compo += 5;
            if(fbumper >= 1000) compo += 5;
            if(rbumper >= 1000) compo += 5; // total 40
        }
    }
    return compo;
}

CountTiresCompoCost(pvid)
{
    new compo = 0;
    static panels, doors, lights, tires;
    if(Iter_Contains(Vehicle, PlayerVehicle[pvid][pVehPhysic]))
    {
        Compat_GetVehicleDamageStatus(PlayerVehicle[pvid][pVehPhysic], panels, doors, lights, tires);

        new wheel = GetVehicleComponentInSlot(PlayerVehicle[pvid][pVehPhysic], CARMODTYPE_WHEELS);
        if(tires > 0)
        {
            compo = 20;
            if(wheel >= 1000) compo += 10;
        }
    }
    return compo;
}

CountUpgradeEngineCompo(pvid)
{
    new compocost = 0;
    if(Iter_Contains(Vehicle, PlayerVehicle[pvid][pVehPhysic]))
    {
        if(PlayerVehicle[pvid][pVehMaxHealth] == 1000.00) //level 1
        {
            compocost = 200;
        }
        else if(PlayerVehicle[pvid][pVehMaxHealth] == 1500.00) //level 2
        {
            compocost = 250;
        }
        else
        {
            compocost = 0;
        }
    }
    return compocost;
}


SavePVComponents(vehicleid, componentid)
{
	foreach(new ii : PvtVehicles)
	{
		if(vehicleid == PlayerVehicle[ii][pVehPhysic])
		{
			for(new s = 0; s < 20; s++)
			{
				if(componentid == pv_spoiler[s][0])
				{
					PlayerVehicle[ii][pVehMod][0] = componentid;
				}
			}

			for(new s = 0; s < 3; s++)
			{
				if(componentid == pv_nitro[s][0])
				{
					PlayerVehicle[ii][pVehMod][1] = componentid;
				}
			}

			for(new s = 0; s < 23; s++)
			{
				if(componentid == pv_fbumper[s][0])
				{
					PlayerVehicle[ii][pVehMod][2] = componentid;
				}
			}

			for(new s = 0; s < 22; s++)
			{
				if(componentid == pv_rbumper[s][0])
				{
					PlayerVehicle[ii][pVehMod][3] = componentid;
				}
			}

			for(new s = 0; s < 28; s++)
			{
				if(componentid == pv_exhaust[s][0])
				{
					PlayerVehicle[ii][pVehMod][4] = componentid;
				}
			}

			for(new s = 0; s < 2; s++)
			{
				if(componentid == pv_bventr[s][0])
				{
					PlayerVehicle[ii][pVehMod][5] = componentid;
				}
			}

			for(new s = 0; s < 2; s++)
			{
				if(componentid == pv_bventl[s][0])
				{
					PlayerVehicle[ii][pVehMod][6] = componentid;
				}
			}

			for(new s = 0; s < 4; s++)
			{
				if(componentid == pv_bscoop[s][0])
				{
					PlayerVehicle[ii][pVehMod][7] = componentid;
				}
			}

			for(new s = 0; s < 17; s++)
			{
				if(componentid == pv_roof[s][0])
				{
					PlayerVehicle[ii][pVehMod][8] = componentid;
				}
			}

			for(new s = 0; s < 21; s++)
			{
				if(componentid == pv_lskirt[s][0])
				{
					PlayerVehicle[ii][pVehMod][9] = componentid;
				}
			}

			for(new s = 0; s < 21; s++)
			{
				if(componentid == pv_rskirt[s][0])
				{
					PlayerVehicle[ii][pVehMod][10] = componentid;
				}
			}

			for(new s = 0; s < 1; s++)
			{
				if(componentid == pv_hydraulics[s][0])
				{
					PlayerVehicle[ii][pVehMod][11] = componentid;
				}
			}

			for(new s = 0; s < 1; s++)
			{
				if(componentid == pv_base[s][0])
				{
					PlayerVehicle[ii][pVehMod][12] = componentid;
				}
			}

			for(new s = 0; s < 4; s++)
			{
				if(componentid == pv_rbbars[s][0])
				{
					PlayerVehicle[ii][pVehMod][13] = componentid;
				}
			}

			for(new s = 0; s < 2; s++)
			{
				if(componentid == pv_fbbars[s][0])
				{
					PlayerVehicle[ii][pVehMod][14] = componentid;
				}
			}

			for(new s = 0; s < 17; s++)
			{
				if(componentid == pv_wheels[s][0])
				{
					PlayerVehicle[ii][pVehMod][15] = componentid;
				}
			}

			for(new s = 0; s < 2; s++)
			{
				if(componentid == pv_lights[s][0])
				{
					PlayerVehicle[ii][pVehMod][16] = componentid;
				}
			}
		}
	}
	return 1;
}
