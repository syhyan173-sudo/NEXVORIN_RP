
ShowItemBox(playerid, const string[], const total[], model, time)
{
	#pragma unused model

	new type = NOTIFICATION_INFO;

	if(strfind(total, "Received", true) != -1) type = NOTIFICATION_SUCCESS;

	if(!NotifyPush(playerid, NOTIFY_CHANNEL_ITEM, type, string, total, "ITEM", time * 1000)) return 0;

	PlayerPlaySound(playerid, SOUND_GET_ITEM, 0.0, 0.0, 0.0);
	return 1;
}
