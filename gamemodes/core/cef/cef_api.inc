#include <YSI_Coding/y_hooks>

#if defined _CEF_API_INC
	#endinput
#endif
#define _CEF_API_INC


#define CEF_RESOURCE_RADIAL			"ui_radial"
#define CEF_URL_RADIAL				"http://cef/ui_radial/index.html"

#define CEF_RESOURCE_AUTH			"ui_auth_v10"
#define CEF_URL_AUTH				"http://cef/ui_auth_v10/index.html"

#define CEF_RESOURCE_DOCS			"ui_docs"
#define CEF_URL_DOCS				"http://cef/ui_docs/index.html"

#define CEF_RESOURCE_DIALOG			"ui_dialog"
#define CEF_URL_DIALOG				"http://cef/ui_dialog/index.html"
#define CEF_RESOURCE_ANNOUNCE			"ui_announce"
#define CEF_RESOURCE_WARN			"ui_warn"
#define CEF_RESOURCE_BANPOP			"ui_banpop"
#define CEF_URL_BANPOP				"http://cef/ui_banpop/index.html"
#define CEF_RESOURCE_BANLOGIN			"ui_banlogin"
#define CEF_URL_BANLOGIN				"http://cef/ui_banlogin/index.html"
#define CEF_URL_WARN				"http://cef/ui_warn/index.html"
#define CEF_URL_ANNOUNCE				"http://cef/ui_announce/index.html"

#define RADIAL_CEF_BROWSER			100
#define SPEEDO_CEF_BROWSER			101
#define HUD_CEF_BROWSER				102
#define COMPASS_CEF_BROWSER			103
#define NOTIFY_CEF_BROWSER			104
#define NOTIFCAM_CEF_BROWSER			201
#define SHOP_WARUNG1_CEF_BROWSER	105
#define ELECTRONIC_SHOP_BROWSER		106
#define PHONE_CEF_BROWSER			107
#define SETTINGHUD_BROWSER			108
#define ATMCEF_BROWSER				109
#define INV_CEF_BROWSER				110
#define TARGET_CEF_BROWSER			120
#define CS_CEF_BROWSER				130
#define PB_CEF_BROWSER				140
#define AUTH_CEF_BROWSER			150
#define GARAGE_CEF_BROWSER			160
#define CARDEALER_CEF_BROWSER			170
#define GAS_CEF_BROWSER				180
#define FUELBAR_CEF_BROWSER			181
#define TOLL_CEF_BROWSER			182
#define DOCS_CEF_BROWSER			190
#define DIALOG_CEF_BROWSER			195
#define ANNOUNCE_CEF_BROWSER			196
#define WARN_CEF_BROWSER				197
#define BANPOP_CEF_BROWSER			191
#define BANLOGIN_CEF_BROWSER			192
#define CLOTHES_CEF_BROWSER			183
#define MODSHOP_CEF_BROWSER			RADIAL_CEF_BROWSER
#define MODIF_CEF_BROWSER			MODSHOP_CEF_BROWSER

#define CEF_RESOURCE_NEWBIE			"ui_newbie"
#define CEF_URL_NEWBIE				"http://cef/ui_newbie/index.html"

#define NEWBIE_CEF_BROWSER			200

#define CEF_RESOURCE_CUSTOMCHAR		"custom-clothes"
#define CEF_URL_CUSTOMCHAR_CREATOR	"http://YOUR_SERVER_IP:7877/ui/custom-clothes/ui.html"
#define CEF_URL_CUSTOMCHAR_SHOP		"http://YOUR_SERVER_IP:7877/ui/custom-clothes/shop.html"
#define CEF_URL_CUSTOMCHAR_BARBER	"http://YOUR_SERVER_IP:7877/ui/custom-clothes/barber.html"
#define CEF_URL_CUSTOMCHAR_TATTOO	"http://YOUR_SERVER_IP:7877/ui/custom-clothes/tatto.html"
#define CEF_URL_CUSTOMCHAR_POLICE	"http://YOUR_SERVER_IP:7877/ui/custom-clothes/police.html"
#define CUSTOMCHAR_CEF_BROWSER		202

native CEF_AddResource(const resource[]);
native CEF_CreateBrowser(playerid, browserid, const url[], bool:focused, bool:controls_chat = true, Float:width = 0.0, Float:height = 0.0);
native CEF_DestroyBrowser(playerid, browserid);
native CEF_SetBrowserVisible(playerid, browserid, bool:visible);
native CEF_FocusBrowser(playerid, browserid, bool:focused);
native CEF_LoadUrl(playerid, browserid, const url[]);
native CEF_EmitEvent(playerid, browserid, const eventname[], ...);
native CEF_RegisterEvent(const eventname[], const callback[], ...);

enum E_CEF_AUDIO_MODE
{
    AUDIO_MODE_WORLD,
    AUDIO_MODE_UI
};
native CEF_SetBrowserAudioMode(playerid, browserid, E_CEF_AUDIO_MODE:mode);

enum E_HUD_COMPONENT
{
	HUD_COMPONENT_ALL,
	HUD_COMPONENT_AMMO,
	HUD_COMPONENT_ARMOUR,
	HUD_COMPONENT_BREATH,
	HUD_COMPONENT_CROSSHAIR,
	HUD_COMPONENT_HEALTH,
	HUD_COMPONENT_MONEY,
	HUD_COMPONENT_RADAR,
	HUD_COMPONENT_WANTED_STARS,
	HUD_COMPONENT_WEAPON
};

native CEF_ToggleHudComponent(playerid, E_HUD_COMPONENT:componentid, bool:toggle);

forward OnCefInitialize(playerid, bool:success, E_CEF_INIT_REASON:reason, const message[]);
forward OnCefBrowserCreated(playerid, browserid, status_code);
