new Text: DashboardTD[24];
new PlayerText: DashboardPTD[MAX_PLAYERS][2];

CreateDashboardTD()
{
    DashboardTD[0] = TextDrawCreate(270.000, -244.000, "Gambar teks baru");
    TextDrawLetterSize(DashboardTD[0], 0.300, 1.500);
    TextDrawAlignment(DashboardTD[0], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[0], -1);
    TextDrawSetShadow(DashboardTD[0], 1);
    TextDrawSetOutline(DashboardTD[0], 1);
    TextDrawBackgroundColour(DashboardTD[0], 150);
    TextDrawFont(DashboardTD[0], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[0], true);

    DashboardTD[1] = TextDrawCreate(202.000, 150.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[1], 233.000, 166.000);
    TextDrawAlignment(DashboardTD[1], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[1], 724382975);
    TextDrawSetShadow(DashboardTD[1], 0);
    TextDrawSetOutline(DashboardTD[1], 0);
    TextDrawBackgroundColour(DashboardTD[1], 255);
    TextDrawFont(DashboardTD[1], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[1], true);

    DashboardTD[2] = TextDrawCreate(206.000, 155.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[2], 41.000, 52.000);
    TextDrawAlignment(DashboardTD[2], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[2], 825440255);
    TextDrawSetShadow(DashboardTD[2], 0);
    TextDrawSetOutline(DashboardTD[2], 0);
    TextDrawBackgroundColour(DashboardTD[2], 255);
    TextDrawFont(DashboardTD[2], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[2], true);

    DashboardTD[3] = TextDrawCreate(210.000, 154.000, "LD_BEAT:chit");
    TextDrawTextSize(DashboardTD[3], 32.000, 33.000);
    TextDrawAlignment(DashboardTD[3], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[3], -1);
    TextDrawSetShadow(DashboardTD[3], 0);
    TextDrawSetOutline(DashboardTD[3], 0);
    TextDrawBackgroundColour(DashboardTD[3], 255);
    TextDrawFont(DashboardTD[3], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[3], true);

    DashboardTD[4] = TextDrawCreate(205.000, 178.000, "LD_BEAT:chit");
    TextDrawTextSize(DashboardTD[4], 43.000, 28.000);
    TextDrawAlignment(DashboardTD[4], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[4], -1);
    TextDrawSetShadow(DashboardTD[4], 0);
    TextDrawSetOutline(DashboardTD[4], 0);
    TextDrawBackgroundColour(DashboardTD[4], 255);
    TextDrawFont(DashboardTD[4], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[4], true);

    DashboardTD[5] = TextDrawCreate(249.000, 180.000, "Nama:");
    TextDrawLetterSize(DashboardTD[5], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[5], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[5], -1);
    TextDrawSetShadow(DashboardTD[5], 0);
    TextDrawSetOutline(DashboardTD[5], 0);
    TextDrawBackgroundColour(DashboardTD[5], 150);
    TextDrawFont(DashboardTD[5], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[5], true);

    DashboardTD[6] = TextDrawCreate(249.000, 190.000, "Jabatan:");
    TextDrawLetterSize(DashboardTD[6], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[6], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[6], -1);
    TextDrawSetShadow(DashboardTD[6], 0);
    TextDrawSetOutline(DashboardTD[6], 0);
    TextDrawBackgroundColour(DashboardTD[6], 150);
    TextDrawFont(DashboardTD[6], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[6], true);

    DashboardTD[7] = TextDrawCreate(249.000, 200.000, "Account: Admin");
    TextDrawLetterSize(DashboardTD[7], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[7], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[7], -1);
    TextDrawSetShadow(DashboardTD[7], 0);
    TextDrawSetOutline(DashboardTD[7], 0);
    TextDrawBackgroundColour(DashboardTD[7], 150);
    TextDrawFont(DashboardTD[7], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[7], true);

    DashboardTD[8] = TextDrawCreate(248.000, 155.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[8], 186.000, 14.000);
    TextDrawAlignment(DashboardTD[8], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[8], 1314085887);
    TextDrawSetShadow(DashboardTD[8], 0);
    TextDrawSetOutline(DashboardTD[8], 0);
    TextDrawBackgroundColour(DashboardTD[8], 255);
    TextDrawFont(DashboardTD[8], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[8], true);

    DashboardTD[9] = TextDrawCreate(251.000, 157.000, "DHASBOARD_ADMIN_EMS");
    TextDrawLetterSize(DashboardTD[9], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[9], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[9], -1);
    TextDrawSetShadow(DashboardTD[9], 0);
    TextDrawSetOutline(DashboardTD[9], 0);
    TextDrawBackgroundColour(DashboardTD[9], 150);
    TextDrawFont(DashboardTD[9], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[9], true);

    DashboardTD[10] = TextDrawCreate(421.000, 156.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[10], 12.000, 12.000);
    TextDrawAlignment(DashboardTD[10], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[10], 2147472639);
    TextDrawSetShadow(DashboardTD[10], 0);
    TextDrawSetOutline(DashboardTD[10], 0);
    TextDrawBackgroundColour(DashboardTD[10], 255);
    TextDrawFont(DashboardTD[10], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[10], true);
    TextDrawSetSelectable(DashboardTD[10], true);

    DashboardTD[11] = TextDrawCreate(206.000, 217.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[11], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[11], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[11], 1314085887);
    TextDrawSetShadow(DashboardTD[11], 0);
    TextDrawSetOutline(DashboardTD[11], 0);
    TextDrawBackgroundColour(DashboardTD[11], 255);
    TextDrawFont(DashboardTD[11], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[11], true);
    TextDrawSetSelectable(DashboardTD[11], true);

    DashboardTD[12] = TextDrawCreate(208.000, 222.000, "Membuat surat kesehatan");
    TextDrawLetterSize(DashboardTD[12], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[12], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[12], -1);
    TextDrawSetShadow(DashboardTD[12], 0);
    TextDrawSetOutline(DashboardTD[12], 0);
    TextDrawBackgroundColour(DashboardTD[12], 150);
    TextDrawFont(DashboardTD[12], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[12], true);

    DashboardTD[13] = TextDrawCreate(283.000, 217.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[13], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[13], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[13], 1314085887);
    TextDrawSetShadow(DashboardTD[13], 0);
    TextDrawSetOutline(DashboardTD[13], 0);
    TextDrawBackgroundColour(DashboardTD[13], 255);
    TextDrawFont(DashboardTD[13], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[13], true);
    TextDrawSetSelectable(DashboardTD[13], true);

    DashboardTD[14] = TextDrawCreate(360.000, 217.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[14], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[14], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[14], 1314085887);
    TextDrawSetShadow(DashboardTD[14], 0);
    TextDrawSetOutline(DashboardTD[14], 0);
    TextDrawBackgroundColour(DashboardTD[14], 255);
    TextDrawFont(DashboardTD[14], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[14], true);
    TextDrawSetSelectable(DashboardTD[14], true);

    DashboardTD[15] = TextDrawCreate(285.000, 222.000, "Membuat kartu bpjs");
    TextDrawLetterSize(DashboardTD[15], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[15], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[15], -1);
    TextDrawSetShadow(DashboardTD[15], 0);
    TextDrawSetOutline(DashboardTD[15], 0);
    TextDrawBackgroundColour(DashboardTD[15], 150);
    TextDrawFont(DashboardTD[15], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[15], true);

    DashboardTD[16] = TextDrawCreate(363.000, 222.000, "Chek keuangan rumah sakit");
    TextDrawLetterSize(DashboardTD[16], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[16], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[16], -1);
    TextDrawSetShadow(DashboardTD[16], 0);
    TextDrawSetOutline(DashboardTD[16], 0);
    TextDrawBackgroundColour(DashboardTD[16], 150);
    TextDrawFont(DashboardTD[16], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[16], true);

    DashboardTD[17] = TextDrawCreate(206.000, 242.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[17], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[17], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[17], 1314085887);
    TextDrawSetShadow(DashboardTD[17], 0);
    TextDrawSetOutline(DashboardTD[17], 0);
    TextDrawBackgroundColour(DashboardTD[17], 255);
    TextDrawFont(DashboardTD[17], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[17], true);
    TextDrawSetSelectable(DashboardTD[17], true);

    DashboardTD[18] = TextDrawCreate(283.000, 242.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[18], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[18], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[18], 1314085887);
    TextDrawSetShadow(DashboardTD[18], 0);
    TextDrawSetOutline(DashboardTD[18], 0);
    TextDrawBackgroundColour(DashboardTD[18], 255);
    TextDrawFont(DashboardTD[18], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[18], true);
    TextDrawSetSelectable(DashboardTD[18], true);

    DashboardTD[19] = TextDrawCreate(360.000, 242.000, "LD_BUM:blkdot");
    TextDrawTextSize(DashboardTD[19], 72.000, 19.000);
    TextDrawAlignment(DashboardTD[19], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[19], 1314085887);
    TextDrawSetShadow(DashboardTD[19], 0);
    TextDrawSetOutline(DashboardTD[19], 0);
    TextDrawBackgroundColour(DashboardTD[19], 255);
    TextDrawFont(DashboardTD[19], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(DashboardTD[19], true);
    TextDrawSetSelectable(DashboardTD[19], true);

    DashboardTD[20] = TextDrawCreate(208.000, 247.000, "Membuat surat pisikologi");
    TextDrawLetterSize(DashboardTD[20], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[20], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[20], -1);
    TextDrawSetShadow(DashboardTD[20], 0);
    TextDrawSetOutline(DashboardTD[20], 0);
    TextDrawBackgroundColour(DashboardTD[20], 150);
    TextDrawFont(DashboardTD[20], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[20], true);

    DashboardTD[21] = TextDrawCreate(285.000, 247.000, "Paramedic online");
    TextDrawLetterSize(DashboardTD[21], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[21], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[21], -1);
    TextDrawSetShadow(DashboardTD[21], 0);
    TextDrawSetOutline(DashboardTD[21], 0);
    TextDrawBackgroundColour(DashboardTD[21], 150);
    TextDrawFont(DashboardTD[21], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[21], true);

    DashboardTD[22] = TextDrawCreate(363.000, 247.000, "Check signal injured");
    TextDrawLetterSize(DashboardTD[22], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[22], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[22], -1);
    TextDrawSetShadow(DashboardTD[22], 0);
    TextDrawSetOutline(DashboardTD[22], 0);
    TextDrawBackgroundColour(DashboardTD[22], 150);
    TextDrawFont(DashboardTD[22], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[22], true);

    DashboardTD[23] = TextDrawCreate(423.000, 157.000, "Tab");
    TextDrawLetterSize(DashboardTD[23], 0.128, 0.898);
    TextDrawAlignment(DashboardTD[23], TEXT_DRAW_ALIGN:1);
    TextDrawColour(DashboardTD[23], -1);
    TextDrawSetShadow(DashboardTD[23], 0);
    TextDrawSetOutline(DashboardTD[23], 0);
    TextDrawBackgroundColour(DashboardTD[23], 150);
    TextDrawFont(DashboardTD[23], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(DashboardTD[23], true);
}

CreateDashboardPTD(playerid)
{
    DashboardPTD[playerid][0] = CreatePlayerTextDraw(playerid, 263.000, 180.000, "Frans_Kesten");
    PlayerTextDrawLetterSize(playerid, DashboardPTD[playerid][0], 0.128, 0.898);
    PlayerTextDrawAlignment(playerid, DashboardPTD[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, DashboardPTD[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, DashboardPTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, DashboardPTD[playerid][0], 0);
    PlayerTextDrawBackgroundColour(playerid, DashboardPTD[playerid][0], 150);
    PlayerTextDrawFont(playerid, DashboardPTD[playerid][0], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, DashboardPTD[playerid][0], true);

    DashboardPTD[playerid][1] = CreatePlayerTextDraw(playerid, 268.000, 190.000, "Direktur rumah sakit");
    PlayerTextDrawLetterSize(playerid, DashboardPTD[playerid][1], 0.128, 0.898);
    PlayerTextDrawAlignment(playerid, DashboardPTD[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, DashboardPTD[playerid][1], -1);
    PlayerTextDrawSetShadow(playerid, DashboardPTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, DashboardPTD[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, DashboardPTD[playerid][1], 150);
    PlayerTextDrawFont(playerid, DashboardPTD[playerid][1], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, DashboardPTD[playerid][1], true);
}

ShowDashboardTD(playerid)
{
    for(new x; x < 24; x++)
    {
        TextDrawShowForPlayer(playerid, DashboardTD[x]);
    }
    PlayerTextDrawShow(playerid, DashboardPTD[playerid][0]);
    PlayerTextDrawShow(playerid, DashboardPTD[playerid][1]);
}

HideDashboardTD(playerid)
{
    for(new x; x < 24; x++)
    {
        TextDrawHideForPlayer(playerid, DashboardTD[x]);
    }
    PlayerTextDrawHide(playerid, DashboardPTD[playerid][0]);
    PlayerTextDrawHide(playerid, DashboardPTD[playerid][1]);
}