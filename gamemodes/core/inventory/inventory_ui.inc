
#include "core/cef/cef_api"

#define INV_CEF_RESOURCE        "ui_inv_v2"
#define INV_CEF_URL             "http://cef/ui_inv_v2/index.html"
#define INV_PACK_CELLS          8
#define INV_HOTBAR_SLOTS        5
#define INV_GROUND_SLOTS        50
#define INV_NAME_LEN            32
#define INV_PICKUP_RANGE        1.5
#define INV_ARGUMENT_INTEGER    1

#define INV_TYPE_HOTBAR         1
#define INV_TYPE_PLAYER         2
#define INV_TYPE_OTHER          3

new bool:InvBrowserReady[MAX_PLAYERS],
    bool:InvUIOpen[MAX_PLAYERS],
    InvHotbar[MAX_PLAYERS][INV_HOTBAR_SLOTS][INV_NAME_LEN],
    InvGroundIdx[MAX_PLAYERS][INV_GROUND_SLOTS],
    InvGroundSig[MAX_PLAYERS];

forward CreateInventoryUI();
forward InvOnCefInitialize(playerid, success);
forward InvOnBrowserCreated(playerid);
forward OnInvUILoaded(playerid, browserid);
forward OnInvClose(playerid, browserid);
forward OnInvMove(playerid, browserid, fromtype, fromidx, totype, toidx, count);
forward OnInvUse(playerid, browserid, type, idx);
forward OnInvGive(playerid, browserid, type, idx, count);
forward InvGiveSelectedItem(playerid);
forward InvDropSelectedItem(playerid);

public InvOnCefInitialize(playerid, success)
{
	InvBrowserReady[playerid] = false;
	InvUIOpen[playerid] = false;
	InvGroundSig[playerid] = 0;

	for(new g = 0; g < INV_GROUND_SLOTS; g++)
		InvGroundIdx[playerid][g] = -1;

	if(!success) return 1;

	CEF_CreateBrowser(playerid, INV_CEF_BROWSER, INV_CEF_URL, false, true);
	CEF_SetBrowserVisible(playerid, INV_CEF_BROWSER, false);
	return 1;
}

public InvOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, INV_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, INV_CEF_BROWSER, false);
	return 1;
}

CreateInventoryUI()
{
	CEF_AddResource(INV_CEF_RESOURCE);

	CEF_RegisterEvent("inventory:uiLoaded", "OnInvUILoaded");
	CEF_RegisterEvent("inventory:close", "OnInvClose");
	CEF_RegisterEvent("inventory:move", "OnInvMove", INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER);
	CEF_RegisterEvent("inventory:use", "OnInvUse", INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER);
	CEF_RegisterEvent("inventory:give", "OnInvGive", INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER, INV_ARGUMENT_INTEGER);
	return 1;
}

stock Inv_PackText(const source[], packed[INV_PACK_CELLS])
{
	new len = strlen(source), index, value, character;

	for(new cell = 0; cell < INV_PACK_CELLS; cell++)
	{
		value = 0;
		for(new byte = 0; byte < 4; byte++)
		{
			character = 0;
			if(index < len)
			{
				character = source[index];
				if(character < 32 || character > 126) character = '?';
			}
			value |= (character << (byte * 8));
			index++;
		}
		packed[cell] = value;
	}
	return 1;
}

stock Inv_EmitItem(playerid, type, slot, qty, const name[])
{
	new packed[INV_PACK_CELLS];
	Inv_PackText(name, packed);

	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:item",
		1, type,
		1, slot,
		1, qty,
		1, GetItemWeight(name),
		1, packed[0], 1, packed[1], 1, packed[2], 1, packed[3],
		1, packed[4], 1, packed[5], 1, packed[6], 1, packed[7]
	);
	return 1;
}

stock Inv_HotbarFind(playerid, const name[])
{
	for(new j = 0; j < INV_HOTBAR_SLOTS; j++)
	{
		if(InvHotbar[playerid][j][0] && !strcmp(InvHotbar[playerid][j], name)) return j;
	}
	return -1;
}

stock Inv_HotbarClearName(playerid, const name[])
{
	for(new j = 0; j < INV_HOTBAR_SLOTS; j++)
	{
		if(InvHotbar[playerid][j][0] && !strcmp(InvHotbar[playerid][j], name))
			InvHotbar[playerid][j][0] = EOS;
	}
	return 1;
}

stock bool:Inv_ValidPlayerSlot(idx)
{
	return (idx >= 0 && idx < MAX_INVENTORY);
}

stock bool:Inv_ValidHotSlot(idx)
{
	return (idx >= 0 && idx < INV_HOTBAR_SLOTS);
}

stock bool:Inv_ValidGroundSlot(idx)
{
	return (idx >= 0 && idx < INV_GROUND_SLOTS);
}

stock bool:Inv_ValidRef(type, idx)
{
	switch(type)
	{
		case INV_TYPE_HOTBAR: return (idx >= 0 && idx < INV_HOTBAR_SLOTS);
		case INV_TYPE_PLAYER: return (idx >= 0 && idx < MAX_INVENTORY);
		case INV_TYPE_OTHER:  return (idx >= 0 && idx < INV_GROUND_SLOTS);
	}
	return false;
}

stock bool:Inv_ResolveName(playerid, type, idx, name[], len = INV_NAME_LEN)
{
	if(type == INV_TYPE_HOTBAR)
	{
		if(!Inv_ValidHotSlot(idx) || !InvHotbar[playerid][idx][0]) return false;
		strcopy(name, InvHotbar[playerid][idx], len);
		return true;
	}
	if(type == INV_TYPE_PLAYER)
	{
		if(!Inv_ValidPlayerSlot(idx) || !InventoryData[playerid][idx][invExists]) return false;
		strcopy(name, InventoryData[playerid][idx][invItem], len);
		return true;
	}
	return false;
}

stock bool:Inv_DroppedNear(playerid, i)
{
	if(i < 0 || i >= MAX_DROPPED_ITEMS) return false;
	if(!DroppedItems[i][droppedModel]) return false;
	if(GetPlayerInterior(playerid) != DroppedItems[i][droppedInt]) return false;
	if(GetPlayerVirtualWorld(playerid) != DroppedItems[i][droppedWorld]) return false;
	return IsPlayerInRangeOfPoint(playerid, INV_PICKUP_RANGE, DroppedItems[i][droppedPos][0], DroppedItems[i][droppedPos][1], DroppedItems[i][droppedPos][2]);
}

stock Inv_GroundSig(playerid)
{
	new sig = 0;
	for(new i = 0; i < MAX_DROPPED_ITEMS; i++)
	{
		if(Inv_DroppedNear(playerid, i))
			sig = sig * 31 + i * 7 + DroppedItems[i][droppedQuantity];
	}
	return sig;
}

stock Inv_HotbarReset(playerid)
{
	for(new j = 0; j < INV_HOTBAR_SLOTS; j++)
		InvHotbar[playerid][j][0] = EOS;
	return 1;
}

stock Inv_RestoreHotbar(playerid, idx, const name[])
{
	if(!Inv_ValidHotSlot(idx)) return 0;
	strcopy(InvHotbar[playerid][idx], name, INV_NAME_LEN);
	return 1;
}

stock Inv_SaveSlot(playerid, idx)
{
	if(!Inv_ValidPlayerSlot(idx) || !InventoryData[playerid][idx][invExists] || !InventoryData[playerid][idx][invID]) return 0;

	new query[160];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE `inventory` SET `invent_Slot` = %d WHERE `Owner_ID` = %d AND `invent_ID` = %d", idx, AccountData[playerid][pID], InventoryData[playerid][idx][invID]);
	return mysql_pquery(g_SQL, query);
}

stock Inv_SaveHotbar(playerid)
{
	new query[200];

	mysql_format(g_SQL, query, sizeof(query), "UPDATE `inventory` SET `invent_Hotbar` = 0 WHERE `Owner_ID` = %d", AccountData[playerid][pID]);
	mysql_pquery(g_SQL, query);

	for(new j = 0; j < INV_HOTBAR_SLOTS; j++)
	{
		if(!InvHotbar[playerid][j][0]) continue;

		mysql_format(g_SQL, query, sizeof(query), "UPDATE `inventory` SET `invent_Hotbar` = %d WHERE `Owner_ID` = %d AND `invent_Item` = '%e'", j + 1, AccountData[playerid][pID], InvHotbar[playerid][j]);
		mysql_pquery(g_SQL, query);
	}
	return 1;
}

stock Inv_SwapSlots(playerid, a, b)
{
	new
		bool:tmpExists = InventoryData[playerid][a][invExists],
		tmpID = InventoryData[playerid][a][invID],
		tmpModel = InventoryData[playerid][a][invModel],
		tmpQty = InventoryData[playerid][a][invQuantity],
		tmpItem[INV_NAME_LEN];

	strcopy(tmpItem, InventoryData[playerid][a][invItem]);

	InventoryData[playerid][a][invExists] = InventoryData[playerid][b][invExists];
	InventoryData[playerid][a][invID] = InventoryData[playerid][b][invID];
	InventoryData[playerid][a][invModel] = InventoryData[playerid][b][invModel];
	InventoryData[playerid][a][invQuantity] = InventoryData[playerid][b][invQuantity];
	strcopy(InventoryData[playerid][a][invItem], InventoryData[playerid][b][invItem]);

	InventoryData[playerid][b][invExists] = tmpExists;
	InventoryData[playerid][b][invID] = tmpID;
	InventoryData[playerid][b][invModel] = tmpModel;
	InventoryData[playerid][b][invQuantity] = tmpQty;
	strcopy(InventoryData[playerid][b][invItem], tmpItem);

	Inv_SaveSlot(playerid, a);
	Inv_SaveSlot(playerid, b);
	return 1;
}

stock Inv_SendState(playerid, mode)
{
	new name[INV_NAME_LEN], packed[INV_PACK_CELLS], idx, gcount = 0;

	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:begin", 1, mode);

	format(name, sizeof(name), "%s", GetPlayerRoleplayName(playerid));
	Inv_PackText(name, packed);
	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:name",
		1, packed[0], 1, packed[1], 1, packed[2], 1, packed[3],
		1, packed[4], 1, packed[5], 1, packed[6], 1, packed[7]
	);

	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:maxweight", 1, GetPlayerInventoryWeight(playerid));

	for(new j = 0; j < INV_HOTBAR_SLOTS; j++)
	{
		if(!InvHotbar[playerid][j][0]) continue;

		format(name, sizeof(name), "%s", InvHotbar[playerid][j]);
		idx = Inventory_GetItemID(playerid, name);
		if(idx == -1)
		{
			InvHotbar[playerid][j][0] = EOS;
			continue;
		}
		Inv_EmitItem(playerid, INV_TYPE_HOTBAR, j, InventoryData[playerid][idx][invQuantity], name);
	}

	for(new i = 0; i < MAX_INVENTORY; i++)
	{
		if(!InventoryData[playerid][i][invExists]) continue;

		format(name, sizeof(name), "%s", InventoryData[playerid][i][invItem]);
		if(Inv_HotbarFind(playerid, name) != -1) continue;

		Inv_EmitItem(playerid, INV_TYPE_PLAYER, i, InventoryData[playerid][i][invQuantity], name);
	}

	for(new i = 0; i < MAX_DROPPED_ITEMS && gcount < INV_GROUND_SLOTS; i++)
	{
		if(!Inv_DroppedNear(playerid, i)) continue;

		InvGroundIdx[playerid][gcount] = i;
		Inv_EmitItem(playerid, INV_TYPE_OTHER, gcount, DroppedItems[i][droppedQuantity], DroppedItems[i][droppedItem]);
		gcount++;
	}
	for(new g = gcount; g < INV_GROUND_SLOTS; g++)
		InvGroundIdx[playerid][g] = -1;

	InvGroundSig[playerid] = Inv_GroundSig(playerid);

	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:end");
	return 1;
}

stock Inventory_SyncUI(playerid)
{
	if(!IsPlayerConnected(playerid) || !InvBrowserReady[playerid] || !InvUIOpen[playerid]) return 0;
	return Inv_SendState(playerid, 0);
}

stock Inventory_OpenUI(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(!InvBrowserReady[playerid])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "UI inventory belum siap. Pastikan CEF client aktif lalu coba lagi.");

	InvUIOpen[playerid] = true;
	AccountData[playerid][pSelectInv] = -1;
	AccountData[playerid][pSelectItem] = -1;

	CEF_SetBrowserVisible(playerid, INV_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, INV_CEF_BROWSER, true);
	return Inv_SendState(playerid, 1);
}

stock Inventory_CloseUI(playerid)
{
	if(!IsPlayerConnected(playerid)) return 0;
	if(!InvUIOpen[playerid]) return 1;

	InvUIOpen[playerid] = false;
	CEF_EmitEvent(playerid, INV_CEF_BROWSER, "inv:close");
	CEF_FocusBrowser(playerid, INV_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, INV_CEF_BROWSER, false);
	return 1;
}

task InvGroundWatch[1000]()
{
	for(new p = 0; p < MAX_PLAYERS; p++)
	{
		if(!IsPlayerConnected(p) || !InvUIOpen[p] || !InvBrowserReady[p]) continue;
		if(Inv_GroundSig(p) != InvGroundSig[p]) Inventory_SyncUI(p);
	}
	return 1;
}


stock Inv_DropFromUI(playerid, type, idx, count)
{
	new name[INV_NAME_LEN], dataIdx;

	if(!Inv_ResolveName(playerid, type, idx, name)) return Inventory_SyncUI(playerid);

	dataIdx = Inventory_GetItemID(playerid, name);
	if(dataIdx == -1) return Inventory_SyncUI(playerid);

	new total = InventoryData[playerid][dataIdx][invQuantity];
	if(count <= 0 || count > total) count = total;

	AccountData[playerid][pSelectInv] = dataIdx;
	AccountData[playerid][pSelectItem] = dataIdx;
	AccountData[playerid][pItemQuantity] = count;

	InvKeepOpen[playerid] = true;
	InvDropSelectedItem(playerid);
	InvKeepOpen[playerid] = false;

	return Inventory_SyncUI(playerid);
}

stock Inv_PickupFromUI(playerid, gslot, totype, toidx)
{
	if(!Inv_ValidGroundSlot(gslot)) return Inventory_SyncUI(playerid);

	new id = InvGroundIdx[playerid][gslot];
	if(id < 0 || id >= MAX_DROPPED_ITEMS) return Inventory_SyncUI(playerid);

	new name[INV_NAME_LEN];
	strcopy(name, DroppedItems[id][droppedItem]);

	if(!Item_TryPickup(playerid, id)) return Inventory_SyncUI(playerid);

	if(totype == INV_TYPE_HOTBAR && Inv_ValidHotSlot(toidx))
	{
		strcopy(InvHotbar[playerid][toidx], name);
		Inv_SaveHotbar(playerid);
	}

	return Inventory_SyncUI(playerid);
}

public OnInvUILoaded(playerid, browserid)
{
	InvBrowserReady[playerid] = true;
	return 1;
}

public OnInvClose(playerid, browserid)
{
	Inventory_Close(playerid);
	return 1;
}

public OnInvMove(playerid, browserid, fromtype, fromidx, totype, toidx, count)
{
	if(!InvUIOpen[playerid]) return 1;

	if(!Inv_ValidRef(fromtype, fromidx) || !Inv_ValidRef(totype, toidx))
		return Inventory_SyncUI(playerid);
	if(count < 0) count = 0;

	if(totype == INV_TYPE_OTHER)
	{
		if(fromtype == INV_TYPE_PLAYER || fromtype == INV_TYPE_HOTBAR)
			return Inv_DropFromUI(playerid, fromtype, fromidx, count);
		return Inventory_SyncUI(playerid);
	}

	if(fromtype == INV_TYPE_OTHER)
		return Inv_PickupFromUI(playerid, fromidx, totype, toidx);

	if(fromtype == INV_TYPE_PLAYER && totype == INV_TYPE_PLAYER)
	{
		if(fromidx != toidx && Inv_ValidPlayerSlot(fromidx) && Inv_ValidPlayerSlot(toidx))
			Inv_SwapSlots(playerid, fromidx, toidx);
	}
	else if(fromtype == INV_TYPE_HOTBAR && totype == INV_TYPE_HOTBAR)
	{
		if(fromidx != toidx && Inv_ValidHotSlot(fromidx) && Inv_ValidHotSlot(toidx))
		{
			new tmp[INV_NAME_LEN];
			strcopy(tmp, InvHotbar[playerid][fromidx]);
			strcopy(InvHotbar[playerid][fromidx], InvHotbar[playerid][toidx]);
			strcopy(InvHotbar[playerid][toidx], tmp);
		}
	}
	else if(fromtype == INV_TYPE_PLAYER && totype == INV_TYPE_HOTBAR)
	{
		if(Inv_ValidPlayerSlot(fromidx) && InventoryData[playerid][fromidx][invExists] && Inv_ValidHotSlot(toidx))
		{
			new name[INV_NAME_LEN];
			strcopy(name, InventoryData[playerid][fromidx][invItem]);
			Inv_HotbarClearName(playerid, name);
			strcopy(InvHotbar[playerid][toidx], name);
		}
	}
	else if(fromtype == INV_TYPE_HOTBAR && totype == INV_TYPE_PLAYER)
	{
		if(Inv_ValidHotSlot(fromidx)) InvHotbar[playerid][fromidx][0] = EOS;
	}

	if(fromtype == INV_TYPE_HOTBAR || totype == INV_TYPE_HOTBAR)
		Inv_SaveHotbar(playerid);

	return Inventory_SyncUI(playerid);
}

public OnInvUse(playerid, browserid, type, idx)
{
	if(!InvUIOpen[playerid]) return 1;

	new name[INV_NAME_LEN];
	if(!Inv_ResolveName(playerid, type, idx, name)) return Inventory_SyncUI(playerid);

	if(AccountData[playerid][pActivityTime] != 0)
		return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

	if(AccountData[playerid][pKnockdown])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Karakter anda pingsan dan tidak dapat menggunakan item apapun!");

	if(!AccountData[playerid][pSpawned]) return 1;
	if(IsPlayerStunned(playerid) || AccountData[playerid][pCuffed] || AccountData[playerid][pBlindfolded])
		return ShowTDN(playerid, NOTIFICATION_ERROR, "Anda tidak dapat melakukannya saat ini!");

	if(Inventory_GetItemID(playerid, name) == -1) return Inventory_SyncUI(playerid);

	OnPlayerUseItem(playerid, name);
	return Inventory_SyncUI(playerid);
}

public OnInvGive(playerid, browserid, type, idx, count)
{
	if(!InvUIOpen[playerid]) return 1;

	new name[INV_NAME_LEN];
	if(!Inv_ResolveName(playerid, type, idx, name)) return Inventory_SyncUI(playerid);

	new dataIdx = Inventory_GetItemID(playerid, name);
	if(dataIdx == -1) return Inventory_SyncUI(playerid);

	if(count < 1) return ShowTDN(playerid, NOTIFICATION_ERROR, "Mohon masukkan jumlah yang ingin diberikan!");
	if(AccountData[playerid][pActivityTime] != 0)
		return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda sedang melakukan sesuatu, mohon tunggu progress bar selesai!");

	AccountData[playerid][pSelectInv] = dataIdx;
	AccountData[playerid][pSelectItem] = dataIdx;
	AccountData[playerid][pItemQuantity] = count;
	strcopy(InvGiveName[playerid], name, INV_NAME_LEN);

	return InvGiveSelectedItem(playerid);
}
