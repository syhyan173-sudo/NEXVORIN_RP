

YCMD:alpr(playerid, params[], help)
{
	if(IsPlayerInAnyVehicle(playerid) && AccountData[playerid][pFaction] == FACTION_LSPD)
	{
		new vehicleid = GetPlayerVehicleID(playerid),
			Float: x, Float: y, Float: z, Float: a;

        if(vehicleid == PlayerFactionVehicle[playerid][AccountData[playerid][pFaction]])
        {
            if(IsABike(vehicleid))
                return ShowTDN(playerid, NOTIFICATION_ERROR, "You need to be inside a car to use speed radar!");

            if(!Vehicle_RadarToggle[vehicleid]) 
            {
                Vehicle_RadarToggle[vehicleid] = true;
                Player_RadarToggle[playerid] = true;
                
                GetVehiclePos (vehicleid, x, y, z);
                GetVehicleZAngle (vehicleid, a);
                SIM(playerid, ""WHITE"ALPR "GREEN"ON");
                Vehicle_CheckingSpeed[vehicleid] = repeat Vehicle_CheckSpeed(vehicleid);
            
                foreach(new i : Player) if (IsPlayerInVehicle(i, vehicleid))
                {
                    ShowALPRTD(i);
                }
                Player_RadarToggle[playerid] = true;
            }
            else
            {
                Vehicle_RadarToggle[vehicleid] = false;
                Player_RadarToggle[playerid] = false;
                stop Vehicle_CheckingSpeed[vehicleid];

                SIM(playerid, ""WHITE"ALPR "RED"OFF");
                foreach(new i : Player) if (IsPlayerInVehicle (i, vehicleid))
                {
                    HideALPRTD(i);
                }
                Player_RadarToggle[playerid] = false;
            }
		}
	}
	else ShowTDN(playerid, NOTIFICATION_ERROR, "Ini bukan kendaraan fraksi milik mu!");
	return 1;
}

Vehicle_GetFrontID(vehid)
{
    new Float: temp = 7.0;
	new j = 0;
	foreach(new i : Vehicle)
	{
	    new Float: a, Float: x1, Float: y1, Float: z1, Float: x2, Float: y2, Float: z2;
    	GetVehiclePos (vehid, x1, y1, z1);
    	GetVehicleZAngle (vehid, a);
 		if (i != vehid)
 		{
	 		if (GetVehiclePos (i, x2, y2, z2))
			{
				new Float: distance = floatsqroot (floatpower ((x1 - x2), 2) + floatpower ((y1 - y2), 2) + floatpower ((z1 - z2), 2));
				GetVehicleZAngle (vehid, a);
				
				if (distance < 300.0)
				{
    				x1 = x1 + (distance * floatsin(-a, degrees));
					y1 = y1 + (distance * floatcos(-a, degrees));

					distance = floatsqroot ((floatpower ((x1 - x2), 2)) + (floatpower ((y1 - y2), 2)));

					if (temp > distance)
					{
						temp = distance;
						j = i;
					}
				}
			}
		}
	}
	if (temp < 7.0) return j;
	return -1;
}

timer Vehicle_CheckSpeed[1000](vehicleid)
{
	if(Vehicle_RadarToggle[vehicleid])
	{
		new vehid = Vehicle_GetFrontID(vehicleid);
        new index = Vehicle_GetIterID(vehid);
		if (vehid == -1 || index == -1)
		{
			foreach(new i : Player) if(IsPlayerInVehicle (i, vehicleid))
			{
				PlayerTextDrawSetString(i, ALPRPTD[i][0], "000");
				PlayerTextDrawSetString(i, ALPRPTD[i][1], "N/A");
				PlayerTextDrawSetString(i, ALPRPTD[i][2], "N/A");
			}
		}
		else
		{
			foreach(new i : Player) if(IsPlayerInVehicle (i, vehicleid))
			{
				new speed = floatround(EVF::GetVehicleSpeed(vehid));
				PlayerTextDrawSetString(i, ALPRPTD[i][2], sprintf("%s", GetVehicleModelName(GetVehicleModel(vehid))));
				PlayerTextDrawSetString(i, ALPRPTD[i][0], sprintf("%d", speed));
				PlayerTextDrawSetString(i, ALPRPTD[i][1], sprintf("%s", PlayerVehicle[index][pVehPlate]));
			}
		}
	}
	return 1;
}

hook OnPlayerStateChange(playerid, PLAYER_STATE:newstate_, PLAYER_STATE:oldstate_)
{
	new newstate = _:newstate_;
	new oldstate = _:oldstate_;
	if((oldstate == _:PLAYER_STATE_ONFOOT) && (newstate == _:PLAYER_STATE_PASSENGER || newstate == _:PLAYER_STATE_DRIVER))
	{
		if(SavingVehID[playerid] != INVALID_VEHICLE_ID)
		{
			if(Vehicle_RadarToggle[SavingVehID[playerid]])
			{
                SEM(playerid, "ALPR "GREEN"ON");
                Player_RadarToggle[playerid] = true;
				ShowALPRTD(playerid);
			}
		}
	}

	if((oldstate == _:PLAYER_STATE_DRIVER || oldstate == _:PLAYER_STATE_PASSENGER) && (newstate == _:PLAYER_STATE_ONFOOT))
	{
		if(SavingVehID[playerid] != INVALID_VEHICLE_ID)
		{
			if(Vehicle_RadarToggle[SavingVehID[playerid]])
			{
                SEM(playerid, "ALPR "RED"OFF");
                Player_RadarToggle[playerid] = false;
				SavingVehID[playerid] = INVALID_VEHICLE_ID;
				HideALPRTD(playerid);
			}
		}
	}
}

hook OnVehicleDeath(vehicleid, killerid)
{
	#pragma unused killerid
	if(Vehicle_RadarToggle[vehicleid])
	{
		stop Vehicle_CheckingSpeed[vehicleid];
		Vehicle_RadarToggle[vehicleid] = false;
		foreach(new i : Player)
		{
			if (IsPlayerInVehicle (i, vehicleid))
			{
				HideALPRTD(i);
			}
            Player_RadarToggle[i] = false;
		}
	}
}
