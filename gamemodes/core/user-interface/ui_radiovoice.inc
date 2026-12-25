new Text:RadioVoiceTD[10],
    PlayerText:RadioVoiceFreqTD[MAX_PLAYERS],
    PlayerText:RadioVoiceInfoTD[MAX_PLAYERS];

CreateRadioVoiceTD()
{
    RadioVoiceTD[0] = TextDrawCreate(463.000000, 381.000000, "_");
    TextDrawFont(RadioVoiceTD[0], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[0], 0.600000, 12.600010);
    TextDrawTextSize(RadioVoiceTD[0], 298.500000, 82.500000);
    TextDrawSetOutline(RadioVoiceTD[0], 1);
    TextDrawSetShadow(RadioVoiceTD[0], 0);
    TextDrawAlignment(RadioVoiceTD[0], TEXT_DRAW_ALIGN:2);
    TextDrawColour(RadioVoiceTD[0], -1);
    TextDrawBackgroundColour(RadioVoiceTD[0], 255);
    TextDrawBoxColour(RadioVoiceTD[0], 255);
    TextDrawUseBox(RadioVoiceTD[0], true);
    TextDrawSetProportional(RadioVoiceTD[0], true);
    TextDrawSetSelectable(RadioVoiceTD[0], false);

    RadioVoiceTD[1] = TextDrawCreate(463.000000, 394.000000, "_");
    TextDrawFont(RadioVoiceTD[1], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[1], 0.600000, 10.300003);
    TextDrawTextSize(RadioVoiceTD[1], 298.500000, 75.000000);
    TextDrawSetOutline(RadioVoiceTD[1], 1);
    TextDrawSetShadow(RadioVoiceTD[1], 0);
    TextDrawAlignment(RadioVoiceTD[1], TEXT_DRAW_ALIGN:2);
    TextDrawColour(RadioVoiceTD[1], -1);
    TextDrawBackgroundColour(RadioVoiceTD[1], 255);
    TextDrawBoxColour(RadioVoiceTD[1], -741092353);
    TextDrawUseBox(RadioVoiceTD[1], true);
    TextDrawSetProportional(RadioVoiceTD[1], true);
    TextDrawSetSelectable(RadioVoiceTD[1], false);

    RadioVoiceTD[2] = TextDrawCreate(499.000000, 330.000000, "_");
    TextDrawFont(RadioVoiceTD[2], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[2], 0.600000, 5.500011);
    TextDrawTextSize(RadioVoiceTD[2], 298.500000, 6.000000);
    TextDrawSetOutline(RadioVoiceTD[2], 1);
    TextDrawSetShadow(RadioVoiceTD[2], 0);
    TextDrawAlignment(RadioVoiceTD[2], TEXT_DRAW_ALIGN:2);
    TextDrawColour(RadioVoiceTD[2], -1);
    TextDrawBackgroundColour(RadioVoiceTD[2], 255);
    TextDrawBoxColour(RadioVoiceTD[2], 255);
    TextDrawUseBox(RadioVoiceTD[2], true);
    TextDrawSetProportional(RadioVoiceTD[2], true);
    TextDrawSetSelectable(RadioVoiceTD[2], false);

    RadioVoiceTD[3] = TextDrawCreate(477.000000, 368.000000, "_");
    TextDrawFont(RadioVoiceTD[3], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[3], 0.600000, 2.300009);
    TextDrawTextSize(RadioVoiceTD[3], 298.500000, 15.500000);
    TextDrawSetOutline(RadioVoiceTD[3], 1);
    TextDrawSetShadow(RadioVoiceTD[3], 0);
    TextDrawAlignment(RadioVoiceTD[3], TEXT_DRAW_ALIGN:2);
    TextDrawColour(RadioVoiceTD[3], -1);
    TextDrawBackgroundColour(RadioVoiceTD[3], 255);
    TextDrawBoxColour(RadioVoiceTD[3], 255);
    TextDrawUseBox(RadioVoiceTD[3], true);
    TextDrawSetProportional(RadioVoiceTD[3], true);
    TextDrawSetSelectable(RadioVoiceTD[3], false);

    RadioVoiceTD[4] = TextDrawCreate(447.000000, 381.000000, "Arivenalkie");
    TextDrawFont(RadioVoiceTD[4], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[4], 0.162499, 0.949999);
    TextDrawTextSize(RadioVoiceTD[4], 499.500000, 17.000000);
    TextDrawSetOutline(RadioVoiceTD[4], 1);
    TextDrawSetShadow(RadioVoiceTD[4], 0);
    TextDrawAlignment(RadioVoiceTD[4], TEXT_DRAW_ALIGN:true);
    TextDrawColour(RadioVoiceTD[4], -1);
    TextDrawBackgroundColour(RadioVoiceTD[4], 255);
    TextDrawBoxColour(RadioVoiceTD[4], 50);
    TextDrawUseBox(RadioVoiceTD[4], false);
    TextDrawSetProportional(RadioVoiceTD[4], true);
    TextDrawSetSelectable(RadioVoiceTD[4], false);

    RadioVoiceTD[5] = TextDrawCreate(430.000000, 398.000000, "FREQ");
    TextDrawFont(RadioVoiceTD[5], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[5], 0.162499, 0.949999);
    TextDrawTextSize(RadioVoiceTD[5], 499.500000, 17.000000);
    TextDrawSetOutline(RadioVoiceTD[5], 0);
    TextDrawSetShadow(RadioVoiceTD[5], 0);
    TextDrawAlignment(RadioVoiceTD[5], TEXT_DRAW_ALIGN:true);
    TextDrawColour(RadioVoiceTD[5], 255);
    TextDrawBackgroundColour(RadioVoiceTD[5], 255);
    TextDrawBoxColour(RadioVoiceTD[5], 50);
    TextDrawUseBox(RadioVoiceTD[5], false);
    TextDrawSetProportional(RadioVoiceTD[5], true);
    TextDrawSetSelectable(RadioVoiceTD[5], false);

    RadioVoiceTD[6] = TextDrawCreate(463.000000, 421.000000, "_");
    TextDrawFont(RadioVoiceTD[6], TEXT_DRAW_FONT:true);
    TextDrawLetterSize(RadioVoiceTD[6], 0.600000, 3.500009);
    TextDrawTextSize(RadioVoiceTD[6], 298.500000, 82.500000);
    TextDrawSetOutline(RadioVoiceTD[6], 1);
    TextDrawSetShadow(RadioVoiceTD[6], 0);
    TextDrawAlignment(RadioVoiceTD[6], TEXT_DRAW_ALIGN:2);
    TextDrawColour(RadioVoiceTD[6], -1);
    TextDrawBackgroundColour(RadioVoiceTD[6], 255);
    TextDrawBoxColour(RadioVoiceTD[6], 255);
    TextDrawUseBox(RadioVoiceTD[6], true);
    TextDrawSetProportional(RadioVoiceTD[6], true);
    TextDrawSetSelectable(RadioVoiceTD[6], false);

    RadioVoiceTD[7] = TextDrawCreate(477.000000, 421.000000, "SETFQ");
    TextDrawFont(RadioVoiceTD[7], TEXT_DRAW_FONT:2);
    TextDrawLetterSize(RadioVoiceTD[7], 0.173997, 1.649999);
    TextDrawTextSize(RadioVoiceTD[7], 499.500000, 20.000000);
    TextDrawSetOutline(RadioVoiceTD[7], 0);
    TextDrawSetShadow(RadioVoiceTD[7], 0);
    TextDrawAlignment(RadioVoiceTD[7], TEXT_DRAW_ALIGN:true);
    TextDrawColour(RadioVoiceTD[7], -1);
    TextDrawBackgroundColour(RadioVoiceTD[7], 255);
    TextDrawBoxColour(RadioVoiceTD[7], 1296911871);
    TextDrawUseBox(RadioVoiceTD[7], true);
    TextDrawSetProportional(RadioVoiceTD[7], true);
    TextDrawSetSelectable(RadioVoiceTD[7], true);

    RadioVoiceTD[8] = TextDrawCreate(427.000000, 421.000000, "POWER");
    TextDrawFont(RadioVoiceTD[8], TEXT_DRAW_FONT:2);
    TextDrawLetterSize(RadioVoiceTD[8], 0.174998, 1.649999);
    TextDrawTextSize(RadioVoiceTD[8], 450.500000, 20.000000);
    TextDrawSetOutline(RadioVoiceTD[8], 0);
    TextDrawSetShadow(RadioVoiceTD[8], 0);
    TextDrawAlignment(RadioVoiceTD[8], TEXT_DRAW_ALIGN:true);
    TextDrawColour(RadioVoiceTD[8], -1);
    TextDrawBackgroundColour(RadioVoiceTD[8], 255);
    TextDrawBoxColour(RadioVoiceTD[8], 1296911871);
    TextDrawUseBox(RadioVoiceTD[8], true);
    TextDrawSetProportional(RadioVoiceTD[8], true);
    TextDrawSetSelectable(RadioVoiceTD[8], true);

    RadioVoiceTD[9] = TextDrawCreate(457.000000, 421.000000, "TTP");
    TextDrawFont(RadioVoiceTD[9], TEXT_DRAW_FONT:2);
    TextDrawLetterSize(RadioVoiceTD[9], 0.173997, 1.649999);
    TextDrawTextSize(RadioVoiceTD[9], 470.500000, 20.000000);
    TextDrawSetOutline(RadioVoiceTD[9], 0);
    TextDrawSetShadow(RadioVoiceTD[9], 0);
    TextDrawAlignment(RadioVoiceTD[9], TEXT_DRAW_ALIGN:true);
    TextDrawColour(RadioVoiceTD[9], -1);
    TextDrawBackgroundColour(RadioVoiceTD[9], 255);
    TextDrawBoxColour(RadioVoiceTD[9], 1296911871);
    TextDrawUseBox(RadioVoiceTD[9], true);
    TextDrawSetProportional(RadioVoiceTD[9], true);
    TextDrawSetSelectable(RadioVoiceTD[9], true);
}


CreateRadioVoiceFreqTD(playerid)
{
    RadioVoiceFreqTD[playerid] = CreatePlayerTextDraw(playerid, 463.000000, 401.000000, "1234");
    PlayerTextDrawFont(playerid, RadioVoiceFreqTD[playerid], TEXT_DRAW_FONT:3);
    PlayerTextDrawLetterSize(playerid, RadioVoiceFreqTD[playerid], 0.362500, 1.500000);
    PlayerTextDrawTextSize(playerid, RadioVoiceFreqTD[playerid], 499.500000, 41.500000);
    PlayerTextDrawSetOutline(playerid, RadioVoiceFreqTD[playerid], 0);
    PlayerTextDrawSetShadow(playerid, RadioVoiceFreqTD[playerid], 0);
    PlayerTextDrawAlignment(playerid, RadioVoiceFreqTD[playerid], TEXT_DRAW_ALIGN:2);
    PlayerTextDrawColour(playerid, RadioVoiceFreqTD[playerid], 255);
    PlayerTextDrawBackgroundColour(playerid, RadioVoiceFreqTD[playerid], 255);
    PlayerTextDrawBoxColour(playerid, RadioVoiceFreqTD[playerid], 50);
    PlayerTextDrawUseBox(playerid, RadioVoiceFreqTD[playerid], false);
    PlayerTextDrawSetProportional(playerid, RadioVoiceFreqTD[playerid], true);
    PlayerTextDrawSetSelectable(playerid, RadioVoiceFreqTD[playerid], false);
}

CreateRadioVoiceInfoTD(playerid)
{
    RadioVoiceInfoTD[playerid] = CreatePlayerTextDraw(playerid, 583.000000, 433.000000, "VOICE: ~b~NORMAL");
    PlayerTextDrawFont(playerid, RadioVoiceInfoTD[playerid], TEXT_DRAW_FONT:1);
    PlayerTextDrawLetterSize(playerid, RadioVoiceInfoTD[playerid], 0.212500, 1.049000);
    PlayerTextDrawTextSize(playerid, RadioVoiceInfoTD[playerid], 638.500000, -64.000000);
    PlayerTextDrawSetOutline(playerid, RadioVoiceInfoTD[playerid], 0);
    PlayerTextDrawSetShadow(playerid, RadioVoiceInfoTD[playerid], 0);
    PlayerTextDrawAlignment(playerid, RadioVoiceInfoTD[playerid], TEXT_DRAW_ALIGN:1);
    PlayerTextDrawColour(playerid, RadioVoiceInfoTD[playerid], -1);
    PlayerTextDrawBackgroundColour(playerid, RadioVoiceInfoTD[playerid], 255);
    PlayerTextDrawBoxColour(playerid, RadioVoiceInfoTD[playerid], 50);
    PlayerTextDrawUseBox(playerid, RadioVoiceInfoTD[playerid], false);
    PlayerTextDrawSetProportional(playerid, RadioVoiceInfoTD[playerid], true);
    PlayerTextDrawSetSelectable(playerid, RadioVoiceInfoTD[playerid], false);
}

ShowRadioVoiceTD(playerid)
{
    for(new x = 0; x < 10; x++)
    {
        TextDrawShowForPlayer(playerid, RadioVoiceTD[x]);
    }
    PlayerTextDrawShow(playerid, RadioVoiceFreqTD[playerid]);
    SelectTextDraw(playerid, X11_LIGHTGREEN);
}

HideRadioVoiceTD(playerid)
{
    for(new x = 0; x < 10; x++)
    {
        TextDrawHideForPlayer(playerid, RadioVoiceTD[x]);
    }
    PlayerTextDrawHide(playerid, RadioVoiceFreqTD[playerid]);
    CancelSelectTextDraw(playerid);

    RemovePlayerAttachedObject(playerid, 9);
    StopLoopingAnim(playerid);

    pShortcutResultShown[playerid] = false;
}