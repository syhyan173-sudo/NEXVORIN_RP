new Text: MDTTD[27];
new PlayerText: MDTPTD[MAX_PLAYERS][2];

CreateMDTTD()
{
    MDTTD[0] = TextDrawCreate(245.000, -256.000, "Gambar teks baru");
    TextDrawLetterSize(MDTTD[0], 0.300, 1.500);
    TextDrawAlignment(MDTTD[0], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[0], -1);
    TextDrawSetShadow(MDTTD[0], 1);
    TextDrawSetOutline(MDTTD[0], 1);
    TextDrawBackgroundColour(MDTTD[0], 150);
    TextDrawFont(MDTTD[0], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[0], true);

    MDTTD[1] = TextDrawCreate(225.000, 138.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[1], 254.000, 206.000);
    TextDrawAlignment(MDTTD[1], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[1], 724382975);
    TextDrawSetShadow(MDTTD[1], 0);
    TextDrawSetOutline(MDTTD[1], 0);
    TextDrawBackgroundColour(MDTTD[1], 255);
    TextDrawFont(MDTTD[1], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[1], true);

    MDTTD[2] = TextDrawCreate(226.000, 140.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[2], 252.000, 19.000);
    TextDrawAlignment(MDTTD[2], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[2], 1314085887);
    TextDrawSetShadow(MDTTD[2], 0);
    TextDrawSetOutline(MDTTD[2], 0);
    TextDrawBackgroundColour(MDTTD[2], 255);
    TextDrawFont(MDTTD[2], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[2], true);

    MDTTD[3] = TextDrawCreate(348.000, 145.000, "MDT - TAB - KEPOLISIAN");
    TextDrawLetterSize(MDTTD[3], 0.140, 0.999);
    TextDrawAlignment(MDTTD[3], TEXT_DRAW_ALIGN:2);
    TextDrawColour(MDTTD[3], -1);
    TextDrawSetShadow(MDTTD[3], 0);
    TextDrawSetOutline(MDTTD[3], 0);
    TextDrawBackgroundColour(MDTTD[3], 150);
    TextDrawFont(MDTTD[3], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[3], true);

    MDTTD[4] = TextDrawCreate(226.000, 161.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[4], 135.000, 180.000);
    TextDrawAlignment(MDTTD[4], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[4], 1314085887);
    TextDrawSetShadow(MDTTD[4], 0);
    TextDrawSetOutline(MDTTD[4], 0);
    TextDrawBackgroundColour(MDTTD[4], 255);
    TextDrawFont(MDTTD[4], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[4], true);
    TextDrawSetSelectable(MDTTD[4], true);

    MDTTD[5] = TextDrawCreate(227.000, 163.000, "LD_RACE:race08");
    TextDrawTextSize(MDTTD[5], 133.000, 161.000);
    TextDrawAlignment(MDTTD[5], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[5], -1);
    TextDrawSetShadow(MDTTD[5], 0);
    TextDrawSetOutline(MDTTD[5], 0);
    TextDrawBackgroundColour(MDTTD[5], 255);
    TextDrawFont(MDTTD[5], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[5], true);

    MDTTD[6] = TextDrawCreate(290.000, 328.000, "Lokasi penembakan");
    TextDrawLetterSize(MDTTD[6], 0.140, 0.999);
    TextDrawAlignment(MDTTD[6], TEXT_DRAW_ALIGN:2);
    TextDrawColour(MDTTD[6], -1);
    TextDrawSetShadow(MDTTD[6], 0);
    TextDrawSetOutline(MDTTD[6], 0);
    TextDrawBackgroundColour(MDTTD[6], 150);
    TextDrawFont(MDTTD[6], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[6], true);

    MDTTD[7] = TextDrawCreate(363.000, 161.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[7], 115.000, 19.000);
    TextDrawAlignment(MDTTD[7], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[7], 1314085887);
    TextDrawSetShadow(MDTTD[7], 0);
    TextDrawSetOutline(MDTTD[7], 0);
    TextDrawBackgroundColour(MDTTD[7], 255);
    TextDrawFont(MDTTD[7], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[7], true);
    TextDrawSetSelectable(MDTTD[7], true);

    MDTTD[8] = TextDrawCreate(365.000, 165.000, "Membuat surat keterangan catatan kepolisian");
    TextDrawLetterSize(MDTTD[8], 0.140, 0.999);
    TextDrawAlignment(MDTTD[8], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[8], -1);
    TextDrawSetShadow(MDTTD[8], 0);
    TextDrawSetOutline(MDTTD[8], 0);
    TextDrawBackgroundColour(MDTTD[8], 150);
    TextDrawFont(MDTTD[8], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[8], true);

    MDTTD[9] = TextDrawCreate(363.000, 182.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[9], 115.000, 19.000);
    TextDrawAlignment(MDTTD[9], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[9], 1314085887);
    TextDrawSetShadow(MDTTD[9], 0);
    TextDrawSetOutline(MDTTD[9], 0);
    TextDrawBackgroundColour(MDTTD[9], 255);
    TextDrawFont(MDTTD[9], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[9], true);
    TextDrawSetSelectable(MDTTD[9], true);

    MDTTD[10] = TextDrawCreate(365.000, 186.000, "Membuat plate kendaraan");
    TextDrawLetterSize(MDTTD[10], 0.140, 0.999);
    TextDrawAlignment(MDTTD[10], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[10], -1);
    TextDrawSetShadow(MDTTD[10], 0);
    TextDrawSetOutline(MDTTD[10], 0);
    TextDrawBackgroundColour(MDTTD[10], 150);
    TextDrawFont(MDTTD[10], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[10], true);

    MDTTD[11] = TextDrawCreate(363.000, 203.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[11], 115.000, 19.000);
    TextDrawAlignment(MDTTD[11], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[11], 1314085887);
    TextDrawSetShadow(MDTTD[11], 0);
    TextDrawSetOutline(MDTTD[11], 0);
    TextDrawBackgroundColour(MDTTD[11], 255);
    TextDrawFont(MDTTD[11], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[11], true);
    TextDrawSetSelectable(MDTTD[11], true);

    MDTTD[12] = TextDrawCreate(365.000, 207.000, "Chek keuangan kepolisian");
    TextDrawLetterSize(MDTTD[12], 0.140, 0.999);
    TextDrawAlignment(MDTTD[12], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[12], -1);
    TextDrawSetShadow(MDTTD[12], 0);
    TextDrawSetOutline(MDTTD[12], 0);
    TextDrawBackgroundColour(MDTTD[12], 150);
    TextDrawFont(MDTTD[12], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[12], true);

    MDTTD[13] = TextDrawCreate(363.000, 224.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[13], 115.000, 19.000);
    TextDrawAlignment(MDTTD[13], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[13], 1314085887);
    TextDrawSetShadow(MDTTD[13], 0);
    TextDrawSetOutline(MDTTD[13], 0);
    TextDrawBackgroundColour(MDTTD[13], 255);
    TextDrawFont(MDTTD[13], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[13], true);
    TextDrawSetSelectable(MDTTD[13], true);

    MDTTD[14] = TextDrawCreate(365.000, 228.000, "Chek anggota aktif");
    TextDrawLetterSize(MDTTD[14], 0.140, 0.999);
    TextDrawAlignment(MDTTD[14], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[14], -1);
    TextDrawSetShadow(MDTTD[14], 0);
    TextDrawSetOutline(MDTTD[14], 0);
    TextDrawBackgroundColour(MDTTD[14], 150);
    TextDrawFont(MDTTD[14], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[14], true);

    MDTTD[15] = TextDrawCreate(363.000, 245.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[15], 115.000, 19.000);
    TextDrawAlignment(MDTTD[15], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[15], 1314085887);
    TextDrawSetShadow(MDTTD[15], 0);
    TextDrawSetOutline(MDTTD[15], 0);
    TextDrawBackgroundColour(MDTTD[15], 255);
    TextDrawFont(MDTTD[15], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[15], true);
    TextDrawSetSelectable(MDTTD[15], true);

    MDTTD[16] = TextDrawCreate(365.000, 249.000, "Lacak seseorang");
    TextDrawLetterSize(MDTTD[16], 0.140, 0.999);
    TextDrawAlignment(MDTTD[16], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[16], -1);
    TextDrawSetShadow(MDTTD[16], 0);
    TextDrawSetOutline(MDTTD[16], 0);
    TextDrawBackgroundColour(MDTTD[16], 150);
    TextDrawFont(MDTTD[16], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[16], true);

    MDTTD[17] = TextDrawCreate(363.000, 266.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[17], 115.000, 19.000);
    TextDrawAlignment(MDTTD[17], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[17], 1314085887);
    TextDrawSetShadow(MDTTD[17], 0);
    TextDrawSetOutline(MDTTD[17], 0);
    TextDrawBackgroundColour(MDTTD[17], 255);
    TextDrawFont(MDTTD[17], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[17], true);
    TextDrawSetSelectable(MDTTD[17], true);

    MDTTD[18] = TextDrawCreate(365.000, 270.000, "Menarik licensi warga");
    TextDrawLetterSize(MDTTD[18], 0.140, 0.999);
    TextDrawAlignment(MDTTD[18], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[18], -1);
    TextDrawSetShadow(MDTTD[18], 0);
    TextDrawSetOutline(MDTTD[18], 0);
    TextDrawBackgroundColour(MDTTD[18], 150);
    TextDrawFont(MDTTD[18], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[18], true);

    MDTTD[19] = TextDrawCreate(363.000, 322.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[19], 115.000, 19.000);
    TextDrawAlignment(MDTTD[19], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[19], -602653441);
    TextDrawSetShadow(MDTTD[19], 0);
    TextDrawSetOutline(MDTTD[19], 0);
    TextDrawBackgroundColour(MDTTD[19], 255);
    TextDrawFont(MDTTD[19], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[19], true);
    TextDrawSetSelectable(MDTTD[19], true);

    MDTTD[20] = TextDrawCreate(413.000, 326.000, "Close");
    TextDrawLetterSize(MDTTD[20], 0.140, 0.999);
    TextDrawAlignment(MDTTD[20], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[20], -1);
    TextDrawSetShadow(MDTTD[20], 0);
    TextDrawSetOutline(MDTTD[20], 0);
    TextDrawBackgroundColour(MDTTD[20], 150);
    TextDrawFont(MDTTD[20], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[20], true);

    MDTTD[21] = TextDrawCreate(163.000, 138.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[21], 61.000, 206.000);
    TextDrawAlignment(MDTTD[21], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[21], 724382975);
    TextDrawSetShadow(MDTTD[21], 0);
    TextDrawSetOutline(MDTTD[21], 0);
    TextDrawBackgroundColour(MDTTD[21], 255);
    TextDrawFont(MDTTD[21], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[21], true);

    MDTTD[22] = TextDrawCreate(164.000, 140.000, "LD_BUM:blkdot");
    TextDrawTextSize(MDTTD[22], 59.000, 63.000);
    TextDrawAlignment(MDTTD[22], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[22], 1314085887);
    TextDrawSetShadow(MDTTD[22], 0);
    TextDrawSetOutline(MDTTD[22], 0);
    TextDrawBackgroundColour(MDTTD[22], 255);
    TextDrawFont(MDTTD[22], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[22], true);

    MDTTD[23] = TextDrawCreate(173.000, 139.000, "LD_BEAT:chit");
    TextDrawTextSize(MDTTD[23], 40.000, 40.000);
    TextDrawAlignment(MDTTD[23], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[23], -1);
    TextDrawSetShadow(MDTTD[23], 0);
    TextDrawSetOutline(MDTTD[23], 0);
    TextDrawBackgroundColour(MDTTD[23], 255);
    TextDrawFont(MDTTD[23], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[23], true);

    MDTTD[24] = TextDrawCreate(168.000, 170.000, "LD_BEAT:chit");
    TextDrawTextSize(MDTTD[24], 51.000, 33.000);
    TextDrawAlignment(MDTTD[24], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[24], -1);
    TextDrawSetShadow(MDTTD[24], 0);
    TextDrawSetOutline(MDTTD[24], 0);
    TextDrawBackgroundColour(MDTTD[24], 255);
    TextDrawFont(MDTTD[24], TEXT_DRAW_FONT:4);
    TextDrawSetProportional(MDTTD[24], true);

    MDTTD[25] = TextDrawCreate(166.000, 208.000, "Nama:");
    TextDrawLetterSize(MDTTD[25], 0.140, 0.999);
    TextDrawAlignment(MDTTD[25], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[25], -1);
    TextDrawSetShadow(MDTTD[25], 0);
    TextDrawSetOutline(MDTTD[25], 0);
    TextDrawBackgroundColour(MDTTD[25], 150);
    TextDrawFont(MDTTD[25], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[25], true);

    MDTTD[26] = TextDrawCreate(166.000, 218.000, "Jabatan:");
    TextDrawLetterSize(MDTTD[26], 0.140, 0.999);
    TextDrawAlignment(MDTTD[26], TEXT_DRAW_ALIGN:1);
    TextDrawColour(MDTTD[26], -1);
    TextDrawSetShadow(MDTTD[26], 0);
    TextDrawSetOutline(MDTTD[26], 0);
    TextDrawBackgroundColour(MDTTD[26], 150);
    TextDrawFont(MDTTD[26], TEXT_DRAW_FONT:1);
    TextDrawSetProportional(MDTTD[26], true);
}

CreateMDTPTD(playerid)
{
    MDTPTD[playerid][0] = CreatePlayerTextDraw(playerid, 181.000, 208.000, "Frans_Kesten");
    PlayerTextDrawLetterSize(playerid, MDTPTD[playerid][0], 0.140, 0.999);
    PlayerTextDrawAlignment(playerid, MDTPTD[playerid][0], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, MDTPTD[playerid][0], 2147472639);
    PlayerTextDrawSetShadow(playerid, MDTPTD[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, MDTPTD[playerid][0], 0);
    PlayerTextDrawBackgroundColour(playerid, MDTPTD[playerid][0], 150);
    PlayerTextDrawFont(playerid, MDTPTD[playerid][0], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, MDTPTD[playerid][0], true);

    MDTPTD[playerid][1] = CreatePlayerTextDraw(playerid, 186.000, 218.000, "IRJENPOL");
    PlayerTextDrawLetterSize(playerid, MDTPTD[playerid][1], 0.140, 0.999);
    PlayerTextDrawAlignment(playerid, MDTPTD[playerid][1], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, MDTPTD[playerid][1], 2147472639);
    PlayerTextDrawSetShadow(playerid, MDTPTD[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, MDTPTD[playerid][1], 0);
    PlayerTextDrawBackgroundColour(playerid, MDTPTD[playerid][1], 150);
    PlayerTextDrawFont(playerid, MDTPTD[playerid][1], TEXT_DRAW_FONT:1);
    PlayerTextDrawSetProportional(playerid, MDTPTD[playerid][1], true);
}

ShowMDTTD(playerid)
{
    for(new x=0; x < 27; x++)
	{
	    TextDrawShowForPlayer(playerid, MDTTD[x]);
    }
    PlayerTextDrawShow(playerid, MDTPTD[playerid][0]);
    PlayerTextDrawShow(playerid, MDTPTD[playerid][1]);
}

HideMDTTD(playerid)
{
    for(new x=0; x < 27; x++)
	{
	    TextDrawHideForPlayer(playerid, MDTTD[x]);
    }
    PlayerTextDrawHide(playerid, MDTPTD[playerid][0]);
    PlayerTextDrawHide(playerid, MDTPTD[playerid][1]);
}