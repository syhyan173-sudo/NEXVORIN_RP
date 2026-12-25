#include <YSI_Coding/y_hooks>

new InviteTarget[MAX_PLAYERS];
new PlayerID[MAX_PLAYERS];

hook OnPlayerConnect(playerid)
{
    InviteTarget[playerid] = 0;
    PlayerID[playerid] = playerid;
    return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
    InviteTarget[playerid] = 0;
    return 1;
}

IsPlayerNearPartner(playerid)
{
    foreach(new i : Player)
    {
        if (i != playerid)
        {
            if (AccountData[playerid][pPartnerID] > 0 && AccountData[playerid][pID] == AccountData[i][pPartnerID])
            {
                return i;
            }
        }
    }
    return -1;
}

Dialog:RelationInformation(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        switch(listitem)
        {
            case 0:
            {
                if(AccountData[playerid][pStatus] == 0)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "You're not in any relationship");

                new
                    partnername[MAX_PLAYER_NAME], 
                    partnerdate, myskin, partnerskin, 
                    days, Float:progressvalue,
                    query[512];

                format(query, sizeof(query),
                    "SELECT p.Char_Skin AS MySkin, \
                    t.Char_Skin AS PartnerSkin, \
                    p.Char_PartnerName, \
                    p.Char_PartnerDate \
                    FROM player_characters p \
                    LEFT JOIN player_characters t ON t.Char_Name = p.Char_PartnerName \
                    WHERE p.pID = %d LIMIT 1",
                    AccountData[playerid][pID]
                );

                new Cache:checkname = mysql_query(g_SQL, query);

                if(cache_num_rows())
                {
                    cache_get_value_name_int(0, "MySkin", myskin);
                    cache_get_value_name_int(0, "PartnerSkin", partnerskin);
                    cache_get_value_name(0, "Char_PartnerName", partnername, MAX_PLAYER_NAME);
                    cache_get_value_name_int(0, "Char_PartnerDate", partnerdate);

                    PlayerTextDrawSetString(playerid, RelationTD[playerid][17], AccountData[playerid][pName]);
                    PlayerTextDrawSetString(playerid, RelationTD[playerid][18], partnername);
                    PlayerTextDrawSetPreviewModel(playerid, RelationTD[playerid][15], myskin);
                    PlayerTextDrawSetPreviewModel(playerid, RelationTD[playerid][16], partnerskin);

                    days = (gettime() - partnerdate) / 86400;
                    progressvalue = days * 262.0 / 90;
                    if(days >= 90)
                    {
                        PlayerTextDrawTextSize(playerid, RelationTD[playerid][2], 262.0, 3.0);
                    }
                    else
                    {
                        PlayerTextDrawTextSize(playerid, RelationTD[playerid][2], progressvalue, 3.0);
                    }
                    
                    
                    AllGuiHide(playerid);

                    ShowRelationTD(playerid);
                    SelectTextDraw(playerid, Y_NEXVORIN);
                    cache_delete(checkname);
                }
                else
                {
                    ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak memiliki partner!");
                    return 1;
                }
            }
            case 1:
            {
                Dialog_Show(playerid, "RelationInvites", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Relation Invite", ""RED"[PERINGATAN] "WHITE"Kamu tidak bisa menjalin hubungan dengan sesama jenis!!!\n\n"YELLOW"(Masukan id/kantong player yang ingin kamu ajak menjalin hubungan)", "Select", "Close");
            }
            case 2:
            {   
                if(AccountData[playerid][pStatus] == 0)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "You're not in any relationship");

                new targetid = IsPlayerNearPartner(playerid);

                if(targetid != INVALID_PLAYER_ID && IsPlayerConnected(targetid))
                {
                    if(targetid != playerid && IsPlayerInRangeOfPoint(playerid, 5.0, AccountData[targetid][pPos][0], AccountData[targetid][pPos][1], AccountData[targetid][pPos][2]))
                    {    
                        new nametarget[MAX_PLAYER_NAME], name[MAX_PLAYER_NAME];
                        GetPlayerName(targetid, nametarget, sizeof(nametarget));
                        GetPlayerName(playerid, name, sizeof(name));
                        SendClientMessageEx(playerid, Y_SERVER, "(Divorce) "WHITE"You have "RED" cut off "WHITE" your relationship with "YELLOW"%s!", nametarget);
                        SendClientMessageEx(targetid, Y_SERVER, "(Divorce) "WHITE"%s has "RED" broken off "WHITE" ties with your "YELLOW"!", name);

                        AccountData[playerid][pStatus] = 0;
                        AccountData[targetid][pStatus] = 0;

                        AccountData[playerid][pPartnerID] = 0;
                        AccountData[targetid][pPartnerID] = 0;

                        AccountData[playerid][pPartnerDate] = 0;
                        AccountData[targetid][pPartnerDate] = 0;

                        format(AccountData[playerid][pPartnerName], 64, "Single");
                        format(AccountData[targetid][pPartnerName], 64, "Single");
                        UpdateAccountData(playerid);
                    }
                    else ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu tidak di dekat partner mu!");
                }
                else
                {
                    mysql_tquery(g_SQL, sprintf("UPDATE `player_characters` SET `Char_Status` = '0', `Char_PartnerID` = '0', `Char_PartnerName` = 'Single', `Char_PartnerDate` = '0' WHERE pID = %d", AccountData[playerid][pPartnerID]));

                    AccountData[playerid][pStatus] = 0;
                    AccountData[playerid][pPartnerID] = 0;
                    AccountData[playerid][pPartnerDate] = 0;
                    AccountData[targetid][pPartnerDate] = 0;
                    format(AccountData[playerid][pPartnerName], 64, "Single");
                    UpdateAccountData(playerid);

                    SIM(playerid, ""WHITE"Pasangan Kamu tidak online tetapi Kamu memutuskan untuk putus, sekarang Kamu lajang!");
                }                                   
            }
        }
    }
    return 1;
}

YCMD:relationship(playerid, params[], help)
{
    Dialog_Show(playerid, "RelationInformation", DIALOG_STYLE_LIST, "Relationship Status", "Relation Check\n"GRAY"Relation Invite\nPartner Cut Off", "Select", "Cancel");
    return 1;
}

YCMD:relationcheck(playerid, params[], help)
{
    static
        userid;

    if(AccountData[playerid][pAdmin] < 4)
        return PermissionError(playerid);

    if(sscanf(params, "u", userid))
        return SUM(playerid, "/relationcheck [playerid/PartOfName]");

    new output[600], partnername[32];
    new partnerID = AccountData[userid][pPartnerID];


    format(output, sizeof(output), ""WHITE"["LIGHTGREEN"Relationship Status"WHITE"]\n\n");
    format(output, sizeof(output), "%s"WHITE"Nama Partner : "RED"%s (UniqueID: %d)\n", output, partnername, partnerID);
    if(AccountData[userid][pStatus] == 0) 
    {
        format(output, sizeof(output), "%s"WHITE"Status : "LIGHTGREEN"Single\n", output);
    }
    else if(AccountData[userid][pStatus] == 1) 
    {
        format(output, sizeof(output), "%s"WHITE"Status : "LIGHTGREEN"Dating\n", output);
    } 
    else if(AccountData[userid][pStatus] == 2) 
    {
        format(output, sizeof(output), "%s"WHITE"Status : "LIGHTGREEN"Married\n", output);  
        format(output, sizeof(output), "%s"WHITE"Government Allowance : "LIGHTGREEN"$500\n", output);
    }

    Dialog_Show(playerid, "ShowOnly", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Status Hubungan", output, "Close", "");
    return 1;
}


Dialog:RelationInvites(playerid, response, listitem, inputtext[])
{
    if(!response) return 1;

    new userid = strval(inputtext);

    if(userid == INVALID_PLAYER_ID || !IsPlayerNearPlayer(playerid, userid, 5.0))
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain itu terputus atau tidak di dekat Kamu.");

    if(userid == playerid)
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu tidak bisa berkencan dengan diri sendiri!.");

    if(AccountData[playerid][pGender] == AccountData[userid][pGender])
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu tidak dapat berkencan dengan jenis kelamin yang sama dengan Kamu!");

    InviteTarget[playerid] = userid;
    Dialog_Show(playerid, "RelationMenu", DIALOG_STYLE_LIST, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Relationship Invitation", "Invite to date\nMarry her!", "Select", "Cancel");
    return 1;
}

Dialog:RelationMenu(playerid, response, listitem, inputtext[])
{
    if(response)
    {
        new userid = InviteTarget[playerid], name[MAX_PLAYER_NAME], nametarget[MAX_PLAYER_NAME];
        GetPlayerName(userid, nametarget, sizeof(nametarget));
        GetPlayerName(playerid, name, sizeof(name));
        switch(listitem)
        {
            case 0:
            {
                if(AccountData[playerid][pStatus] >= 1)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Kamu sedang menjalin hubungan!.");
                    
                if(AccountData[userid][pStatus] >= 1)
                    return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain itu sedang menjalin hubungan!.");

                SIM(playerid, ""WHITE"Kamu telah mengundang "RED"%s"WHITE" untuk berkencan dengan Kamu!", nametarget);

                InviteTarget[userid] = playerid;

                new str[144];
                format(str, sizeof(str), ""RED"%s "WHITE"has invited you to date them", name);

                Dialog_Show(userid, "RelationInvite", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Relationship Invitation", str, "Accept", "Decline");
            }
            case 1:
            {
                if(IsPlayerInRangeOfPoint(playerid, 10.0, 1220.0037, -1446.7375, 45.2224))
                {
                    if(AccountData[playerid][pPartnerID] == AccountData[userid][pID])
                    {
                        InviteTarget[userid] = playerid;
                        SEM(playerid, "You have proposed"RED" %s "WHITE"to marry you!", nametarget);
                        
                        new str2[144];
                        format(str2, sizeof(str2), ""RED"%s "WHITE"has proposed you to marry them", name);

                        Dialog_Show(userid, "RelationInviteMarry", DIALOG_STYLE_MSGBOX, ""NEXVORIN"Nexvorin Roleplay"WHITE" - Relationship Invitation", str2, "Accept", "Decline");
                    }
                    else return SEM(playerid, "This player is not your partner!");
                }
                else return ShowTDN(playerid, NOTIFICATION_ERROR, "You're not inside the church!");
            }
        }
    }
    return 1;
}

Dialog:RelationInvite(playerid, response, listitem, inputtext[])
{
    new userid = InviteTarget[playerid];

    if(userid == INVALID_PLAYER_ID || !IsPlayerConnected(userid)) return 1;

    new name[MAX_PLAYER_NAME], nametarget[MAX_PLAYER_NAME];
    GetPlayerName(userid, nametarget, sizeof(nametarget));
    GetPlayerName(playerid, name, sizeof(name));

    if(response)
    {
        SendClientMessageEx(userid, Y_SERVER, "(Partner) "RED"%s "WHITE"accepted you to become your "LIGHTGREEN"partner", name);
        SendClientMessageEx(playerid, Y_SERVER, "(Partner) "RED"You "WHITE"accepted %s to become your "LIGHTGREEN"partner", nametarget);
        AccountData[playerid][pStatus] = 1;
        AccountData[userid][pStatus] = 1;
    
        GetPlayerName(playerid, AccountData[userid][pPartnerName], MAX_PLAYER_NAME);
        GetPlayerName(userid, AccountData[playerid][pPartnerName], MAX_PLAYER_NAME);

        AccountData[playerid][pPartnerID] = AccountData[userid][pID];
        AccountData[userid][pPartnerID] = AccountData[playerid][pID];

        AccountData[playerid][pPartnerDate] = gettime();
        AccountData[userid][pPartnerDate] = gettime();

        UpdateAccountData(playerid);
        UpdateAccountData(userid);

        InviteTarget[playerid] = 0;
        InviteTarget[userid] = 0; 
    }
    else
    {
        SendClientMessageEx(userid, Y_SERVER, "(Partner) "RED"%s "WHITE"denied you to become your "LIGHTGREEN"partner", name);
        SendClientMessageEx(playerid, Y_SERVER, "(Partner) "RED"You "WHITE"denied %s to become your "LIGHTGREEN"partner", nametarget);
        AccountData[playerid][pStatus] = 0;
        AccountData[userid][pStatus] = 0;
        InviteTarget[playerid] = 0;
        InviteTarget[userid] = 0; 
    }
    return 1;
}

Dialog:RelationInviteMarry(playerid, response, listitem, inputtext[])
{
    new userid = InviteTarget[playerid] , name[MAX_PLAYER_NAME], nametarget[MAX_PLAYER_NAME];
    GetPlayerName(userid, nametarget, sizeof(nametarget));
    GetPlayerName(playerid, name, sizeof(name));
    if(response)
    {
        SendClientMessageEx(userid, Y_SERVER, "(Married)" RED"%s "WHITE"accepted you to become your "LIGHTGREEN"lifetime partner", name);
        SendClientMessageEx(playerid, Y_SERVER, "(Married) "RED"You "WHITE"accepted %s to become your "LIGHTGREEN"lifetime partner", nametarget);

        // Status nikah
        AccountData[playerid][pStatus] = 2;
        AccountData[userid][pStatus] = 2;

        AccountData[playerid][pPartnerDate] = gettime();
        AccountData[userid][pPartnerDate] = gettime();
        
        GetPlayerName(playerid, AccountData[userid][pPartnerName], MAX_PLAYER_NAME);
        GetPlayerName(userid, AccountData[playerid][pPartnerName], MAX_PLAYER_NAME);

        AccountData[playerid][pPartnerID] = AccountData[userid][pID];
        AccountData[userid][pPartnerID] = AccountData[playerid][pID];

        SendClientMessageToAllEx(X11_WHITE, ""YELLOW"(Church) "RED"%s "WHITE"Telah menikah dan menjadi pasangan resmi "RED"%s", name, nametarget);

        UpdateAccountData(playerid);
        UpdateAccountData(userid);

        //Reset Invitation.
        InviteTarget[playerid] = 0;
        InviteTarget[userid] = 0; 
    }
    else
    {
        SendClientMessageEx(userid, Y_SERVER, "(Married) "RED"%s "WHITE"denied you to become your "LIGHTGREEN"lifetime partner", name);
        SendClientMessageEx(playerid, Y_SERVER, "(Married) "RED"You "WHITE"denied %s to become your "LIGHTGREEN"lifetime partner", nametarget);
        AccountData[playerid][pStatus] = 0;
        AccountData[userid][pStatus] = 0;
        InviteTarget[playerid] = 0;
        InviteTarget[userid] = 0; 
    }
    return 1;
}