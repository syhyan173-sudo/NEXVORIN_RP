new Text:EmotesTD[24];
new PlayerText:EmotesPTD[MAX_PLAYERS][11];

CreateEmotesTD()
{
    EmotesTD[0] = TextDrawCreate(480.500, 100.000, "LD_BUM:blkdot");
    TextDrawTextSize(EmotesTD[0], 156.000, 17.000);
    TextDrawAlignment(EmotesTD[0], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[0], -577620788);
    TextDrawSetShadow(EmotesTD[0], 0);
    TextDrawSetOutline(EmotesTD[0], 0);
    TextDrawBackgroundColour(EmotesTD[0], 255);
    TextDrawFont(EmotesTD[0], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[0], true);

    EmotesTD[1] = TextDrawCreate(480.500, 52.500, "LD_BUM:blkdot");
    TextDrawTextSize(EmotesTD[1], 156.000, 47.500);
    TextDrawAlignment(EmotesTD[1], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[1], -72336436);
    TextDrawSetShadow(EmotesTD[1], 0);
    TextDrawSetOutline(EmotesTD[1], 0);
    TextDrawBackgroundColour(EmotesTD[1], 255);
    TextDrawFont(EmotesTD[1], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[1], true);

    EmotesTD[2] = TextDrawCreate(557.000, 64.000, "EMOTE LIST");
    TextDrawLetterSize(EmotesTD[2], 0.469, 2.299);
    TextDrawAlignment(EmotesTD[2], TEXT_DRAW_ALIGN:2);
    TextDrawColour(EmotesTD[2], -1);
    TextDrawSetShadow(EmotesTD[2], 1);
    TextDrawSetOutline(EmotesTD[2], 1);
    TextDrawBackgroundColour(EmotesTD[2], 0);
    TextDrawFont(EmotesTD[2], TEXT_DRAW_FONT:3);
    TextDrawSetProportional(EmotesTD[2], true);

    EmotesTD[3] = TextDrawCreate(494.000, 105.000, "Emote Animations");
    TextDrawLetterSize(EmotesTD[3], 0.190, 0.999);
    TextDrawAlignment(EmotesTD[3], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[3], -1);
    TextDrawSetShadow(EmotesTD[3], 1);
    TextDrawSetOutline(EmotesTD[3], 1);
    TextDrawBackgroundColour(EmotesTD[3], 0);
    TextDrawFont(EmotesTD[3], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(EmotesTD[3], true);

    EmotesTD[4] = TextDrawCreate(485.000, 103.000, "LD_BEAT:chit");
    TextDrawTextSize(EmotesTD[4], 6.000, 7.000);
    TextDrawAlignment(EmotesTD[4], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[4], -1);
    TextDrawSetShadow(EmotesTD[4], 0);
    TextDrawSetOutline(EmotesTD[4], 0);
    TextDrawBackgroundColour(EmotesTD[4], 255);
    TextDrawFont(EmotesTD[4], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[4], true);

    EmotesTD[5] = TextDrawCreate(483.000, 108.000, "LD_BEAT:chit");
    TextDrawTextSize(EmotesTD[5], 10.000, 7.000);
    TextDrawAlignment(EmotesTD[5], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[5], -1);
    TextDrawSetShadow(EmotesTD[5], 0);
    TextDrawSetOutline(EmotesTD[5], 0);
    TextDrawBackgroundColour(EmotesTD[5], 255);
    TextDrawFont(EmotesTD[5], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[5], true);

    EmotesTD[6] = TextDrawCreate(480.500, 117.000, "LD_BUM:blkdot");
    TextDrawTextSize(EmotesTD[6], 156.000, 178.000);
    TextDrawAlignment(EmotesTD[6], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[6], 148);
    TextDrawSetShadow(EmotesTD[6], 0);
    TextDrawSetOutline(EmotesTD[6], 0);
    TextDrawBackgroundColour(EmotesTD[6], 255);
    TextDrawFont(EmotesTD[6], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[6], true);

    EmotesTD[7] = TextDrawCreate(480.500, 117.200, "LD_BUM:blkdot"); //1
    TextDrawTextSize(EmotesTD[7], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[7], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[7], 0);
    TextDrawSetShadow(EmotesTD[7], 0);
    TextDrawSetOutline(EmotesTD[7], 0);
    TextDrawBackgroundColour(EmotesTD[7], 255);
    TextDrawFont(EmotesTD[7], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[7], true);
    TextDrawSetSelectable(EmotesTD[7], true);

    EmotesTD[8] = TextDrawCreate(480.500, 133.500, "LD_BUM:blkdot"); //2
    TextDrawTextSize(EmotesTD[8], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[8], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[8], 0);
    TextDrawSetShadow(EmotesTD[8], 0);
    TextDrawSetOutline(EmotesTD[8], 0);
    TextDrawBackgroundColour(EmotesTD[8], 255);
    TextDrawFont(EmotesTD[8], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[8], true);
    TextDrawSetSelectable(EmotesTD[8], true);

    EmotesTD[9] = TextDrawCreate(480.500, 150.199, "LD_BUM:blkdot"); //3
    TextDrawTextSize(EmotesTD[9], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[9], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[9], 0);
    TextDrawSetShadow(EmotesTD[9], 0);
    TextDrawSetOutline(EmotesTD[9], 0);
    TextDrawBackgroundColour(EmotesTD[9], 255);
    TextDrawFont(EmotesTD[9], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[9], true);
    TextDrawSetSelectable(EmotesTD[9], true);

    EmotesTD[10] = TextDrawCreate(480.500, 166.199, "LD_BUM:blkdot"); //4
    TextDrawTextSize(EmotesTD[10], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[10], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[10], 0);
    TextDrawSetShadow(EmotesTD[10], 0);
    TextDrawSetOutline(EmotesTD[10], 0);
    TextDrawBackgroundColour(EmotesTD[10], 255);
    TextDrawFont(EmotesTD[10], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[10], true);
    TextDrawSetSelectable(EmotesTD[10], true);

    EmotesTD[11] = TextDrawCreate(480.500, 182.199, "LD_BUM:blkdot"); //5
    TextDrawTextSize(EmotesTD[11], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[11], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[11], 0);
    TextDrawSetShadow(EmotesTD[11], 0);
    TextDrawSetOutline(EmotesTD[11], 0);
    TextDrawBackgroundColour(EmotesTD[11], 255);
    TextDrawFont(EmotesTD[11], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[11], true);
    TextDrawSetSelectable(EmotesTD[11], true);

    EmotesTD[12] = TextDrawCreate(480.500, 198.199, "LD_BUM:blkdot"); //6
    TextDrawTextSize(EmotesTD[12], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[12], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[12], 0);
    TextDrawSetShadow(EmotesTD[12], 0);
    TextDrawSetOutline(EmotesTD[12], 0);
    TextDrawBackgroundColour(EmotesTD[12], 255);
    TextDrawFont(EmotesTD[12], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[12], true);
    TextDrawSetSelectable(EmotesTD[12], true);

    EmotesTD[13] = TextDrawCreate(480.500, 214.199, "LD_BUM:blkdot"); //7
    TextDrawTextSize(EmotesTD[13], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[13], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[13], 0);
    TextDrawSetShadow(EmotesTD[13], 0);
    TextDrawSetOutline(EmotesTD[13], 0);
    TextDrawBackgroundColour(EmotesTD[13], 255);
    TextDrawFont(EmotesTD[13], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[13], true);
    TextDrawSetSelectable(EmotesTD[13], true);

    EmotesTD[14] = TextDrawCreate(480.500, 230.199, "LD_BUM:blkdot"); //8
    TextDrawTextSize(EmotesTD[14], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[14], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[14], 0);
    TextDrawSetShadow(EmotesTD[14], 0);
    TextDrawSetOutline(EmotesTD[14], 0);
    TextDrawBackgroundColour(EmotesTD[14], 255);
    TextDrawFont(EmotesTD[14], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[14], true);
    TextDrawSetSelectable(EmotesTD[14], true);

    EmotesTD[15] = TextDrawCreate(480.500, 246.199, "LD_BUM:blkdot"); //9
    TextDrawTextSize(EmotesTD[15], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[15], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[15], 0);
    TextDrawSetShadow(EmotesTD[15], 0);
    TextDrawSetOutline(EmotesTD[15], 0);
    TextDrawBackgroundColour(EmotesTD[15], 255);
    TextDrawFont(EmotesTD[15], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[15], true);
    TextDrawSetSelectable(EmotesTD[15], true);

    EmotesTD[16] = TextDrawCreate(480.500, 262.199, "LD_BUM:blkdot"); //10
    TextDrawTextSize(EmotesTD[16], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[16], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[16], 0);
    TextDrawSetShadow(EmotesTD[16], 0);
    TextDrawSetOutline(EmotesTD[16], 0);
    TextDrawBackgroundColour(EmotesTD[16], 255);
    TextDrawFont(EmotesTD[16], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[16], true);
    TextDrawSetSelectable(EmotesTD[16], true);

    EmotesTD[17] = TextDrawCreate(480.500, 278.500, "LD_BUM:blkdot");
    TextDrawTextSize(EmotesTD[17], 156.000, 16.500);
    TextDrawAlignment(EmotesTD[17], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[17], 148);
    TextDrawSetShadow(EmotesTD[17], 0);
    TextDrawSetOutline(EmotesTD[17], 0);
    TextDrawBackgroundColour(EmotesTD[17], 255);
    TextDrawFont(EmotesTD[17], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[17], true);

    EmotesTD[18] = TextDrawCreate(480.500, 297.500, "LD_BUM:blkdot");
    TextDrawTextSize(EmotesTD[18], 156.000, 30.500);
    TextDrawAlignment(EmotesTD[18], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[18], 148);
    TextDrawSetShadow(EmotesTD[18], 0);
    TextDrawSetOutline(EmotesTD[18], 0);
    TextDrawBackgroundColour(EmotesTD[18], 255);
    TextDrawFont(EmotesTD[18], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[18], true);

    EmotesTD[19] = TextDrawCreate(484.000, 302.000, "/e (~g~nama~w~) untuk memainkannya atau klik langsung di atas");
    TextDrawLetterSize(EmotesTD[19], 0.179, 0.999);
    TextDrawTextSize(EmotesTD[19], 620.000, 0.000);
    TextDrawAlignment(EmotesTD[19], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[19], -1);
    TextDrawSetShadow(EmotesTD[19], 1);
    TextDrawSetOutline(EmotesTD[19], 1);
    TextDrawBackgroundColour(EmotesTD[19], 0);
    TextDrawFont(EmotesTD[19], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(EmotesTD[19], true);

    EmotesTD[20] = TextDrawCreate(557.000, 80.000, "Nexvorin Roleplay");
    TextDrawLetterSize(EmotesTD[20], 0.349, 1.499);
    TextDrawAlignment(EmotesTD[20], TEXT_DRAW_ALIGN:2);
    TextDrawColour(EmotesTD[20], -1);
    TextDrawSetShadow(EmotesTD[20], 1);
    TextDrawSetOutline(EmotesTD[20], 1);
    TextDrawBackgroundColour(EmotesTD[20], 0);
    TextDrawFont(EmotesTD[20], TEXT_DRAW_FONT:0);
    TextDrawSetProportional(EmotesTD[20], true);

    EmotesTD[21] = TextDrawCreate(599.000, 280.600, "NEXT >"); //next
    TextDrawLetterSize(EmotesTD[21], 0.220, 1.199);
    TextDrawTextSize(EmotesTD[21], 628.000, 12.000);
    TextDrawAlignment(EmotesTD[21], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[21], -1);
    TextDrawSetShadow(EmotesTD[21], 1);
    TextDrawSetOutline(EmotesTD[21], 1);
    TextDrawBackgroundColour(EmotesTD[21], 0);
    TextDrawFont(EmotesTD[21], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(EmotesTD[21], true);
    TextDrawSetSelectable(EmotesTD[21], true);

    EmotesTD[22] = TextDrawCreate(490.000, 280.600, "< PREV"); //prev
    TextDrawLetterSize(EmotesTD[22], 0.220, 1.199);
    TextDrawTextSize(EmotesTD[22], 519.000, 12.000);
    TextDrawAlignment(EmotesTD[22], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[22], -1);
    TextDrawSetShadow(EmotesTD[22], 1);
    TextDrawSetOutline(EmotesTD[22], 1);
    TextDrawBackgroundColour(EmotesTD[22], 0);
    TextDrawFont(EmotesTD[22], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(EmotesTD[22], true);
    TextDrawSetSelectable(EmotesTD[22], true);

    EmotesTD[23] = TextDrawCreate(552.000, 279.500, "LD_BEAT:cross"); //close
    TextDrawTextSize(EmotesTD[23], 12.000, 15.000);
    TextDrawAlignment(EmotesTD[23], TEXT_DRAW_ALIGN:1);
    TextDrawColour(EmotesTD[23], -1);
    TextDrawSetShadow(EmotesTD[23], 0);
    TextDrawSetOutline(EmotesTD[23], 0);
    TextDrawBackgroundColour(EmotesTD[23], 255);
    TextDrawFont(EmotesTD[23], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(EmotesTD[23], true);
    TextDrawSetSelectable(EmotesTD[23], true);
}

CreateEmotesPTD(playerid)
{
    EmotesPTD[playerid][0] = CreatePlayerTextDraw(playerid, 483.500, 120.000, "Emote 1");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][0], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][0], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][0], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][0], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][0], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][0], true);

    EmotesPTD[playerid][1] = CreatePlayerTextDraw(playerid, 483.500, 136.000, "Emote 2");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][1], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][1], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][1], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][1], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][1], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][1], true);

    EmotesPTD[playerid][2] = CreatePlayerTextDraw(playerid, 483.500, 152.000, "Emote 3");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][2], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][2], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][2], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][2], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][2], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][2], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][2], true);

    EmotesPTD[playerid][3] = CreatePlayerTextDraw(playerid, 483.500, 168.000, "Emote 4");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][3], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][3], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][3], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][3], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][3], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][3], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][3], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][3], true);

    EmotesPTD[playerid][4] = CreatePlayerTextDraw(playerid, 483.500, 184.000, "Emote 5");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][4], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][4], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][4], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][4], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][4], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][4], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][4], true);

    EmotesPTD[playerid][5] = CreatePlayerTextDraw(playerid, 483.500, 200.000, "Emote 6");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][5], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][5], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][5], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][5], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][5], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][5], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][5], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][5], true);

    EmotesPTD[playerid][6] = CreatePlayerTextDraw(playerid, 483.500, 216.000, "Emote 7");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][6], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][6], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][6], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][6], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][6], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][6], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][6], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][6], true);

    EmotesPTD[playerid][7] = CreatePlayerTextDraw(playerid, 483.500, 232.000, "Emote 8");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][7], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][7], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][7], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][7], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][7], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][7], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][7], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][7], true);

    EmotesPTD[playerid][8] = CreatePlayerTextDraw(playerid, 483.500, 248.000, "Emote 9");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][8], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][8], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][8], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][8], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][8], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][8], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][8], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][8], true);

    EmotesPTD[playerid][9] = CreatePlayerTextDraw(playerid, 483.500, 264.000, "Emote 10");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][9], 0.210, 1.099);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][9], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][9], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][9], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][9], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][9], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][9], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][9], true);

    EmotesPTD[playerid][10] = CreatePlayerTextDraw(playerid, 633.000, 105.000, "200 / 200");
    PlayerTextDrawLetterSize(playerid, EmotesPTD[playerid][10], 0.190, 0.999);
    PlayerTextDrawAlignment(playerid, EmotesPTD[playerid][10], TEXT_DRAW_ALIGN:3);
    PlayerTextDrawColour(playerid, EmotesPTD[playerid][10], -1);
    PlayerTextDrawSetShadow(playerid, EmotesPTD[playerid][10], 1);
    PlayerTextDrawSetOutline(playerid, EmotesPTD[playerid][10], 1);
    PlayerTextDrawBackgroundColour(playerid, EmotesPTD[playerid][10], 0);
    PlayerTextDrawFont(playerid, EmotesPTD[playerid][10], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, EmotesPTD[playerid][10], true);
}