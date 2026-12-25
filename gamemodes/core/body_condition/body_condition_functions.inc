#include <YSI_Coding/y_hooks>

stock CheckPlayerHealth(playerid, showto) {

    SetPVarInt(showto, "CheckID", playerid);
    /* Torso */
    PlayerTextDrawColour(showto, HealthTD[showto][14], ConvertTDColor(AccountData[playerid][pBodyPart][0]));
    /* Groin */
    PlayerTextDrawColour(showto, HealthTD[showto][13], ConvertTDColor(AccountData[playerid][pBodyPart][1]));
    /* Left Arm */
    PlayerTextDrawColour(showto, HealthTD[showto][17], ConvertTDColor(AccountData[playerid][pBodyPart][2]));
    PlayerTextDrawColour(showto, HealthTD[showto][18], ConvertTDColor(AccountData[playerid][pBodyPart][2]));
    PlayerTextDrawColour(showto, HealthTD[showto][19], ConvertTDColor(AccountData[playerid][pBodyPart][2]));
    PlayerTextDrawColour(showto, HealthTD[showto][20], ConvertTDColor(AccountData[playerid][pBodyPart][2]));
    PlayerTextDrawColour(showto, HealthTD[showto][21], ConvertTDColor(AccountData[playerid][pBodyPart][2]));

    /* Right Arm */
    PlayerTextDrawColour(showto, HealthTD[showto][22], ConvertTDColor(AccountData[playerid][pBodyPart][3]));
    PlayerTextDrawColour(showto, HealthTD[showto][23], ConvertTDColor(AccountData[playerid][pBodyPart][3]));
    PlayerTextDrawColour(showto, HealthTD[showto][24], ConvertTDColor(AccountData[playerid][pBodyPart][3]));
    PlayerTextDrawColour(showto, HealthTD[showto][25], ConvertTDColor(AccountData[playerid][pBodyPart][3]));
    PlayerTextDrawColour(showto, HealthTD[showto][26], ConvertTDColor(AccountData[playerid][pBodyPart][3]));

    /* Left Leg */
    PlayerTextDrawColour(showto, HealthTD[showto][11], ConvertTDColor(AccountData[playerid][pBodyPart][4]));
    PlayerTextDrawColour(showto, HealthTD[showto][15], ConvertTDColor(AccountData[playerid][pBodyPart][4]));

    /* Right Leg */
    PlayerTextDrawColour(showto, HealthTD[showto][12], ConvertTDColor(AccountData[playerid][pBodyPart][5]));
    PlayerTextDrawColour(showto, HealthTD[showto][16], ConvertTDColor(AccountData[playerid][pBodyPart][5]));

    /* Head */
    PlayerTextDrawColour(showto, HealthTD[showto][10], ConvertTDColor(AccountData[playerid][pBodyPart][6]));

    new Float:value, Float:divide, Float:health;

    /* Health */
    GetPlayerHealth(playerid, health);
    divide = floatdiv(78.000, 100.0);
    value = floatmul(health, divide);
    PlayerTextDrawTextSize(showto, HealthTD[showto][32], value, 9.500);

    divide = floatdiv(78.000, 100.0);
    value = floatmul(float(AccountData[playerid][pStress]), divide);
    PlayerTextDrawTextSize(showto, HealthTD[showto][36], value, 9.500);

    divide = floatdiv(78.000, 100.0);
    value = floatmul(AccountData[playerid][pDrugAddiction], divide);
    PlayerTextDrawTextSize(showto, HealthTD[showto][40], value, 9.500);

    divide = floatdiv(78.000, 100.0);
    value = floatmul(AccountData[playerid][pFever], divide);
    PlayerTextDrawTextSize(showto, HealthTD[showto][44], value, 9.500);

    PlayerTextDrawSetString(showto, HealthTD[showto][28], sprintf("Body Condition of %s", AccountData[showto][pName]));


    for(new i = 0; i < 58; i++) {
        PlayerTextDrawShow(showto, HealthTD[showto][i]);
    }

    SelectTextDraw(showto, X11_GREY);
    return 1;
}

hook ClickDynPlayerTextdraw(playerid, PlayerText:textid) {
    if(textid == HealthTD[playerid][45]) {
        for(new i = 0; i < 58; i++) {
            PlayerTextDrawHide(playerid, HealthTD[playerid][i]);
        }
        
        CancelSelectTextDraw(playerid);
    }
    if(textid == HealthTD[playerid][49]) {
        if(Inventory_Count(playerid, "Medkit") < 1)
            return SEM(playerid, "Kamu tidak memiliki Medkit!");
            
        new targetid = GetPVarInt(playerid, "CheckID");

        if(!IsPlayerNearPlayer(playerid, targetid, 5.0))
            return SEM(playerid, "Pemain tersebut tidak didekatmu!");

        SetPlayerHealthEx(targetid, 100.0);
        SetPlayerDrunkLevel(targetid, 0);

        HideKnockTD(targetid);
        AccountData[targetid][pKnockdown] = false;
        AccountData[targetid][pKnockdownTime] = 0;
        ClearAnimations(targetid, SYNC_ALL);
        RemoveDamageLogs(targetid);
        TogglePlayerControllable(targetid, true);
        
        ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Kamu telah membangunkan %s.", AccountData[targetid][pName]));
        ShowTDN(targetid, NOTIFICATION_INFO, sprintf("Kamu telah dibangunkan oleh %s.",  AccountData[playerid][pName]));
        Inventory_Remove(playerid, "Medkit", 1);
    }
    if(textid == HealthTD[playerid][51]) {
        new targetid = GetPVarInt(playerid, "CheckID");

        if(!IsPlayerNearPlayer(playerid, targetid, 5.0))
            return SEM(playerid, "Pemain tersebut tidak didekatmu!");

        SetPlayerHealthEx(targetid, 100.0);
        SetPlayerDrunkLevel(targetid, 0);

        AccountData[targetid][pStress] = 0;
        AccountData[targetid][pHunger] = 100;
        AccountData[targetid][pThirst] = 100;
        RemoveDamageLogs(targetid);

        ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Kamu telah menyembuhkan %s.", AccountData[targetid][pName]));
        ShowTDN(targetid, NOTIFICATION_INFO, sprintf("Kamu telah disembuhkan oleh %s.", AccountData[playerid][pName]));
        for(new i = 0; i < 7; i++) {
            AccountData[targetid][pBodyPart][i] = 100.0;
        }	
    }
    if(textid == HealthTD[playerid][53]) {
        new targetid = GetPVarInt(playerid, "CheckID");

        if(!IsPlayerNearPlayer(playerid, targetid, 5.0))
            return SEM(playerid, "Pemain tersebut tidak didekatmu!");

        new haduh[258], tempLogDate[128], tempLogWeapon[128], Float:tempLogDamage, tempLogPart[35], lists[2500];
        mysql_format(g_SQL, haduh, sizeof(haduh), "SELECT * FROM `damagelogs` WHERE `OwnerID` = %d ORDER BY `ID` DESC LIMIT 30", AccountData[targetid][pID]);
        mysql_query(g_SQL, haduh);

        if(cache_num_rows() > 0)
        {
            format(lists, sizeof(lists), "Tanggal\tSenjata\tDamage\n");
            for(new x; x < cache_num_rows(); ++x)
            {
                cache_get_value_name(x, "Date", tempLogDate);
                cache_get_value_name(x, "Weapon", tempLogWeapon);
                cache_get_value_name_float(x, "Damage", tempLogDamage);
                cache_get_value_name(x, "BodyPart", tempLogPart);
                format(lists, sizeof(lists), "%s%s\t%s\t%.2f - %s\n", lists, tempLogDate, tempLogWeapon, tempLogDamage, tempLogPart);
            }
            Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Damage Log", 
            lists, "Tutup", "");
            return 1;
        }
        else
        {
            Dialog_Show(playerid, "UnusedDialog", DIALOG_STYLE_TABLIST_HEADERS, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Damage Log", 
            "Tanggal\tSenjata\tDamage\nThere are no damage logs to be shown!", "Tutup", "");
        }
    }
    return Y_HOOKS_CONTINUE_RETURN_1;
}