
#include "core/cef/cef_api"

#define RADIAL_HIDE_DELAY		340
#define RADIAL_LIST_PAGE		6
#define RADIAL_LIST_MAX			40
#define RADIAL_LABEL_MAX		128

enum
{
	RADIAL_ACT_CLOSE,
	RADIAL_ACT_HP,
	RADIAL_ACT_INVENTORY,
	RADIAL_ACT_KENDARAAN,
	RADIAL_ACT_FASHION,
	RADIAL_ACT_KTP,
	RADIAL_ACT_DOKUMEN,
	RADIAL_ACT_INVOICE,
	RADIAL_ACT_VEH_BACK,
	RADIAL_ACT_VEH_KUNCI,
	RADIAL_ACT_VEH_LAMPU,
	RADIAL_ACT_VEH_BAGASI,
	RADIAL_ACT_VEH_TRUNK,
	RADIAL_ACT_VEH_HOOD
};

new bool:RadialReady[MAX_PLAYERS],
	bool:RadialOpen[MAX_PLAYERS],
	RadialHideTimer[MAX_PLAYERS];

new RadialListDlg[MAX_PLAYERS][32],
	RadialListCount[MAX_PLAYERS],
	RadialListPage[MAX_PLAYERS];

forward OnRadialHideFinished(playerid);
forward ShopWarung1OnCefInitialize(playerid, success);
forward PhoneOnCefInitialize(playerid, success);
forward PBOnCefInitialize(playerid, success);
forward PBOnBrowserCreated(playerid);
forward PhoneOnBrowserCreated(playerid);
forward PhoneShowUI(playerid);
forward PhoneHideUI(playerid);
forward ShopWarung1OnBrowserCreated(playerid);
forward ClothesShopOnCefInitialize(playerid, success);
forward ClothesShopOnBrowserCreated(playerid);
forward InvOnCefInitialize(playerid, success);
forward InvOnBrowserCreated(playerid);
forward ElectronicShopOnCefInitialize(playerid, success);
forward ElectronicShopOnBrowserCreated(playerid);
forward CardealerCefOnCefInitialize(playerid, success);
forward CardealerCefOnBrowserCreated(playerid);
forward ATMCefOnCefInitialize(playerid, success);
forward ATMCefBrowserCreated(playerid);
forward ModshopCefOnCefInitialize(playerid, success);
forward ModshopCefBrowserCreated(playerid);
forward GarageCefOnCefInitialize(playerid, success);
forward GarageCefBrowserCreated(playerid);
forward OnCefBrowserCreated(playerid, browserid, status_code);
forward OnRadialReady(playerid, browserid);
forward GasOnCefInitialize(playerid, success);
forward TollCefOnCefInitialize(playerid, success);
forward TollCefBrowserCreated(playerid);
forward GasOnBrowserCreated(playerid);
forward BarOnBrowserCreated(playerid);

forward OnRadialClose(playerid, browserid);
forward OnRadialHP(playerid, browserid);
forward OnRadialInventory(playerid, browserid);
forward OnRadialKendaraan(playerid, browserid);
forward OnRadialFashion(playerid, browserid);
forward OnRadialKTP(playerid, browserid);
forward OnRadialDokumen(playerid, browserid);
forward OnRadialInvoice(playerid, browserid);
forward OnRadialVehBack(playerid, browserid);
forward OnRadialVehKunci(playerid, browserid);
forward OnRadialVehLampu(playerid, browserid);
forward OnRadialVehBagasi(playerid, browserid);
forward OnRadialVehTrunk(playerid, browserid);
forward OnRadialVehHood(playerid, browserid);
forward OnRadialL0(playerid, browserid);
forward OnRadialL1(playerid, browserid);
forward OnRadialL2(playerid, browserid);
forward OnRadialL3(playerid, browserid);
forward OnRadialL4(playerid, browserid);
forward OnRadialL5(playerid, browserid);
forward OnRadialLNext(playerid, browserid);
forward OnRadialLPrev(playerid, browserid);

RadialKillHideTimer(playerid)
{
	if(RadialHideTimer[playerid])
	{
		KillTimer(RadialHideTimer[playerid]);
		RadialHideTimer[playerid] = 0;
	}
	return 1;
}

CloseRadialUIInstant(playerid)
{
	RadialOpen[playerid] = false;
	RadialKillHideTimer(playerid);

	CEF_FocusBrowser(playerid, RADIAL_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, false);
	return 1;
}

HideRadialUI(playerid)
{
	if(!RadialOpen[playerid]) return 1;

	RadialOpen[playerid] = false;
	CEF_EmitEvent(playerid, RADIAL_CEF_BROWSER, "radial:hide");

	RadialKillHideTimer(playerid);
	RadialHideTimer[playerid] = SetTimerEx("OnRadialHideFinished", RADIAL_HIDE_DELAY, false, "i", playerid);
	return 1;
}

public OnRadialHideFinished(playerid)
{
	RadialHideTimer[playerid] = 0;

	if(!IsPlayerConnected(playerid) || RadialOpen[playerid]) return 1;

	CEF_FocusBrowser(playerid, RADIAL_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, false);
	return 1;
}

ShowRadialUI(playerid)
{
	if(!RadialReady[playerid]) return ShowTDN(playerid, NOTIFICATION_ERROR, "Radial menu belum siap, pastikan client CEF Anda aktif!");

	RadialKillHideTimer(playerid);
	RadialListCount[playerid] = 0;
	AllGuiHide(playerid);

	RadialOpen[playerid] = true;
	CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, RADIAL_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, RADIAL_CEF_BROWSER, "radial:show");
	return 1;
}

CreateRadialUI()
{
	CEF_AddResource(CEF_RESOURCE_RADIAL);
	CreateDialogCefUI();
	CreateNewbieUI();

	CEF_RegisterEvent("radial:ready", "OnRadialReady");
	CEF_RegisterEvent("radial:close", "OnRadialClose");
	CEF_RegisterEvent("radial:hp", "OnRadialHP");
	CEF_RegisterEvent("radial:inventory", "OnRadialInventory");
	CEF_RegisterEvent("radial:kendaraan", "OnRadialKendaraan");
	CEF_RegisterEvent("radial:fashion", "OnRadialFashion");
	CEF_RegisterEvent("radial:ktp", "OnRadialKTP");
	CEF_RegisterEvent("radial:dokumen", "OnRadialDokumen");
	CEF_RegisterEvent("radial:invoice", "OnRadialInvoice");
	CEF_RegisterEvent("radial:v_back", "OnRadialVehBack");
	CEF_RegisterEvent("radial:v_kunci", "OnRadialVehKunci");
	CEF_RegisterEvent("radial:v_lampu", "OnRadialVehLampu");
	CEF_RegisterEvent("radial:v_bagasi", "OnRadialVehBagasi");
	CEF_RegisterEvent("radial:v_trunk", "OnRadialVehTrunk");
	CEF_RegisterEvent("radial:v_hood", "OnRadialVehHood");

	CEF_RegisterEvent("radial:l0", "OnRadialL0");
	CEF_RegisterEvent("radial:l1", "OnRadialL1");
	CEF_RegisterEvent("radial:l2", "OnRadialL2");
	CEF_RegisterEvent("radial:l3", "OnRadialL3");
	CEF_RegisterEvent("radial:l4", "OnRadialL4");
	CEF_RegisterEvent("radial:l5", "OnRadialL5");
	CEF_RegisterEvent("radial:lnext", "OnRadialLNext");
	CEF_RegisterEvent("radial:lprev", "OnRadialLPrev");
	return 1;
}

#define CEF_INIT_STEP_DELAY		100

new CefInitSession[MAX_PLAYERS];

forward CefInitStep(playerid, step, session);

public CefInitStep(playerid, step, session)
{
	if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
	if(!IsPlayerConnected(playerid) || session != CefInitSession[playerid]) return 0;

	switch(step)
	{
		case 0: AuthCefOnCefInitialize(playerid, true);
		case 1: DialogOnCefInitialize(playerid, true);
		case 2: NotifyOnCefInitialize(playerid, true);
		case 3: HudOnCefInitialize(playerid, true);
		case 4: SpeedoOnCefInitialize(playerid, true);
		case 5: CompassOnCefInitialize(playerid, true);
		case 6: ShopWarung1OnCefInitialize(playerid, true);
		case 7: ClothesShopOnCefInitialize(playerid, true);
		case 8: ElectronicShopOnCefInitialize(playerid, true);
		case 9: CardealerCefOnCefInitialize(playerid, true);
		case 10: ATMCefOnCefInitialize(playerid, true);
		case 28: ModshopCefOnCefInitialize(playerid, true);
		case 29: ModifCefOnCefInitialize(playerid, true);
		case 11: GarageCefOnCefInitialize(playerid, true);
		case 12: PhoneOnCefInitialize(playerid, true);
		case 13: TargetOnCefInitialize(playerid, true);
		case 14: CSOnCefInitialize(playerid, true);
		case 15: PBOnCefInitialize(playerid, true);
		case 16: InvOnCefInitialize(playerid, true);
		case 17: SettingHudOnCefInitialize(playerid, true);
		case 18: GasOnCefInitialize(playerid, true);
		case 19: TollCefOnCefInitialize(playerid, true);
		case 20: DocsOnCefInitialize(playerid, true);
		case 21: InsuOnCefInitialize(playerid, true);
		case 22: NewbieOnCefInitialize(playerid, true);
		case 23: KnockUIOnCefInitialize(playerid, true);
		case 24: AnnounceUIOnCefInitialize(playerid, true);
		case 25: WarnUIOnCefInitialize(playerid, true);
		case 26: BanUIOnCefInitialize(playerid, true);
		case 27: NotifCamOnCefInitialize(playerid, true);
		case 30:
		{
			CustomCharOnCefInitialize(playerid, true);
			HideNativeHUD(playerid);
			CEF_CreateBrowser(playerid, RADIAL_CEF_BROWSER, CEF_URL_RADIAL, false, true);
			CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, false);
		}
		default: return 1; // selesai
	}

	SetTimerEx("CefInitStep", CEF_INIT_STEP_DELAY, false, "iii", playerid, step + 1, session);
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	CefInitSession[playerid]++;
	return 1;
}

public OnCefInitialize(playerid, bool:success, E_CEF_INIT_REASON:reason, const message[])
{
	RadialReady[playerid] = false;
	RadialOpen[playerid] = false;
	RadialKillHideTimer(playerid);

	CefInitSession[playerid]++;

	if(!success)
	{
		HudOnCefInitialize(playerid, success);
		SpeedoOnCefInitialize(playerid, success);
		CompassOnCefInitialize(playerid, success);
		NotifyOnCefInitialize(playerid, success);
		NotifCamOnCefInitialize(playerid, success);
		ShopWarung1OnCefInitialize(playerid, success);
		ClothesShopOnCefInitialize(playerid, success);
		ElectronicShopOnCefInitialize(playerid, success);
		CardealerCefOnCefInitialize(playerid, success);
		ATMCefOnCefInitialize(playerid, success);
		ModshopCefOnCefInitialize(playerid, success);
		ModifCefOnCefInitialize(playerid, success);
		GarageCefOnCefInitialize(playerid, success);
		PhoneOnCefInitialize(playerid, success);
		TargetOnCefInitialize(playerid, success);
		CSOnCefInitialize(playerid, success);
		PBOnCefInitialize(playerid, success);
		InvOnCefInitialize(playerid, success);
		SettingHudOnCefInitialize(playerid, success);
		AuthCefOnCefInitialize(playerid, success);
		GasOnCefInitialize(playerid, success);
		TollCefOnCefInitialize(playerid, success);

		DocsOnCefInitialize(playerid, success);
		DialogOnCefInitialize(playerid, success);
		InsuOnCefInitialize(playerid, success);
		NewbieOnCefInitialize(playerid, success);
		KnockUIOnCefInitialize(playerid, success);
		AnnounceUIOnCefInitialize(playerid, success);
		WarnUIOnCefInitialize(playerid, success);
		BanUIOnCefInitialize(playerid, success);
		CustomCharOnCefInitialize(playerid, success);
		return 1;
	}

	CefInitStep(playerid, 0, CefInitSession[playerid]);
	return 1;
}

public OnCefBrowserCreated(playerid, browserid, status_code)
{
	if(!IsPlayerConnected(playerid)) return 1;

	if(browserid == DIALOG_CEF_BROWSER) return DialogOnBrowserCreated(playerid);
	if(browserid == SPEEDO_CEF_BROWSER) return SpeedoOnBrowserCreated(playerid);
	if(browserid == HUD_CEF_BROWSER) return HudOnBrowserCreated(playerid);
	if(browserid == SETTINGHUD_BROWSER) return SettingHudOnBrowserCreated(playerid);
	if(browserid == GAS_CEF_BROWSER) return GasOnBrowserCreated(playerid);
	if(browserid == FUELBAR_CEF_BROWSER) return BarOnBrowserCreated(playerid);
	if(browserid == COMPASS_CEF_BROWSER) return CompassOnBrowserCreated(playerid);
	if(browserid == NOTIFY_CEF_BROWSER) return NotifyOnBrowserCreated(playerid);
	if(browserid == NOTIFCAM_CEF_BROWSER) return NotifCamOnBrowserCreated(playerid);
	if(browserid == PHONE_CEF_BROWSER) return PhoneOnBrowserCreated(playerid);
	if(browserid == SHOP_WARUNG1_CEF_BROWSER) return ShopWarung1OnBrowserCreated(playerid);
	if(browserid == CLOTHES_CEF_BROWSER) return ClothesShopOnBrowserCreated(playerid);
	if(browserid == ELECTRONIC_SHOP_BROWSER) return ElectronicShopOnBrowserCreated(playerid);
	if(browserid == CARDEALER_CEF_BROWSER) return CardealerCefOnBrowserCreated(playerid);
	if(browserid == ATMCEF_BROWSER) return ATMCefBrowserCreated(playerid);
	if(browserid == MODSHOP_CEF_BROWSER) return ModshopCefBrowserCreated(playerid);
	if(browserid == MODIF_CEF_BROWSER) return ModifCefBrowserCreated(playerid);
	if(browserid == TOLL_CEF_BROWSER) return TollCefBrowserCreated(playerid);
	if(browserid == GARAGE_CEF_BROWSER) return GarageCefBrowserCreated(playerid);
	if(browserid == TARGET_CEF_BROWSER) return TargetOnBrowserCreated(playerid);
	if(browserid == CS_CEF_BROWSER) return CSOnBrowserCreated(playerid);
	if(browserid == PB_CEF_BROWSER) return PBOnBrowserCreated(playerid);
	if(browserid == INV_CEF_BROWSER) return InvOnBrowserCreated(playerid);
	if(browserid == INSU_CEF_BROWSER) return InsuOnBrowserCreated(playerid);
	if(browserid == NEWBIE_CEF_BROWSER) return NewbieOnBrowserCreated(playerid);
	if(browserid == KNOCK_CEF_BROWSER) return KnockUIOnBrowserCreated(playerid);
	if(browserid == ANNOUNCE_CEF_BROWSER) return AnnounceUIOnBrowserCreated(playerid);
	if(browserid == WARN_CEF_BROWSER) return WarnUIOnBrowserCreated(playerid);
	if(browserid == BANPOP_CEF_BROWSER || browserid == BANLOGIN_CEF_BROWSER) return BanUIOnBrowserCreated(playerid, browserid);

	if(browserid == AUTH_CEF_BROWSER) return AuthBrowserCreated(playerid);
	if(browserid == DOCS_CEF_BROWSER) return DocsOnBrowserCreated(playerid);
	if(browserid == CUSTOMCHAR_CEF_BROWSER) return CustomCharOnBrowserCreated(playerid);

	if(browserid != RADIAL_CEF_BROWSER) return 1;


	CEF_FocusBrowser(playerid, RADIAL_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, false);
	return 1;
}

public OnRadialReady(playerid, browserid)
{
	#pragma unused browserid

	RadialReady[playerid] = true;
	return 1;
}

stock RadialEmitText(playerid, const evt[], idx, const text[])
{
	new len = strlen(text),
		parts = (len + 31) / 32;

	if(parts == 0) parts = 1;
	if(parts > 4) parts = 4;

	for(new p = 0; p < parts; p++)
	{
		new cells[8];
		for(new c = 0; c < 8; c++)
		{
			new value = 0;
			for(new b = 0; b < 4; b++)
			{
				new at = (p * 32) + (c * 4) + b;
				if(at < len) value |= (text[at] & 0xFF) << (b * 8);
			}
			cells[c] = value;
		}

		CEF_EmitEvent(playerid, RADIAL_CEF_BROWSER, evt,
			1, idx, 1, p,
			1, cells[0], 1, cells[1], 1, cells[2], 1, cells[3],
			1, cells[4], 1, cells[5], 1, cells[6], 1, cells[7]);
	}
	return parts;
}

stock RadialLineAt(const info[], from, label[], size)
{
	new len = strlen(info),
		pos = from,
		out = 0,
		skip = 0;

	while(pos < len && info[pos] != '\n')
	{
		new ch = info[pos];

		if(ch == '{') skip = 1;
		else if(ch == '}') skip = 0;
		else if(!skip)
		{
			if(out == 0 && (ch == '\t' || ch == ' ')) {}
			else if(ch == '\t')
			{
				if(out < size - 4)
				{
					label[out++] = ' ';
					label[out++] = '-';
					label[out++] = ' ';
				}
			}
			else if(out < size - 1)
			{
				label[out++] = ch;
			}
		}
		pos++;
	}
	label[out] = 0;

	if(pos < len) pos++;   // lewati '\n'
	return pos;
}

RadialListShowNow(playerid)
{
	RadialKillHideTimer(playerid);
	AllGuiHide(playerid);

	RadialOpen[playerid] = true;
	CEF_SetBrowserVisible(playerid, RADIAL_CEF_BROWSER, true);
	CEF_FocusBrowser(playerid, RADIAL_CEF_BROWSER, true);
	CEF_EmitEvent(playerid, RADIAL_CEF_BROWSER, "radial:lshow");
	return 1;
}

RadialDialogShow(playerid, const dialog[], DIALOG_STYLE:style, const caption[], const info[], const button1[], const button2[])
{
	new len = strlen(info),
		lines = 1,
		first = 0;

	if(!RadialReady[playerid] || len == 0 || style == DIALOG_STYLE_INPUT || style == DIALOG_STYLE_PASSWORD)
		return Dialog_Open(playerid, dialog, style, caption, info, button1, button2);

	for(new i = 0; i < len; i++)
	{
		if(info[i] == '\n') lines++;
	}
	if(info[len - 1] == '\n') lines--;

	if(style == DIALOG_STYLE_TABLIST_HEADERS)
	{
		new headerEnd = 0;
		while(headerEnd < len && info[headerEnd] != '\n') headerEnd++;
		first = (headerEnd < len) ? headerEnd + 1 : len;
		lines--;
	}

	if(lines <= 0) return Dialog_Open(playerid, dialog, style, caption, info, button1, button2);
	if(lines > RADIAL_LIST_MAX) lines = RADIAL_LIST_MAX;

	if(style == DIALOG_STYLE_MSGBOX) RadialListDlg[playerid][0] = 0;
	else format(RadialListDlg[playerid], 32, "%s", dialog);

	RadialListCount[playerid] = lines;
	RadialListPage[playerid] = 0;

	new title[RADIAL_LABEL_MAX + 1],
		label[RADIAL_LABEL_MAX + 1],
		pos = first;

	RadialLineAt(caption, 0, title, sizeof(title));

	CEF_EmitEvent(playerid, RADIAL_CEF_BROWSER, "radial:lbegin", 1, lines);
	RadialEmitText(playerid, "radial:ltitle", 0, title);

	for(new i = 0; i < lines; i++)
	{
		pos = RadialLineAt(info, pos, label, sizeof(label));
		RadialEmitText(playerid, "radial:litem", i, label);
	}

	RadialListShowNow(playerid);
	return 1;
}

RadialListPick(playerid, slot)
{
	new idx = (RadialListPage[playerid] * RADIAL_LIST_PAGE) + slot;
	if(idx < 0 || idx >= RadialListCount[playerid]) return 1;

	new name[32], fn[48];
	format(name, sizeof(name), "%s", RadialListDlg[playerid]);
	RadialListCount[playerid] = 0;

	HideRadialUI(playerid);
	AllGuiShow(playerid);

	if(!name[0]) return 1;

	format(fn, sizeof(fn), "dialog_%s", name);
	if(funcidx(fn) == -1) return 1;

	CallLocalFunction(fn, "iiis", playerid, 1, idx, "");
	return 1;
}

RadialListNav(playerid, step)
{
	new pages = (RadialListCount[playerid] + RADIAL_LIST_PAGE - 1) / RADIAL_LIST_PAGE;
	new page = RadialListPage[playerid] + step;

	if(pages < 1) pages = 1;
	if(page < 0) page = 0;
	if(page > pages - 1) page = pages - 1;

	RadialListPage[playerid] = page;
	return 1;
}

public OnRadialL0(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 0);
}

public OnRadialL1(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 1);
}

public OnRadialL2(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 2);
}

public OnRadialL3(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 3);
}

public OnRadialL4(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 4);
}

public OnRadialL5(playerid, browserid)
{
	#pragma unused browserid
	return RadialListPick(playerid, 5);
}

public OnRadialLNext(playerid, browserid)
{
	#pragma unused browserid
	return RadialListNav(playerid, 1);
}

public OnRadialLPrev(playerid, browserid)
{
	#pragma unused browserid
	return RadialListNav(playerid, -1);
}

stock HideNativeHUD(playerid)
{
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_HEALTH, false);
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_ARMOUR, false);
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_WEAPON, false);
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_AMMO, false);
    CEF_ToggleHudComponent(playerid, HUD_COMPONENT_MONEY, false);
    return 1;
}