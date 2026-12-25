
ShowFivemNotify(playerid, const string:title[], const string:message[], const string:icon[] = "hud:radar_triads", timersa = 5)
{
	#pragma unused icon

	new head[64], sub[32], pos = strfind(title, "~n~", true);

	if(pos == -1)
	{
		strmid(head, title, 0, strlen(title), sizeof head);
		sub[0] = EOS;
	}
	else
	{
		strmid(head, title, 0, pos, sizeof head);
		strmid(sub, title, pos + 3, strlen(title), sizeof sub);
	}

	if(!NotifyPush(playerid, NOTIFY_CHANNEL_TOP, NOTIFICATION_INFO, head, message, sub, timersa * 1000)) return 0;
	return 1;
}
