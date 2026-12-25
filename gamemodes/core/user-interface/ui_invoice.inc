
new PlayerText: InvoiceTD[MAX_PLAYERS][37];


CreateInvoiceTD(playerid)
{
    InvoiceTD[playerid][0] = CreatePlayerTextDraw(playerid, 153.000, -222.000, "Gambar teks baru");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][0], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][0], 1);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][0], 1);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][0], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][0], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][0], true);

    InvoiceTD[playerid][1] = CreatePlayerTextDraw(playerid, 136.000, 149.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][1], 134.000, 173.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][1], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][1], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][1], true);

    InvoiceTD[playerid][2] = CreatePlayerTextDraw(playerid, 136.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][2], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][2], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][2], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][2], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][2], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][2], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][2], true);

    InvoiceTD[playerid][3] = CreatePlayerTextDraw(playerid, 144.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][3], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][3], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][3], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][3], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][3], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][3], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][3], true);

    InvoiceTD[playerid][4] = CreatePlayerTextDraw(playerid, 152.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][4], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][4], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][4], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][4], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][4], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][4], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][4], true);

    InvoiceTD[playerid][5] = CreatePlayerTextDraw(playerid, 160.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][5], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][5], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][5], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][5], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][5], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][5], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][5], true);

    InvoiceTD[playerid][6] = CreatePlayerTextDraw(playerid, 168.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][6], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][6], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][6], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][6], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][6], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][6], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][6], true);

    InvoiceTD[playerid][7] = CreatePlayerTextDraw(playerid, 176.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][7], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][7], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][7], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][7], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][7], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][7], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][7], true);

    InvoiceTD[playerid][8] = CreatePlayerTextDraw(playerid, 184.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][8], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][8], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][8], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][8], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][8], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][8], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][8], true);

    InvoiceTD[playerid][9] = CreatePlayerTextDraw(playerid, 191.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][9], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][9], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][9], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][9], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][9], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][9], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][9], true);

    InvoiceTD[playerid][10] = CreatePlayerTextDraw(playerid, 199.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][10], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][10], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][10], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][10], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][10], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][10], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][10], true);

    InvoiceTD[playerid][11] = CreatePlayerTextDraw(playerid, 207.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][11], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][11], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][11], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][11], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][11], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][11], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][11], true);

    InvoiceTD[playerid][12] = CreatePlayerTextDraw(playerid, 215.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][12], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][12], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][12], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][12], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][12], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][12], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][12], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][12], true);

    InvoiceTD[playerid][13] = CreatePlayerTextDraw(playerid, 223.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][13], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][13], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][13], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][13], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][13], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][13], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][13], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][13], true);

    InvoiceTD[playerid][14] = CreatePlayerTextDraw(playerid, 231.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][14], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][14], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][14], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][14], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][14], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][14], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][14], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][14], true);

    InvoiceTD[playerid][15] = CreatePlayerTextDraw(playerid, 239.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][15], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][15], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][15], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][15], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][15], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][15], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][15], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][15], true);

    InvoiceTD[playerid][16] = CreatePlayerTextDraw(playerid, 247.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][16], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][16], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][16], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][16], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][16], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][16], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][16], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][16], true);

    InvoiceTD[playerid][17] = CreatePlayerTextDraw(playerid, 255.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][17], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][17], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][17], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][17], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][17], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][17], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][17], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][17], true);

    InvoiceTD[playerid][18] = CreatePlayerTextDraw(playerid, 265.000, 142.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][18], 5.000, 188.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][18], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][18], -74);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][18], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][18], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][18], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][18], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][18], true);

    InvoiceTD[playerid][19] = CreatePlayerTextDraw(playerid, 180.000, 157.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][19], 12.000, 14.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][19], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][19], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][19], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][19], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][19], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][19], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][19], true);

    InvoiceTD[playerid][20] = CreatePlayerTextDraw(playerid, 181.000, 158.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][20], 10.000, 12.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][20], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][20], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][20], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][20], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][20], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][20], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][20], true);

    InvoiceTD[playerid][21] = CreatePlayerTextDraw(playerid, 183.000, 160.000, "$");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][21], 0.250, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][21], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][21], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][21], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][21], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][21], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][21], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][21], true);

    InvoiceTD[playerid][22] = CreatePlayerTextDraw(playerid, 193.000, 160.000, "Invoice #1");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][22], 0.160, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][22], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][22], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][22], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][22], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][22], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][22], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][22], true);

    InvoiceTD[playerid][23] = CreatePlayerTextDraw(playerid, 142.000, 183.000, "Kamu di kenakan biaya berobat sebesar");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][23], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][23], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][23], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][23], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][23], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][23], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][23], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][23], true);

    InvoiceTD[playerid][24] = CreatePlayerTextDraw(playerid, 248.000, 183.000, "15,000");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][24], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][24], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][24], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][24], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][24], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][24], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][24], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][24], true);

    InvoiceTD[playerid][25] = CreatePlayerTextDraw(playerid, 142.000, 202.000, "Total :");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][25], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][25], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][25], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][25], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][25], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][25], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][25], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][25], true);

    InvoiceTD[playerid][26] = CreatePlayerTextDraw(playerid, 248.000, 202.000, "15,000");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][26], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][26], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][26], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][26], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][26], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][26], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][26], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][26], true);

    InvoiceTD[playerid][27] = CreatePlayerTextDraw(playerid, 173.000, 264.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][27], 15.000, 17.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][27], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][27], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][27], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][27], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][27], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][27], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][27], true);

    InvoiceTD[playerid][28] = CreatePlayerTextDraw(playerid, 174.000, 265.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][28], 13.000, 15.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][28], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][28], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][28], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][28], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][28], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][28], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][28], true);
    PlayerTextDrawSetSelectable(playerid, InvoiceTD[playerid][28], true);

    InvoiceTD[playerid][29] = CreatePlayerTextDraw(playerid, 188.000, 268.000, "Bank");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][29], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][29], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][29], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][29], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][29], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][29], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][29], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][29], true);

    InvoiceTD[playerid][30] = CreatePlayerTextDraw(playerid, 201.000, 264.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][30], 15.000, 17.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][30], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][30], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][30], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][30], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][30], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][30], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][30], true);

    InvoiceTD[playerid][31] = CreatePlayerTextDraw(playerid, 202.000, 265.000, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][31], 13.000, 15.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][31], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][31], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][31], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][31], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][31], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][31], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][31], true);
    PlayerTextDrawSetSelectable(playerid, InvoiceTD[playerid][31], true);

    InvoiceTD[playerid][32] = CreatePlayerTextDraw(playerid, 216.000, 268.000, "Cash");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][32], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][32], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][32], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][32], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][32], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][32], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][32], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][32], true);

    InvoiceTD[playerid][33] = CreatePlayerTextDraw(playerid, 144.000, 298.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][33], 118.000, 16.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][33], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][33], -1448498689);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][33], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][33], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][33], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][33], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][33], true);

    InvoiceTD[playerid][34] = CreatePlayerTextDraw(playerid, 145.000, 299.000, "LD_BUM:blkdot");
    PlayerTextDrawTextSize(playerid, InvoiceTD[playerid][34], 116.000, 14.000);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][34], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][34], -1);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][34], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][34], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][34], 255);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][34], TEXT_DRAW_FONT:4);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][34], true);
    PlayerTextDrawSetSelectable(playerid, InvoiceTD[playerid][34], true);

    InvoiceTD[playerid][35] = CreatePlayerTextDraw(playerid, 186.000, 301.000, "Bayar Invoice");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][35], 0.140, 0.899);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][35], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][35], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][35], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][35], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][35], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][35], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][35], true);

    InvoiceTD[playerid][36] = CreatePlayerTextDraw(playerid, 186.000, 254.000, "Metode Pembayaran");
    PlayerTextDrawLetterSize(playerid, InvoiceTD[playerid][36], 0.090, 0.799);
    PlayerTextDrawAlignment(playerid, InvoiceTD[playerid][36], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, InvoiceTD[playerid][36], 255);
    PlayerTextDrawSetShadow(playerid, InvoiceTD[playerid][36], 0);
    PlayerTextDrawSetOutline(playerid, InvoiceTD[playerid][36], 0);
    PlayerTextDrawBackgroundColour(playerid, InvoiceTD[playerid][36], 150);
    PlayerTextDrawFont(playerid, InvoiceTD[playerid][36], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, InvoiceTD[playerid][36], true);
}

ShowInvoiceTD(playerid)
{
    for(new x; x < 37; x++)
    {
        PlayerTextDrawShow(playerid, InvoiceTD[playerid][x]);
    }
}

HideInvoiceTD(playerid)
{
    for(new x; x < 37; x++)
    {
        PlayerTextDrawHide(playerid, InvoiceTD[playerid][x]);
    }
}

