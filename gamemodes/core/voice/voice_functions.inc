#include <YSI_Coding/y_hooks>

enum e_player_voice_stuff
{
    bool:pHasRadio,
    bool:pIsRadioOn,
    bool:pIsRadioMicOn,
    bool:pIsMegaOn,
    bool:pBroadcast,
    bool:pInBroadcast,
    bool:pIsCastMicOn,
    //VoiceModeDistance,
    pRadioFreq
};
new PlayerVoiceData[MAX_PLAYERS][e_player_voice_stuff];

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{

    //nanda
    if(PRESSED(KEY_YES) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && AccountData[playerid][pSpawned] && AccountData[playerid][IsLoggedIn] && PlayerVoiceData[playerid][pHasRadio] && PlayerVoiceData[playerid][pIsRadioOn])
    {
        switch(PlayerVoiceData[playerid][pIsRadioMicOn])
        {
            case false:
            {
                PlayerVoiceData[playerid][pIsRadioMicOn] = true;
                CallRemoteFunction("UpdatePlayerVoiceMicToggle", "id", playerid, 1);
                GameTextForPlayer(playerid, "Mic radio~n~~g~on", 5000, 6);
            }
            case true:
            {
                PlayerVoiceData[playerid][pIsRadioMicOn] = false;
                CallRemoteFunction("UpdatePlayerVoiceMicToggle", "id", playerid, 0);
                GameTextForPlayer(playerid, "Mic radio~n~~r~off", 5000, 6);
            }
        }
    }
    else if(PRESSED(KEY_FIRE) && (GetPlayerState(playerid) == PLAYER_STATE_DRIVER || GetPlayerState(playerid) == PLAYER_STATE_PASSENGER) && AccountData[playerid][pSpawned] && AccountData[playerid][IsLoggedIn] && PlayerVoiceData[playerid][pHasRadio] && PlayerVoiceData[playerid][pIsRadioOn])
    {
        switch(PlayerVoiceData[playerid][pIsRadioMicOn])
        {
            case false:
            {
                PlayerVoiceData[playerid][pIsRadioMicOn] = true;
                CallRemoteFunction("UpdatePlayerVoiceMicToggle", "id", playerid, 1);
                GameTextForPlayer(playerid, "Mic radio~n~~g~on", 5000, 6);
            }
            case true:
            {
                PlayerVoiceData[playerid][pIsRadioMicOn] = false;
                CallRemoteFunction("UpdatePlayerVoiceMicToggle", "id", playerid, 0);
                GameTextForPlayer(playerid, "Mic radio~n~~r~off", 5000, 6);
            }
        }
    }
    return 1;
}

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(clickedid == RadioVoiceTD[8])
    {
        if(PlayerVoiceData[playerid][pHasRadio])
        {
            switch(PlayerVoiceData[playerid][pIsRadioOn])
            {
                case false:
                {
                    PlayerVoiceData[playerid][pIsRadioOn] = true;
                    CallRemoteFunction("UpdatePlayerVoiceRadioToggle", "id", playerid, 1);
                    ShowTDN(playerid, NOTIFICATION_INFO, "Radio sekarang ~g~hidup");
                }
                case true:
                {
                    PlayerVoiceData[playerid][pIsRadioOn] = false;
                    CallRemoteFunction("UpdatePlayerVoiceRadioToggle", "id", playerid, 0);
                    ShowTDN(playerid, NOTIFICATION_INFO, "Radio sekarang ~r~mati");
                }
            }
            HideRadioVoiceTD(playerid);
        }
    }
    else if(clickedid == RadioVoiceTD[7])
    {
        if(PlayerVoiceData[playerid][pHasRadio])
        {
            Dialog_Show(playerid, "SetRadioFreq", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Radio Fx", 
            "Masukkan frekuensi radio yang ingin ditetapkan pada kolom di bawah ini\n\
            (Frekuensi harus berada di antara 0 - 9999)\n\
            Catatan: Masukkan frekuensi 0 untuk memutuskan saluran frekuensi/netral", "Set", "Batal");
        }
    }
    else if(clickedid == RadioVoiceTD[9])
    {
        HideRadioVoiceTD(playerid);
    }
    return 1;
}


Dialog:SetRadioFreq(playerid, response, listitem, inputtext[])
{
    if(!response) return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");

    new dfreq = strval(inputtext);

    if(dfreq < 0 || dfreq > 9999)
    {
        Dialog_Show(playerid, "SetRadioFreq", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Radio Fx", 
        "Masukkan frekuensi radio yang ingin ditetapkan pada kolom di bawah ini\n\
        (Frekuensi harus berada di antara 0 - 9999)\n\
        Catatan: Masukkan frekuensi 0 untuk memutuskan saluran frekuensi/netral", "Set", "Batal");
        return 1;
    }

    switch(dfreq)
    {
        case 1:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD && AccountData[playerid][pFaction] != FACTION_LSFD)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Freq 1 khusus Polisi tetapi bisa diakses EMS!");
        }
        case 2.. 21:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Freq 2 - 21 khusus polisi!");
        }
        case 22:
        {
            if(AccountData[playerid][pFaction] != FACTION_LSPD && AccountData[playerid][pFaction] != FACTION_LSFD)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Freq 22 khusus EMS tetapi bisa diakses Polisi!");
        }
        case 23:
        {
            if(AccountData[playerid][pFaction] != FACTION_SAGOV)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Freq 23 khusus Pemerintah!");
        }
        case 25:
        {
            if(AccountData[playerid][pFaction] != FACTION_UBER)
                return ShowTDN(playerid, NOTIFICATION_ERROR, "Freq 25 khusus Uber!");
        }
    }

    CallRemoteFunction("AssignFreqToFSVoice", "idd", playerid, PlayerVoiceData[playerid][pHasRadio], dfreq);

    PlayerVoiceData[playerid][pRadioFreq] = dfreq;

    new strls[128];
    format(strls, sizeof(strls), "%d", PlayerVoiceData[playerid][pRadioFreq]);
    PlayerTextDrawSetString(playerid, RadioVoiceFreqTD[playerid], strls);
    ShowTDN(playerid, NOTIFICATION_INFO, sprintf("Anda berhasil masuk ke freq %d", dfreq));
    HideRadioVoiceTD(playerid);
    return 1;
}