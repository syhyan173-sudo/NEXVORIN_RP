new 
	PlayerText:SpecInfoTD[MAX_PLAYERS],
	PlayerText:pJobMixTD[MAX_PLAYERS][10],
	Text: JobCenterTD[30],
	Text:JobMixTD[11],
	PlayerBar:pSlumpMeter[MAX_PLAYERS];

CreateInfoTextdraw()
{


}

new SpecInfoLast[MAX_PLAYERS][144];

SetSpecInfoTD(playerid, const text[])
{
    if(!strcmp(SpecInfoLast[playerid], text)) return 0;
    PlayerTextDrawSetString(playerid, SpecInfoTD[playerid], text);
    format(SpecInfoLast[playerid], 144, "%s", text);
    return 1;
}

CreateInfoTextDrawPlayer(playerid)
{
	SpecInfoTD[playerid] = CreatePlayerTextDraw(playerid, 318.000000, 330.000000, "Michael Corleone (144)~n~HP: 100.00~n~AP: 0.0~n~Cash: $100,000.00~n~World: 70 // Int: 123~n~Keys 10 20 30~n~FPS: 120 // Ping: 20");
	format(SpecInfoLast[playerid], 144, "%s", "Michael Corleone (144)~n~HP: 100.00~n~AP: 0.0~n~Cash: $100,000.00~n~World: 70 // Int: 123~n~Keys 10 20 30~n~FPS: 120 // Ping: 20");
	PlayerTextDrawFont(playerid, SpecInfoTD[playerid], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, SpecInfoTD[playerid], 0.300000, 1.500000);
	PlayerTextDrawTextSize(playerid, SpecInfoTD[playerid], 400.000000, 180.000000);
	PlayerTextDrawSetOutline(playerid, SpecInfoTD[playerid], 1);
	PlayerTextDrawSetShadow(playerid, SpecInfoTD[playerid], 0);
	PlayerTextDrawAlignment(playerid, SpecInfoTD[playerid], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, SpecInfoTD[playerid], -1);
	PlayerTextDrawBackgroundColour(playerid, SpecInfoTD[playerid], 255);
	PlayerTextDrawBoxColour(playerid, SpecInfoTD[playerid], 190);
	PlayerTextDrawUseBox(playerid, SpecInfoTD[playerid], true);
	PlayerTextDrawSetProportional(playerid, SpecInfoTD[playerid], true);
	PlayerTextDrawSetSelectable(playerid, SpecInfoTD[playerid], false);
}

CreateFooterTD(playerid)
{
	#pragma unused playerid
	return 1;
}

CreateJobCenterTD()
{
	JobCenterTD[0] = TextDrawCreate(167.000, -373.000, "Gambar teks baru");
	TextDrawLetterSize(JobCenterTD[0], 0.300, 1.500);
	TextDrawAlignment(JobCenterTD[0], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[0], -1);
	TextDrawSetShadow(JobCenterTD[0], 1);
	TextDrawSetOutline(JobCenterTD[0], 1);
	TextDrawBackgroundColour(JobCenterTD[0], 150);
	TextDrawFont(JobCenterTD[0], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[0], true);

	JobCenterTD[1] = TextDrawCreate(165.000, 138.000, "Disnaker Nexvorin");
	TextDrawLetterSize(JobCenterTD[1], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[1], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[1], -1);
	TextDrawSetShadow(JobCenterTD[1], 0);
	TextDrawSetOutline(JobCenterTD[1], 0);
	TextDrawBackgroundColour(JobCenterTD[1], 150);
	TextDrawFont(JobCenterTD[1], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[1], true);

	JobCenterTD[2] = TextDrawCreate(163.000, 134.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[2], 103.000, 25.000);
	TextDrawAlignment(JobCenterTD[2], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[2], 16423679);
	TextDrawSetShadow(JobCenterTD[2], 5);
	TextDrawSetOutline(JobCenterTD[2], 0);
	TextDrawBackgroundColour(JobCenterTD[2], 255);
	TextDrawFont(JobCenterTD[2], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[2], true);

	JobCenterTD[3] = TextDrawCreate(165.000, 146.000, "Kamu bisa memilih pekerjaan yang ingin kamu kerjain...");
	TextDrawLetterSize(JobCenterTD[3], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[3], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[3], -1);
	TextDrawSetShadow(JobCenterTD[3], 0);
	TextDrawSetOutline(JobCenterTD[3], 0);
	TextDrawBackgroundColour(JobCenterTD[3], 150);
	TextDrawFont(JobCenterTD[3], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[3], true);

	JobCenterTD[4] = TextDrawCreate(163.000, 161.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[4], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[4], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[4], 16423524);
	TextDrawSetShadow(JobCenterTD[4], 5);
	TextDrawSetOutline(JobCenterTD[4], 0);
	TextDrawBackgroundColour(JobCenterTD[4], 255);
	TextDrawFont(JobCenterTD[4], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[4], true);
	TextDrawSetSelectable(JobCenterTD[4], true);

	JobCenterTD[5] = TextDrawCreate(165.000, 164.000, "Penambang");
	TextDrawLetterSize(JobCenterTD[5], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[5], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[5], -1);
	TextDrawSetShadow(JobCenterTD[5], 0);
	TextDrawSetOutline(JobCenterTD[5], 0);
	TextDrawBackgroundColour(JobCenterTD[5], 150);
	TextDrawFont(JobCenterTD[5], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[5], true);

	JobCenterTD[6] = TextDrawCreate(165.000, 172.000, "Banyak sumber daya alam di pekerjaan ini");
	TextDrawLetterSize(JobCenterTD[6], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[6], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[6], -1);
	TextDrawSetShadow(JobCenterTD[6], 0);
	TextDrawSetOutline(JobCenterTD[6], 0);
	TextDrawBackgroundColour(JobCenterTD[6], 150);
	TextDrawFont(JobCenterTD[6], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[6], true);

	JobCenterTD[7] = TextDrawCreate(163.000, 185.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[7], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[7], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[7], 16423524);
	TextDrawSetShadow(JobCenterTD[7], 5);
	TextDrawSetOutline(JobCenterTD[7], 0);
	TextDrawBackgroundColour(JobCenterTD[7], 255);
	TextDrawFont(JobCenterTD[7], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[7], true);
	TextDrawSetSelectable(JobCenterTD[7], true);

	JobCenterTD[8] = TextDrawCreate(165.000, 188.000, "Petani");
	TextDrawLetterSize(JobCenterTD[8], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[8], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[8], -1);
	TextDrawSetShadow(JobCenterTD[8], 0);
	TextDrawSetOutline(JobCenterTD[8], 0);
	TextDrawBackgroundColour(JobCenterTD[8], 150);
	TextDrawFont(JobCenterTD[8], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[8], true);

	JobCenterTD[9] = TextDrawCreate(165.000, 196.000, "Beli bibit dan tanam untuk mendapatkan uang");
	TextDrawLetterSize(JobCenterTD[9], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[9], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[9], -1);
	TextDrawSetShadow(JobCenterTD[9], 0);
	TextDrawSetOutline(JobCenterTD[9], 0);
	TextDrawBackgroundColour(JobCenterTD[9], 150);
	TextDrawFont(JobCenterTD[9], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[9], true);

	JobCenterTD[10] = TextDrawCreate(163.000, 209.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[10], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[10], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[10], 16423524);
	TextDrawSetShadow(JobCenterTD[10], 5);
	TextDrawSetOutline(JobCenterTD[10], 0);
	TextDrawBackgroundColour(JobCenterTD[10], 255);
	TextDrawFont(JobCenterTD[10], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[10], true);
	TextDrawSetSelectable(JobCenterTD[10], true);

	JobCenterTD[11] = TextDrawCreate(165.000, 212.000, "Penambang minyak");
	TextDrawLetterSize(JobCenterTD[11], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[11], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[11], -1);
	TextDrawSetShadow(JobCenterTD[11], 0);
	TextDrawSetOutline(JobCenterTD[11], 0);
	TextDrawBackgroundColour(JobCenterTD[11], 150);
	TextDrawFont(JobCenterTD[11], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[11], true);

	JobCenterTD[12] = TextDrawCreate(165.000, 220.000, "Ambil minyak di tambang untuk mendapatkan uang");
	TextDrawLetterSize(JobCenterTD[12], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[12], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[12], -1);
	TextDrawSetShadow(JobCenterTD[12], 0);
	TextDrawSetOutline(JobCenterTD[12], 0);
	TextDrawBackgroundColour(JobCenterTD[12], 150);
	TextDrawFont(JobCenterTD[12], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[12], true);

	JobCenterTD[13] = TextDrawCreate(163.000, 233.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[13], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[13], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[13], 16423524);
	TextDrawSetShadow(JobCenterTD[13], 5);
	TextDrawSetOutline(JobCenterTD[13], 0);
	TextDrawBackgroundColour(JobCenterTD[13], 255);
	TextDrawFont(JobCenterTD[13], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[13], true);
	TextDrawSetSelectable(JobCenterTD[13], true);

	JobCenterTD[14] = TextDrawCreate(165.000, 236.000, "Tukang ayam");
	TextDrawLetterSize(JobCenterTD[14], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[14], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[14], -1);
	TextDrawSetShadow(JobCenterTD[14], 0);
	TextDrawSetOutline(JobCenterTD[14], 0);
	TextDrawBackgroundColour(JobCenterTD[14], 150);
	TextDrawFont(JobCenterTD[14], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[14], true);

	JobCenterTD[15] = TextDrawCreate(165.000, 244.000, "Tangkap ayam dan lalu bawak ke tempat pemotongan ayam");
	TextDrawLetterSize(JobCenterTD[15], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[15], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[15], -1);
	TextDrawSetShadow(JobCenterTD[15], 0);
	TextDrawSetOutline(JobCenterTD[15], 0);
	TextDrawBackgroundColour(JobCenterTD[15], 150);
	TextDrawFont(JobCenterTD[15], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[15], true);

	JobCenterTD[16] = TextDrawCreate(163.000, 257.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[16], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[16], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[16], 16423524);
	TextDrawSetShadow(JobCenterTD[16], 5);
	TextDrawSetOutline(JobCenterTD[16], 0);
	TextDrawBackgroundColour(JobCenterTD[16], 255);
	TextDrawFont(JobCenterTD[16], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[16], true);
	TextDrawSetSelectable(JobCenterTD[16], true);

	JobCenterTD[17] = TextDrawCreate(165.000, 260.000, "Tukang kayu");
	TextDrawLetterSize(JobCenterTD[17], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[17], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[17], -1);
	TextDrawSetShadow(JobCenterTD[17], 0);
	TextDrawSetOutline(JobCenterTD[17], 0);
	TextDrawBackgroundColour(JobCenterTD[17], 150);
	TextDrawFont(JobCenterTD[17], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[17], true);

	JobCenterTD[18] = TextDrawCreate(165.000, 268.000, "Tebang pohon lalu olah menjadi papan");
	TextDrawLetterSize(JobCenterTD[18], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[18], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[18], -1);
	TextDrawSetShadow(JobCenterTD[18], 0);
	TextDrawSetOutline(JobCenterTD[18], 0);
	TextDrawBackgroundColour(JobCenterTD[18], 150);
	TextDrawFont(JobCenterTD[18], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[18], true);

	JobCenterTD[19] = TextDrawCreate(163.000, 281.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[19], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[19], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[19], 16423524);
	TextDrawSetShadow(JobCenterTD[19], 5);
	TextDrawSetOutline(JobCenterTD[19], 0);
	TextDrawBackgroundColour(JobCenterTD[19], 255);
	TextDrawFont(JobCenterTD[19], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[19], true);
	TextDrawSetSelectable(JobCenterTD[19], true);

	JobCenterTD[20] = TextDrawCreate(165.000, 284.000, "Pemerah susu");
	TextDrawLetterSize(JobCenterTD[20], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[20], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[20], -1);
	TextDrawSetShadow(JobCenterTD[20], 0);
	TextDrawSetOutline(JobCenterTD[20], 0);
	TextDrawBackgroundColour(JobCenterTD[20], 150);
	TextDrawFont(JobCenterTD[20], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[20], true);

	JobCenterTD[21] = TextDrawCreate(165.000, 292.000, "Pergi ke pertenakan lalu peras susu sapi");
	TextDrawLetterSize(JobCenterTD[21], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[21], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[21], -1);
	TextDrawSetShadow(JobCenterTD[21], 0);
	TextDrawSetOutline(JobCenterTD[21], 0);
	TextDrawBackgroundColour(JobCenterTD[21], 150);
	TextDrawFont(JobCenterTD[21], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[21], true);

	JobCenterTD[22] = TextDrawCreate(163.000, 305.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[22], 103.000, 23.000);
	TextDrawAlignment(JobCenterTD[22], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[22], 16423524);
	TextDrawSetShadow(JobCenterTD[22], 5);
	TextDrawSetOutline(JobCenterTD[22], 0);
	TextDrawBackgroundColour(JobCenterTD[22], 255);
	TextDrawFont(JobCenterTD[22], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[22], true);
	TextDrawSetSelectable(JobCenterTD[22], true);

	JobCenterTD[23] = TextDrawCreate(165.000, 308.000, "Penjahit");
	TextDrawLetterSize(JobCenterTD[23], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[23], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[23], -1);
	TextDrawSetShadow(JobCenterTD[23], 0);
	TextDrawSetOutline(JobCenterTD[23], 0);
	TextDrawBackgroundColour(JobCenterTD[23], 150);
	TextDrawFont(JobCenterTD[23], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[23], true);

	JobCenterTD[24] = TextDrawCreate(165.000, 316.000, "Pergi ke tempat bordir untuk menjadi penjahit");
	TextDrawLetterSize(JobCenterTD[24], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[24], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[24], -1);
	TextDrawSetShadow(JobCenterTD[24], 0);
	TextDrawSetOutline(JobCenterTD[24], 0);
	TextDrawBackgroundColour(JobCenterTD[24], 150);
	TextDrawFont(JobCenterTD[24], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[24], true);

	JobCenterTD[25] = TextDrawCreate(165.000, 334.000, "Keluar Pekerjaan");
	TextDrawLetterSize(JobCenterTD[25], 0.128, 1.098);
	TextDrawAlignment(JobCenterTD[25], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[25], -1);
	TextDrawSetShadow(JobCenterTD[25], 0);
	TextDrawSetOutline(JobCenterTD[25], 0);
	TextDrawBackgroundColour(JobCenterTD[25], 150);
	TextDrawFont(JobCenterTD[25], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[25], true);

	JobCenterTD[26] = TextDrawCreate(163.000, 330.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[26], 103.000, 25.000);
	TextDrawAlignment(JobCenterTD[26], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[26], 16423679);
	TextDrawSetShadow(JobCenterTD[26], 5);
	TextDrawSetOutline(JobCenterTD[26], 0);
	TextDrawBackgroundColour(JobCenterTD[26], 255);
	TextDrawFont(JobCenterTD[26], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[26], true);
	TextDrawSetSelectable(JobCenterTD[26], true);

	JobCenterTD[27] = TextDrawCreate(165.000, 342.000, "Kamu sudah menjadi penganguran");
	TextDrawLetterSize(JobCenterTD[27], 0.100, 0.898);
	TextDrawAlignment(JobCenterTD[27], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[27], -1);
	TextDrawSetShadow(JobCenterTD[27], 0);
	TextDrawSetOutline(JobCenterTD[27], 0);
	TextDrawBackgroundColour(JobCenterTD[27], 150);
	TextDrawFont(JobCenterTD[27], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[27], true);

	JobCenterTD[28] = TextDrawCreate(267.000, 134.000, "LD_BUM:blkdot");
	TextDrawTextSize(JobCenterTD[28], 20.000, 25.000);
	TextDrawAlignment(JobCenterTD[28], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[28], 16423679);
	TextDrawSetShadow(JobCenterTD[28], 5);
	TextDrawSetOutline(JobCenterTD[28], 0);
	TextDrawBackgroundColour(JobCenterTD[28], 255);
	TextDrawFont(JobCenterTD[28], TEXT_DRAW_FONT:4);
	TextDrawSetProportional(JobCenterTD[28], true);
	TextDrawSetSelectable(JobCenterTD[28], true);

	JobCenterTD[29] = TextDrawCreate(275.000, 141.000, "X");
	TextDrawLetterSize(JobCenterTD[29], 0.169, 0.998);
	TextDrawAlignment(JobCenterTD[29], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobCenterTD[29], -1);
	TextDrawSetShadow(JobCenterTD[29], 0);
	TextDrawSetOutline(JobCenterTD[29], 0);
	TextDrawBackgroundColour(JobCenterTD[29], 150);
	TextDrawFont(JobCenterTD[29], TEXT_DRAW_FONT:1);
	TextDrawSetProportional(JobCenterTD[29], true);


}

CreateJobMixTD()
{
	JobMixTD[0] = TextDrawCreate(212.000000, 168.000000, "ld_dual:white");
	TextDrawFont(JobMixTD[0], TEXT_DRAW_FONT:4);
	TextDrawLetterSize(JobMixTD[0], 0.600000, 2.000000);
	TextDrawTextSize(JobMixTD[0], 204.000000, 77.000000);
	TextDrawSetOutline(JobMixTD[0], 1);
	TextDrawSetShadow(JobMixTD[0], 0);
	TextDrawAlignment(JobMixTD[0], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobMixTD[0], 255);
	TextDrawBackgroundColour(JobMixTD[0], 255);
	TextDrawBoxColour(JobMixTD[0], 50);
	TextDrawUseBox(JobMixTD[0], true);
	TextDrawSetProportional(JobMixTD[0], true);
	TextDrawSetSelectable(JobMixTD[0], false);

	JobMixTD[1] = TextDrawCreate(242.000000, 186.000000, "SEMEN");
	TextDrawFont(JobMixTD[1], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[1], 0.261999, 1.350000);
	TextDrawTextSize(JobMixTD[1], 400.000000, 72.000000);
	TextDrawSetOutline(JobMixTD[1], 1);
	TextDrawSetShadow(JobMixTD[1], 0);
	TextDrawAlignment(JobMixTD[1], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[1], -1);
	TextDrawBackgroundColour(JobMixTD[1], 255);
	TextDrawBoxColour(JobMixTD[1], 50);
	TextDrawUseBox(JobMixTD[1], false);
	TextDrawSetProportional(JobMixTD[1], true);
	TextDrawSetSelectable(JobMixTD[1], false);

	JobMixTD[2] = TextDrawCreate(321.000000, 159.000000, "Job Mix");
	TextDrawFont(JobMixTD[2], TEXT_DRAW_FONT:0);
	TextDrawLetterSize(JobMixTD[2], 0.425000, 2.249999);
	TextDrawTextSize(JobMixTD[2], 400.000000, 67.000000);
	TextDrawSetOutline(JobMixTD[2], 1);
	TextDrawSetShadow(JobMixTD[2], 0);
	TextDrawAlignment(JobMixTD[2], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[2], -1);
	TextDrawBackgroundColour(JobMixTD[2], 255);
	TextDrawBoxColour(JobMixTD[2], 50);
	TextDrawUseBox(JobMixTD[2], false);
	TextDrawSetProportional(JobMixTD[2], true);
	TextDrawSetSelectable(JobMixTD[2], false);

	JobMixTD[3] = TextDrawCreate(280.000000, 186.000000, "PASIR");
	TextDrawFont(JobMixTD[3], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[3], 0.261999, 1.350000);
	TextDrawTextSize(JobMixTD[3], 400.000000, 72.000000);
	TextDrawSetOutline(JobMixTD[3], 1);
	TextDrawSetShadow(JobMixTD[3], 0);
	TextDrawAlignment(JobMixTD[3], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[3], -1);
	TextDrawBackgroundColour(JobMixTD[3], 255);
	TextDrawBoxColour(JobMixTD[3], 50);
	TextDrawUseBox(JobMixTD[3], false);
	TextDrawSetProportional(JobMixTD[3], true);
	TextDrawSetSelectable(JobMixTD[3], false);

	JobMixTD[4] = TextDrawCreate(317.000000, 186.000000, "KRIKIL~n~1-2");
	TextDrawFont(JobMixTD[4], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[4], 0.261999, 1.350000);
	TextDrawTextSize(JobMixTD[4], 400.000000, 72.000000);
	TextDrawSetOutline(JobMixTD[4], 1);
	TextDrawSetShadow(JobMixTD[4], 0);
	TextDrawAlignment(JobMixTD[4], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[4], -1);
	TextDrawBackgroundColour(JobMixTD[4], 255);
	TextDrawBoxColour(JobMixTD[4], 50);
	TextDrawUseBox(JobMixTD[4], false);
	TextDrawSetProportional(JobMixTD[4], true);
	TextDrawSetSelectable(JobMixTD[4], false);

	JobMixTD[5] = TextDrawCreate(357.000000, 186.000000, "KRIKIL~n~2-3");
	TextDrawFont(JobMixTD[5], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[5], 0.262499, 1.350000);
	TextDrawTextSize(JobMixTD[5], 400.000000, 72.000000);
	TextDrawSetOutline(JobMixTD[5], 1);
	TextDrawSetShadow(JobMixTD[5], 0);
	TextDrawAlignment(JobMixTD[5], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[5], -1);
	TextDrawBackgroundColour(JobMixTD[5], 255);
	TextDrawBoxColour(JobMixTD[5], 50);
	TextDrawUseBox(JobMixTD[5], false);
	TextDrawSetProportional(JobMixTD[5], true);
	TextDrawSetSelectable(JobMixTD[5], false);

	JobMixTD[6] = TextDrawCreate(390.000000, 186.000000, "AIR");
	TextDrawFont(JobMixTD[6], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[6], 0.262499, 1.350000);
	TextDrawTextSize(JobMixTD[6], 400.000000, 72.000000);
	TextDrawSetOutline(JobMixTD[6], 1);
	TextDrawSetShadow(JobMixTD[6], 0);
	TextDrawAlignment(JobMixTD[6], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[6], -1);
	TextDrawBackgroundColour(JobMixTD[6], 255);
	TextDrawBoxColour(JobMixTD[6], 50);
	TextDrawUseBox(JobMixTD[6], false);
	TextDrawSetProportional(JobMixTD[6], true);
	TextDrawSetSelectable(JobMixTD[6], false);

	JobMixTD[7] = TextDrawCreate(212.000000, 251.000000, "ld_dual:white");
	TextDrawFont(JobMixTD[7], TEXT_DRAW_FONT:4);
	TextDrawLetterSize(JobMixTD[7], 0.600000, 2.000000);
	TextDrawTextSize(JobMixTD[7], 204.000000, 45.000000);
	TextDrawSetOutline(JobMixTD[7], 1);
	TextDrawSetShadow(JobMixTD[7], 0);
	TextDrawAlignment(JobMixTD[7], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobMixTD[7], 255);
	TextDrawBackgroundColour(JobMixTD[7], 255);
	TextDrawBoxColour(JobMixTD[7], 50);
	TextDrawUseBox(JobMixTD[7], true);
	TextDrawSetProportional(JobMixTD[7], true);
	TextDrawSetSelectable(JobMixTD[7], false);

	JobMixTD[8] = TextDrawCreate(321.000000, 246.000000, "Batching");
	TextDrawFont(JobMixTD[8], TEXT_DRAW_FONT:0);
	TextDrawLetterSize(JobMixTD[8], 0.425000, 2.250000);
	TextDrawTextSize(JobMixTD[8], 69.500000, 52.000000);
	TextDrawSetOutline(JobMixTD[8], 1);
	TextDrawSetShadow(JobMixTD[8], 0);
	TextDrawAlignment(JobMixTD[8], TEXT_DRAW_ALIGN:2);
	TextDrawColour(JobMixTD[8], -1);
	TextDrawBackgroundColour(JobMixTD[8], 255);
	TextDrawBoxColour(JobMixTD[8], 50);
	TextDrawUseBox(JobMixTD[8], false);
	TextDrawSetProportional(JobMixTD[8], true);
	TextDrawSetSelectable(JobMixTD[8], false);

	JobMixTD[9] = TextDrawCreate(294.000000, 309.000000, "KONFIRMASI");
	TextDrawFont(JobMixTD[9], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(JobMixTD[9], 0.261999, 1.350000);
	TextDrawTextSize(JobMixTD[9], 351.500000, 13.000000);
	TextDrawSetOutline(JobMixTD[9], 1);
	TextDrawSetShadow(JobMixTD[9], 0);
	TextDrawAlignment(JobMixTD[9], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobMixTD[9], -1);
	TextDrawBackgroundColour(JobMixTD[9], 255);
	TextDrawBoxColour(JobMixTD[9], -16776961);
	TextDrawUseBox(JobMixTD[9], true);
	TextDrawSetProportional(JobMixTD[9], true);
	TextDrawSetSelectable(JobMixTD[9], true);

	JobMixTD[10] = TextDrawCreate(442.000000, 222.000000, "Slump");
	TextDrawFont(JobMixTD[10], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(JobMixTD[10], 0.358333, 2.000000);
	TextDrawTextSize(JobMixTD[10], 486.500000, 17.000000);
	TextDrawSetOutline(JobMixTD[10], 1);
	TextDrawSetShadow(JobMixTD[10], 0);
	TextDrawAlignment(JobMixTD[10], TEXT_DRAW_ALIGN:1);
	TextDrawColour(JobMixTD[10], -1);
	TextDrawBackgroundColour(JobMixTD[10], 255);
	TextDrawBoxColour(JobMixTD[10], 50);
	TextDrawUseBox(JobMixTD[10], false);
	TextDrawSetProportional(JobMixTD[10], true);
	TextDrawSetSelectable(JobMixTD[10], false);
}

CreatePlayerJMixTD(playerid)
{
	pJobMixTD[playerid][0] = CreatePlayerTextDraw(playerid, 242.000000, 218.000000, "1100");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][0], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][0], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][0], 400.000000, 72.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][0], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][0], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][0], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][0], -1962934017);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][0], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][0], 50);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][0], false);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][0], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][0], false);

	pJobMixTD[playerid][1] = CreatePlayerTextDraw(playerid, 280.000000, 218.000000, "234");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][1], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][1], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][1], 400.000000, 72.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][1], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][1], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][1], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][1], -1962934017);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][1], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][1], 50);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][1], false);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][1], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][1], false);

	pJobMixTD[playerid][2] = CreatePlayerTextDraw(playerid, 317.000000, 218.000000, "400");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][2], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][2], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][2], 400.000000, 72.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][2], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][2], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][2], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][2], -1962934017);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][2], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][2], 50);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][2], false);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][2], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][2], false);

	pJobMixTD[playerid][3] = CreatePlayerTextDraw(playerid, 357.000000, 218.000000, "332");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][3], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][3], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][3], 400.000000, 72.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][3], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][3], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][3], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][3], -1962934017);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][3], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][3], 50);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][3], false);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][3], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][3], false);

	pJobMixTD[playerid][4] = CreatePlayerTextDraw(playerid, 390.000000, 218.000000, "762");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][4], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][4], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][4], 400.000000, 72.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][4], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][4], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][4], TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][4], -1962934017);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][4], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][4], 50);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][4], false);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][4], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][4], false);

	pJobMixTD[playerid][5] = CreatePlayerTextDraw(playerid, 223.000000, 273.000000, "TS");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][5], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][5], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][5], 250.500000, 13.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][5], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][5], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][5], TEXT_DRAW_ALIGN:1);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][5], -1);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][5], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][5], 9109759);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][5], true);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][5], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][5], true);

	pJobMixTD[playerid][6] = CreatePlayerTextDraw(playerid, 261.000000, 273.000000, "TP");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][6], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][6], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][6], 288.500000, 13.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][6], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][6], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][6], TEXT_DRAW_ALIGN:1);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][6], -1);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][6], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][6], 9109759);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][6], true);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][6], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][6], true);

	pJobMixTD[playerid][7] = CreatePlayerTextDraw(playerid, 299.000000, 273.000000, "TK");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][7], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][7], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][7], 327.000000, 13.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][7], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][7], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][7], TEXT_DRAW_ALIGN:1);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][7], -1);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][7], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][7], 9109759);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][7], true);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][7], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][7], true);

	pJobMixTD[playerid][8] = CreatePlayerTextDraw(playerid, 337.000000, 273.000000, "TK2");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][8], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][8], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][8], 365.000000, 13.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][8], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][8], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][8], TEXT_DRAW_ALIGN:1);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][8], -1);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][8], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][8], 9109759);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][8], true);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][8], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][8], true);

	pJobMixTD[playerid][9] = CreatePlayerTextDraw(playerid, 376.000000, 273.000000, "TA");
	PlayerTextDrawFont(playerid, pJobMixTD[playerid][9], TEXT_DRAW_FONT:1);
	PlayerTextDrawLetterSize(playerid, pJobMixTD[playerid][9], 0.261999, 1.350000);
	PlayerTextDrawTextSize(playerid, pJobMixTD[playerid][9], 404.500000, 13.000000);
	PlayerTextDrawSetOutline(playerid, pJobMixTD[playerid][9], 1);
	PlayerTextDrawSetShadow(playerid, pJobMixTD[playerid][9], 0);
	PlayerTextDrawAlignment(playerid, pJobMixTD[playerid][9], TEXT_DRAW_ALIGN:1);
	PlayerTextDrawColour(playerid, pJobMixTD[playerid][9], -1);
	PlayerTextDrawBackgroundColour(playerid, pJobMixTD[playerid][9], 255);
	PlayerTextDrawBoxColour(playerid, pJobMixTD[playerid][9], 9109759);
	PlayerTextDrawUseBox(playerid, pJobMixTD[playerid][9], true);
	PlayerTextDrawSetProportional(playerid, pJobMixTD[playerid][9], true);
	PlayerTextDrawSetSelectable(playerid, pJobMixTD[playerid][9], true);

	pSlumpMeter[playerid] = CreatePlayerProgressBar(playerid, 432.000000, 243.000000, 72.500000, 6.500000, -1, 100.000000, BAR_DIRECTION_RIGHT);
}

ShowJobCenterTD(playerid)
{
	for(new x; x < 30; x++)
	{
		TextDrawShowForPlayer(playerid, JobCenterTD[x]);
	}
	AllGuiHide(playerid);
}

HideJobCenterTD(playerid)
{
	for(new x; x < 30; x++)
	{
		TextDrawHideForPlayer(playerid, JobCenterTD[x]);
	}

	AllGuiShow(playerid);
	CancelSelectTextDraw(playerid);
}

ShowAreaSantaiTD(playerid)
{
	FtShow(playerid, FT_ZONE, "Informasi~n~Area santai");
}

HideAreaSantaiTD(playerid)
{
	FtHide(playerid, FT_ZONE);
}