


// ptask FadeTimer[200](playerid) 

// 	FadingStatus[playerid] --;


public OnScreenColourFadeComplete(playerid)
{
    if((GetPlayerScreenColour(playerid) & 0xFF) == 0xFF)
    {
        FadePlayerScreenColour(playerid, 0x00000000, 1000, 50);
    }
    return 1;
} 

FadeIn(playerid)
{
    PlayerPlaySound(playerid, 12201, 0.0, 0.0, 0.0);
    SetPlayerScreenColour(playerid, 0x00000000);
    FadePlayerScreenColour(playerid, 0x000000FF, 1000, 50);
    return 1;
}