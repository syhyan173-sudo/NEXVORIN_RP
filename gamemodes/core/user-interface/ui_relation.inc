new PlayerText: RelationTD[MAX_PLAYERS][29];

CreateRelationTD(playerid)
{
    RelationTD[playerid][0] = CreatePlayerTextDraw(playerid, 270.000, -173.000, "Gambar teks baru");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][0], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][0], 1);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][0], 1);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][0], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][0], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][0], true);

    RelationTD[playerid][1] = CreatePlayerTextDraw(playerid, 188.000, 352.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][1], 262.000, 3.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][1], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][1], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][1], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][1], true);

    RelationTD[playerid][2] = CreatePlayerTextDraw(playerid, 188.000, 352.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][2], 262.000, 3.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][2], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][2], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][2], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][2], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][2], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][2], true);

    RelationTD[playerid][3] = CreatePlayerTextDraw(playerid, 223.000, 358.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][3], 34.000, 19.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][3], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][3], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][3], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][3], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][3], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][3], true);

    RelationTD[playerid][4] = CreatePlayerTextDraw(playerid, 305.000, 358.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][4], 34.000, 19.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][4], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][4], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][4], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][4], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][4], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][4], true);

    RelationTD[playerid][5] = CreatePlayerTextDraw(playerid, 387.000, 358.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][5], 34.000, 19.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][5], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][5], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][5], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][5], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][5], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][5], true);

    RelationTD[playerid][6] = CreatePlayerTextDraw(playerid, 229.000, 363.000, "VIP 30day");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][6], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][6], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][6], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][6], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][6], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][6], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][6], true);

    RelationTD[playerid][7] = CreatePlayerTextDraw(playerid, 311.000, 363.000, "VIP 30day");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][7], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][7], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][7], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][7], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][7], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][7], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][7], true);

    RelationTD[playerid][8] = CreatePlayerTextDraw(playerid, 392.000, 363.000, "House large");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][8], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][8], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][8], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][8], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][8], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][8], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][8], true);

    RelationTD[playerid][9] = CreatePlayerTextDraw(playerid, 231.000, 341.000, "30Hari");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][9], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][9], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][9], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][9], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][9], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][9], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][9], true);

    RelationTD[playerid][10] = CreatePlayerTextDraw(playerid, 315.000, 341.000, "60Hari");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][10], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][10], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][10], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][10], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][10], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][10], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][10], true);

    RelationTD[playerid][11] = CreatePlayerTextDraw(playerid, 398.000, 341.000, "90Hari");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][11], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][11], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][11], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][11], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][11], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][11], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][11], true);

    RelationTD[playerid][12] = CreatePlayerTextDraw(playerid, 304.000, 326.000, "REWARD COUPLE");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][12], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][12], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][12], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][12], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][12], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][12], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][12], true);

    RelationTD[playerid][13] = CreatePlayerTextDraw(playerid, 300.000, 205.000, "HUD:radar_girlfriend");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][13], 37.000, 39.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][13], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][13], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][13], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][13], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][13], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][13], true);

    RelationTD[playerid][14] = CreatePlayerTextDraw(playerid, 312.000, 222.000, "1 Hari");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][14], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][14], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][14], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][14], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][14], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][14], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][14], true);

    RelationTD[playerid][15] = CreatePlayerTextDraw(playerid, 153.000, 157.000, "_");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][15], 169.000, 170.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][15], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][15], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][15], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][15], 0);
    PlayerTextDrawFont(playerid, RelationTD[playerid][15], TEXT_DRAW_FONT:5);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][15], false);
    PlayerTextDrawSetPreviewModel(playerid, RelationTD[playerid][15], 60);
    PlayerTextDrawSetPreviewRot(playerid, RelationTD[playerid][15], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, RelationTD[playerid][15], 0, 0);

    RelationTD[playerid][16] = CreatePlayerTextDraw(playerid, 319.000, 157.000, "_");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][16], 169.000, 170.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][16], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][16], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][16], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][16], 0);
    PlayerTextDrawFont(playerid, RelationTD[playerid][16], TEXT_DRAW_FONT:5);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][16], false);
    PlayerTextDrawSetPreviewModel(playerid, RelationTD[playerid][16], 60);
    PlayerTextDrawSetPreviewRot(playerid, RelationTD[playerid][16], 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, RelationTD[playerid][16], 0, 0);

    RelationTD[playerid][17] = CreatePlayerTextDraw(playerid, 237.000, 149.000, "Frans_Kesten");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][17], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][17], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][17], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][17], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][17], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][17], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][17], true);

    RelationTD[playerid][18] = CreatePlayerTextDraw(playerid, 404.000, 149.000, "Alvian_Kontol");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][18], 0.129, 0.899);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][18], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][18], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][18], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][18], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][18], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][18], true);

    RelationTD[playerid][19] = CreatePlayerTextDraw(playerid, 319.000, 166.000, "DUO PATNER");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][19], 0.160, 1.199);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][19], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][19], 2147472639);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][19], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][19], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][19], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][19], true);

    RelationTD[playerid][20] = CreatePlayerTextDraw(playerid, 321.000, 175.000, "Jangan salah pilih pasangan nantik nangis");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][20], 0.119, 0.799);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][20], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][20], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][20], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][20], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][20], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][20], true);

    RelationTD[playerid][21] = CreatePlayerTextDraw(playerid, 302.000, 264.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][21], 38.000, 19.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][21], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][21], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][21], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][21], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][21], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][21], true);
    PlayerTextDrawSetSelectable(playerid, RelationTD[playerid][21], true);

    RelationTD[playerid][22] = CreatePlayerTextDraw(playerid, 321.000, 270.000, "Putuskan Afinitas");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][22], 0.119, 0.799);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][22], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][22], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][22], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][22], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][22], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][22], true);

    RelationTD[playerid][23] = CreatePlayerTextDraw(playerid, 247.000, 140.000, "HUD:radar_girlfriend");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][23], 9.000, 8.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][23], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][23], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][23], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][23], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][23], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][23], true);

    RelationTD[playerid][24] = CreatePlayerTextDraw(playerid, 270.000, 139.000, "Iya sayang");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][24], 0.119, 0.799);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][24], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][24], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][24], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][24], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][24], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][24], true);

    RelationTD[playerid][25] = CreatePlayerTextDraw(playerid, 385.000, 140.000, "HUD:radar_girlfriend");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][25], 9.000, 8.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][25], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][25], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][25], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][25], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][25], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][25], true);

    RelationTD[playerid][26] = CreatePlayerTextDraw(playerid, 372.000, 139.000, "Hai sayang");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][26], 0.119, 0.799);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][26], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][26], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][26], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][26], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][26], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][26], true);

    RelationTD[playerid][27] = CreatePlayerTextDraw(playerid, 451.000, 326.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, RelationTD[playerid][27], 18.000, 19.000);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][27], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RelationTD[playerid][27], 100);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][27], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][27], 255);
    PlayerTextDrawFont(playerid, RelationTD[playerid][27], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][27], true);
    PlayerTextDrawSetSelectable(playerid, RelationTD[playerid][27], true);

    RelationTD[playerid][28] = CreatePlayerTextDraw(playerid, 460.000, 332.000, "Close");
    PlayerTextDrawLetterSize(playerid, RelationTD[playerid][28], 0.119, 0.799);
    PlayerTextDrawAlignment(playerid, RelationTD[playerid][28], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RelationTD[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, RelationTD[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, RelationTD[playerid][28], 0);
    PlayerTextDrawBackgroundColour(playerid, RelationTD[playerid][28], 150);
    PlayerTextDrawFont(playerid, RelationTD[playerid][28], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, RelationTD[playerid][28], true);
}

ShowRelationTD(playerid)
{
    for(new x; x < 29; x++) PlayerTextDrawShow(playerid, RelationTD[playerid][x]);
}

HideRelationTD(playerid)
{
    for(new x; x < 29; x++) PlayerTextDrawHide(playerid, RelationTD[playerid][x]);
}