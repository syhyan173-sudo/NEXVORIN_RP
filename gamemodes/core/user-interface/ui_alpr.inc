
new Text: ALPRTD[14];
new PlayerText: ALPRPTD[MAX_PLAYERS][3];

CreateALPRTD()
{
    ALPRTD[0] = TextDrawCreate(270.000, -103.000, "Gambar teks baru");
    TextDrawLetterSize(ALPRTD[0], 0.300, 1.500);
    TextDrawAlignment(ALPRTD[0], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[0], -1);
    TextDrawSetShadow(ALPRTD[0], 1);
    TextDrawSetOutline(ALPRTD[0], 1);
    TextDrawBackgroundColour(ALPRTD[0], 150);
    TextDrawFont(ALPRTD[0], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(ALPRTD[0], true);

    ALPRTD[1] = TextDrawCreate(247.000, 353.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[1], 142.000, 47.000);
    TextDrawAlignment(ALPRTD[1], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[1], 724382207);
    TextDrawSetShadow(ALPRTD[1], 0);
    TextDrawSetOutline(ALPRTD[1], 0);
    TextDrawBackgroundColour(ALPRTD[1], 255);
    TextDrawFont(ALPRTD[1], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[1], true);

    ALPRTD[2] = TextDrawCreate(248.000, 354.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[2], 140.000, 12.000);
    TextDrawAlignment(ALPRTD[2], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[2], 825440255);
    TextDrawSetShadow(ALPRTD[2], 0);
    TextDrawSetOutline(ALPRTD[2], 0);
    TextDrawBackgroundColour(ALPRTD[2], 255);
    TextDrawFont(ALPRTD[2], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[2], true);

    ALPRTD[3] = TextDrawCreate(249.000, 355.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[3], 11.000, 11.000);
    TextDrawAlignment(ALPRTD[3], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[3], 2147472639);
    TextDrawSetShadow(ALPRTD[3], 0);
    TextDrawSetOutline(ALPRTD[3], 0);
    TextDrawBackgroundColour(ALPRTD[3], 255);
    TextDrawFont(ALPRTD[3], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[3], true);

    ALPRTD[4] = TextDrawCreate(251.000, 357.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[4], 7.000, 2.000);
    TextDrawAlignment(ALPRTD[4], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[4], -1);
    TextDrawSetShadow(ALPRTD[4], 0);
    TextDrawSetOutline(ALPRTD[4], 0);
    TextDrawBackgroundColour(ALPRTD[4], 255);
    TextDrawFont(ALPRTD[4], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[4], true);

    ALPRTD[5] = TextDrawCreate(251.000, 360.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[5], 7.000, 1.000);
    TextDrawAlignment(ALPRTD[5], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[5], -1);
    TextDrawSetShadow(ALPRTD[5], 0);
    TextDrawSetOutline(ALPRTD[5], 0);
    TextDrawBackgroundColour(ALPRTD[5], 255);
    TextDrawFont(ALPRTD[5], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[5], true);

    ALPRTD[6] = TextDrawCreate(251.000, 362.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[6], 7.000, 2.000);
    TextDrawAlignment(ALPRTD[6], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[6], -1);
    TextDrawSetShadow(ALPRTD[6], 0);
    TextDrawSetOutline(ALPRTD[6], 0);
    TextDrawBackgroundColour(ALPRTD[6], 255);
    TextDrawFont(ALPRTD[6], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[6], true);

    ALPRTD[7] = TextDrawCreate(263.000, 355.000, "ALPR - KEPOLISIAN - NEXVORIN");
    TextDrawLetterSize(ALPRTD[7], 0.150, 0.999);
    TextDrawAlignment(ALPRTD[7], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[7], -1);
    TextDrawSetShadow(ALPRTD[7], 0);
    TextDrawSetOutline(ALPRTD[7], 0);
    TextDrawBackgroundColour(ALPRTD[7], 150);
    TextDrawFont(ALPRTD[7], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(ALPRTD[7], true);

    ALPRTD[8] = TextDrawCreate(248.000, 368.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[8], 43.000, 23.000);
    TextDrawAlignment(ALPRTD[8], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[8], 825440255);
    TextDrawSetShadow(ALPRTD[8], 0);
    TextDrawSetOutline(ALPRTD[8], 0);
    TextDrawBackgroundColour(ALPRTD[8], 255);
    TextDrawFont(ALPRTD[8], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[8], true);

    ALPRTD[9] = TextDrawCreate(297.000, 368.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[9], 43.000, 23.000);
    TextDrawAlignment(ALPRTD[9], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[9], 825440255);
    TextDrawSetShadow(ALPRTD[9], 0);
    TextDrawSetOutline(ALPRTD[9], 0);
    TextDrawBackgroundColour(ALPRTD[9], 255);
    TextDrawFont(ALPRTD[9], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[9], true);

    ALPRTD[10] = TextDrawCreate(345.000, 368.000, "LD_BUM:blkdot");
    TextDrawTextSize(ALPRTD[10], 43.000, 23.000);
    TextDrawAlignment(ALPRTD[10], TEXT_DRAW_ALIGN:1);
    TextDrawColour(ALPRTD[10], 825440255);
    TextDrawSetShadow(ALPRTD[10], 0);
    TextDrawSetOutline(ALPRTD[10], 0);
    TextDrawBackgroundColour(ALPRTD[10], 255);
    TextDrawFont(ALPRTD[10], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(ALPRTD[10], true);

    ALPRTD[11] = TextDrawCreate(268.000, 392.000, "Kecepatan target");
    TextDrawLetterSize(ALPRTD[11], 0.070, 0.598);
    TextDrawAlignment(ALPRTD[11], TEXT_DRAW_ALIGN:2);
    TextDrawColour(ALPRTD[11], -1);
    TextDrawSetShadow(ALPRTD[11], 0);
    TextDrawSetOutline(ALPRTD[11], 0);
    TextDrawBackgroundColour(ALPRTD[11], 150);
    TextDrawFont(ALPRTD[11], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(ALPRTD[11], true);

    ALPRTD[12] = TextDrawCreate(317.000, 392.000, "Plat kendaraan");
    TextDrawLetterSize(ALPRTD[12], 0.070, 0.598);
    TextDrawAlignment(ALPRTD[12], TEXT_DRAW_ALIGN:2);
    TextDrawColour(ALPRTD[12], -1);
    TextDrawSetShadow(ALPRTD[12], 0);
    TextDrawSetOutline(ALPRTD[12], 0);
    TextDrawBackgroundColour(ALPRTD[12], 150);
    TextDrawFont(ALPRTD[12], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(ALPRTD[12], true);

    ALPRTD[13] = TextDrawCreate(366.000, 392.000, "Nama kendaraan");
    TextDrawLetterSize(ALPRTD[13], 0.070, 0.598);
    TextDrawAlignment(ALPRTD[13], TEXT_DRAW_ALIGN:2);
    TextDrawColour(ALPRTD[13], -1);
    TextDrawSetShadow(ALPRTD[13], 0);
    TextDrawSetOutline(ALPRTD[13], 0);
    TextDrawBackgroundColour(ALPRTD[13], 150);
    TextDrawFont(ALPRTD[13], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(ALPRTD[13], true);
}

CreateALPRPTD(playerid)
{
    ALPRPTD[playerid][0] = CreatePlayerTextDraw(playerid, 269.000, 372.000, "000");
    PlayerTextDrawLetterSize(playerid, ALPRPTD[playerid][0], 0.300, 1.500);
    PlayerTextDrawAlignment(playerid, ALPRPTD[playerid][0], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, ALPRPTD[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, ALPRPTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, ALPRPTD[playerid][0], 0);
    PlayerTextDrawBackgroundColour(playerid, ALPRPTD[playerid][0], 150);
    PlayerTextDrawFont(playerid, ALPRPTD[playerid][0], TEXT_DRAW_FONT:3);
    PlayerTextDrawSetProportional(playerid, ALPRPTD[playerid][0], true);

    ALPRPTD[playerid][1] = CreatePlayerTextDraw(playerid, 319.000, 373.000, "H - 45555 - QQ");
    PlayerTextDrawLetterSize(playerid, ALPRPTD[playerid][1], 0.119, 1.299);
    PlayerTextDrawAlignment(playerid, ALPRPTD[playerid][1], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, ALPRPTD[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, ALPRPTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, ALPRPTD[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, ALPRPTD[playerid][1], 150);
    PlayerTextDrawFont(playerid, ALPRPTD[playerid][1], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, ALPRPTD[playerid][1], true);

    ALPRPTD[playerid][2] = CreatePlayerTextDraw(playerid, 366.000, 373.000, "SULTAN");
    PlayerTextDrawLetterSize(playerid, ALPRPTD[playerid][2], 0.119, 1.299);
    PlayerTextDrawAlignment(playerid, ALPRPTD[playerid][2], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, ALPRPTD[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, ALPRPTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, ALPRPTD[playerid][2], 0);
    PlayerTextDrawBackgroundColour(playerid, ALPRPTD[playerid][2], 150);
    PlayerTextDrawFont(playerid, ALPRPTD[playerid][2], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, ALPRPTD[playerid][2], true);
}

ShowALPRTD(playerid)
{
    for(new x; x < 14; x++)
    {
        TextDrawShowForPlayer(playerid, ALPRTD[x]);
    }
    PlayerTextDrawShow(playerid, ALPRPTD[playerid][0]);
    PlayerTextDrawShow(playerid, ALPRPTD[playerid][1]);
    PlayerTextDrawShow(playerid, ALPRPTD[playerid][2]);
    
}

HideALPRTD(playerid)
{
    for(new x; x < 14; x++)
    {
        TextDrawHideForPlayer(playerid, ALPRTD[x]);
    }
    PlayerTextDrawHide(playerid, ALPRPTD[playerid][0]);
    PlayerTextDrawHide(playerid, ALPRPTD[playerid][1]);
    PlayerTextDrawHide(playerid, ALPRPTD[playerid][2]);
}