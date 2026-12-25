#include <YSI_Coding/y_hooks>

#define MAX_GACHA_ITEMS 15
#define GACHA_ROLL_SPEED 100
#define GACHA_ROLL_DURATION 30

enum E_GachaItem {
    gachaItemName[32],
    gachaItemModel,
    gachaItemType,
    gachaItemValue,
    gachaItemRarity
};

new g_GachaItems[][E_GachaItem] = {
    {"$5,000 Cash", 1212, 0, 5000, 0},
    {"$10,000 Cash", 1212, 0, 10000, 1},
    {"$15,000 Cash", 1212, 0, 15000, 1},
    {"Level Up (+3)", 1212, 1, 3, 2},
    {"10 Coins", 1930, 3, 10, 2},
    {"Katana", 8, 3, 1, 2},
    {"Bunga", 14, 3, 1, 1},
    {"NRG-500", 522, 4, 522, 3},
    {"Sultan", 560, 4, 560, 3}
};

new PlayerText: GachaTextDraw[MAX_PLAYERS][15];

new pGachaRolling[MAX_PLAYERS];
new Timer:pGachaTimer[MAX_PLAYERS] = {Timer:-1, ...};
new pGachaTicks[MAX_PLAYERS];

hook OnPlayerConnect(playerid) {
    pGachaRolling[playerid] = 0;

    GachaTextDraw[playerid][0] = CreatePlayerTextDraw(playerid, 253.000, 150.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][0], 17.000, 18.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][0], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][0], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][0], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][0], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][0], true);

    GachaTextDraw[playerid][1] = CreatePlayerTextDraw(playerid, 369.000, 149.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][1], 18.000, 24.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][1], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][1], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][1], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][1], true);

    GachaTextDraw[playerid][2] = CreatePlayerTextDraw(playerid, 253.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][2], 16.000, 19.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][2], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][2], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][2], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][2], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][2], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][2], true);

    GachaTextDraw[playerid][3] = CreatePlayerTextDraw(playerid, 372.000, 376.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][3], 14.000, 19.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][3], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][3], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][3], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][3], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][3], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][3], true);

    GachaTextDraw[playerid][4] = CreatePlayerTextDraw(playerid, 262.000, 153.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][4], 116.000, 239.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][4], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][4], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][4], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][4], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][4], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][4], true);

    GachaTextDraw[playerid][5] = CreatePlayerTextDraw(playerid, 256.000, 160.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][5], 128.000, 226.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][5], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][5], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][5], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][5], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][5], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][5], true);

    GachaTextDraw[playerid][6] = CreatePlayerTextDraw(playerid, 319.000, 163.000, "ORIONS GACHA");
    PlayerTextDrawLetterSize(playerid, GachaTextDraw[playerid][6], 0.220, 1.299);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][6], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][6], -1916742657);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][6], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][6], 150);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][6], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][6], true);

    GachaTextDraw[playerid][7] = CreatePlayerTextDraw(playerid, 319.000, 220.000, "10 Coin = 1 Spins");
    PlayerTextDrawLetterSize(playerid, GachaTextDraw[playerid][7], 0.220, 1.299);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][7], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][7], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][7], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][7], 150);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][7], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][7], true);

    GachaTextDraw[playerid][8] = CreatePlayerTextDraw(playerid, 280.000, 237.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][8], 78.000, 26.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][8], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][8], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][8], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][8], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][8], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][8], true);

    GachaTextDraw[playerid][9] = CreatePlayerTextDraw(playerid, 280.500, 238.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][9], 76.699, 24.500);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][9], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][9], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][9], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][9], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][9], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][9], true);

    GachaTextDraw[playerid][10] = CreatePlayerTextDraw(playerid, 319.000, 244.000, "Spin Now");
    PlayerTextDrawLetterSize(playerid, GachaTextDraw[playerid][10], 0.190, 1.099);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][10], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][10], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][10], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][10], 150);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][10], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][10], true);

    GachaTextDraw[playerid][11] = CreatePlayerTextDraw(playerid, 320.000, 272.000, "Uang 5-15K (Random)~n~+3 Level~n~10 Coin~n~Katana, Bunga~n~Nrg-500(Rare)~n~Sultan(Rare)");
    PlayerTextDrawLetterSize(playerid, GachaTextDraw[playerid][11], 0.140, 1.099);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][11], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][11], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][11], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][11], 150);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][11], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][11], true);

    GachaTextDraw[playerid][12] = CreatePlayerTextDraw(playerid, 280.000, 349.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][12], 78.000, 26.000);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][12], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][12], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][12], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][12], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][12], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][12], true);

    GachaTextDraw[playerid][13] = CreatePlayerTextDraw(playerid, 280.500, 350.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, GachaTextDraw[playerid][13], 76.699, 24.500);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][13], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][13], -437325313);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][13], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][13], 255);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][13], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][13], true);
    PlayerTextDrawSetSelectable(playerid, GachaTextDraw[playerid][13], true);

    GachaTextDraw[playerid][14] = CreatePlayerTextDraw(playerid, 319.000, 356.000, "SPIN");
    PlayerTextDrawLetterSize(playerid, GachaTextDraw[playerid][14], 0.220, 1.199);
    PlayerTextDrawAlignment(playerid, GachaTextDraw[playerid][14], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, GachaTextDraw[playerid][14], 255);
    PlayerTextDrawSetShadow(playerid, GachaTextDraw[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, GachaTextDraw[playerid][14], 0);
    PlayerTextDrawBackgroundColour(playerid, GachaTextDraw[playerid][14], 150);
    PlayerTextDrawFont(playerid, GachaTextDraw[playerid][14], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, GachaTextDraw[playerid][14], true);
    return 1;
}

HideGachaTD(playerid) {
    for(new x; x < 15; x++) {
        PlayerTextDrawHide(playerid, GachaTextDraw[playerid][x]);
    }
    return 1;
}

timer GachaRoll[GACHA_ROLL_SPEED](playerid) {
    if(pGachaTicks[playerid] >= GACHA_ROLL_DURATION) {
        EndGachaRoll(playerid);
        CancelSelectTextDraw(playerid);
        return;
    }

    new rand = random(sizeof(g_GachaItems));
    
    PlayerTextDrawSetString(playerid, GachaTextDraw[playerid][10], g_GachaItems[rand][gachaItemName]);
    PlayerTextDrawShow(playerid, GachaTextDraw[playerid][10]); 

    PlayerPlaySound(playerid, 1137, 0.0, 0.0, 0.0);

    pGachaTicks[playerid]++;
}

StartGachaRoll(playerid) {
    if(pGachaRolling[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Please wait until the current roll finishes.");
    
    pGachaRolling[playerid] = 1;
    pGachaTicks[playerid] = 0;
    
    pGachaTimer[playerid] = repeat GachaRoll(playerid);
    return 1;
}

EndGachaRoll(playerid) {
    stop pGachaTimer[playerid];
    
    new winIndex = random(sizeof(g_GachaItems));
    
    PlayerTextDrawSetString(playerid, GachaTextDraw[playerid][10], g_GachaItems[winIndex][gachaItemName]);
    PlayerTextDrawShow(playerid, GachaTextDraw[playerid][10]);
    
    PlayerPlaySound(playerid, 1139, 0.0, 0.0, 0.0);
    
    SendClientMessageEx(playerid, -1, ""YELLOW"[Gacha] "WHITE" Kamu mendapatkan %s!", g_GachaItems[winIndex][gachaItemName]);    
    switch(g_GachaItems[winIndex][gachaItemType]) {
        case 0: { // Money
            GivePlayerMoneyEx(playerid, g_GachaItems[winIndex][gachaItemValue]);
        }
        case 1: { // Level Up
            AccountData[playerid][pLevel] += g_GachaItems[winIndex][gachaItemValue];
            SetPlayerScore(playerid, AccountData[playerid][pLevel]);
            
            new query[128];
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_characters` SET `Char_Level` = %d WHERE `pID` = %d", AccountData[playerid][pLevel], AccountData[playerid][pID]);
            mysql_pquery(g_SQL, query);
            
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Level anda meningkat menjadi %d!", AccountData[playerid][pLevel]));
        }
        case 2: { // Senjata
            GivePlayerWeaponEx(playerid, g_GachaItems[winIndex][gachaItemModel], 1, WEAPON_TYPE_PLAYER);
        }
        case 3: { // Inventory Item
            Inventory_Add(playerid, "Coin", g_GachaItems[winIndex][gachaItemModel], g_GachaItems[winIndex][gachaItemValue]);
        }
        case 4: { // Vehicle
            new Float:pos[4];
            GetPlayerPos(playerid, pos[0], pos[1], pos[2]);
            GetPlayerFacingAngle(playerid, pos[3]);
            
            Vehicle_Create(playerid, g_GachaItems[winIndex][gachaItemValue], pos[0], pos[1], pos[2], pos[3], random(255), random(255), GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
            ShowTDN(playerid, NOTIFICATION_SUCCESS, sprintf("Anda mendapatkan kendaraan %s!", g_GachaItems[winIndex][gachaItemName]));
        }
    }

    pGachaRolling[playerid] = 0;
    
    defer CloseGachaTD(playerid);
}

timer CloseGachaTD[2000](playerid) {
    HideGachaTD(playerid);
}

CMD:gacha(playerid, params[]) {
    for(new x; x < 15; x++) PlayerTextDrawShow(playerid, GachaTextDraw[playerid][x]);    
    SelectTextDraw(playerid, -1);
    return 1;
}
