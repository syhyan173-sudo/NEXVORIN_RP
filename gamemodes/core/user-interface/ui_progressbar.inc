
#include "core/cef/cef_api"

#define CEF_RESOURCE_PB         "ui_progressbar"
#define CEF_URL_PB              "http://cef/ui_progressbar/index.html"

new bool:PBReady[MAX_PLAYERS],
    bool:PBActive[MAX_PLAYERS],
    PBTitle[MAX_PLAYERS][32],
    PBIcon[MAX_PLAYERS][12],
    PBPercent[MAX_PLAYERS],
    PBLeft[MAX_PLAYERS],
    PBTotal[MAX_PLAYERS],
    PBSub[MAX_PLAYERS][32];

forward OnPBReady(playerid, browserid);
forward PBOnCefInitialize(playerid, success);
forward PBOnBrowserCreated(playerid);


PBFormatTitle(const src[], dst[], len)
{
    new i, c;
    for(i = 0; src[i] != EOS && i < len - 1; i++)
    {
        c = src[i];
        if(i > 0 && c >= 'A' && c <= 'Z') c += 32;
        dst[i] = c;
    }
    dst[i] = EOS;
    return 1;
}

PBPickIcon(const title[], icon[], len)
{
    if(strfind(title, "MAKAN") != -1) return format(icon, len, "food");
    if(strfind(title, "MINUM") != -1 || strfind(title, "MEMERAH") != -1) return format(icon, len, "drink");
    if(strfind(title, "HISAP") != -1 || strfind(title, "NYABU") != -1) return format(icon, len, "smoke");
    if(strfind(title, "KEVLAR") != -1) return format(icon, len, "shield");
    if(strfind(title, "MENYEMBUHKAN") != -1 || strfind(title, "TREATMENT") != -1 || strfind(title, "LUKA") != -1) return format(icon, len, "medic");
    if(strfind(title, "MEMBUKA") != -1 || strfind(title, "MEMBOBOL") != -1 || strfind(title, "PINTU") != -1) return format(icon, len, "lock");
    if(strfind(title, "PERBAIKI") != -1 || strfind(title, "BUMPER") != -1 || strfind(title, "BAN") != -1 || strfind(title, "MEMBONGKAR") != -1) return format(icon, len, "wrench");
    if(strfind(title, "KAIN") != -1 || strfind(title, "JAHIT") != -1) return format(icon, len, "needle");
    if(strfind(title, "KAYU") != -1 || strfind(title, "MEMOTONG") != -1) return format(icon, len, "axe");
    if(strfind(title, "BATU") != -1 || strfind(title, "TAMBANG") != -1 || strfind(title, "MENAMBANG") != -1 || strfind(title, "MELEBUR") != -1) return format(icon, len, "pickaxe");
    if(strfind(title, "IKAN") != -1 || strfind(title, "MENJALA") != -1 || strfind(title, "PANCING") != -1 || strfind(title, "PENYU") != -1 || strfind(title, "HIU") != -1) return format(icon, len, "fish");
    if(strfind(title, "MEMANEN") != -1 || strfind(title, "TANAM") != -1 || strfind(title, "PANEN") != -1 || strfind(title, "MEMULUNG") != -1) return format(icon, len, "sprout");
    if(strfind(title, "MASAK") != -1 || strfind(title, "MENGOLAH") != -1) return format(icon, len, "cook");
    if(strfind(title, "MUAT") != -1 || strfind(title, "ANGKUT") != -1 || strfind(title, "KARGO") != -1 || strfind(title, "KIRIM") != -1 || strfind(title, "KEMAS") != -1 || strfind(title, "BONGKAR") != -1 || strfind(title, "SAMPAI") != -1 || strfind(title, "PENUMPANG") != -1) return format(icon, len, "box");
    if(strfind(title, "MERAKIT") != -1 || strfind(title, "BUAT") != -1 || strfind(title, "MEMBUAT") != -1 || strfind(title, "PAPAN") != -1) return format(icon, len, "hammer");
    return format(icon, len, "gear");
}

PBPackText(const src[], dst[], ncells)
{
    new pos = 0, ch = 0, cell = 0, b = 0;
    for(cell = 0; cell < ncells; cell++)
    {
        dst[cell] = 0;
        for(b = 0; b < 4; b++)
        {
            ch = src[pos];
            if(!ch) break;
            dst[cell] |= (ch & 0xFF) << (8 * b);
            pos++;
        }
    }
    return 1;
}


PBOnCefInitialize(playerid, success)
{
    PBReady[playerid] = false;

    if(!success) return 1;

    CEF_CreateBrowser(playerid, PB_CEF_BROWSER, CEF_URL_PB, false, true);
    CEF_SetBrowserVisible(playerid, PB_CEF_BROWSER, false);
    return 1;
}

PBOnBrowserCreated(playerid)
{
    CEF_FocusBrowser(playerid, PB_CEF_BROWSER, false);

    if(PBActive[playerid] && PBReady[playerid])
    {
        CEF_SetBrowserVisible(playerid, PB_CEF_BROWSER, true);
        return 1;
    }

    CEF_SetBrowserVisible(playerid, PB_CEF_BROWSER, false);
    return 1;
}

CreateProgressBarUI()
{
    CEF_AddResource(CEF_RESOURCE_PB);
    CEF_RegisterEvent("pb:ready", "OnPBReady");
    return 1;
}

CreateProgressBarTD(playerid)
{
    PBActive[playerid] = false;
    PBTitle[playerid][0] = EOS;
    PBIcon[playerid][0] = EOS;
    PBPercent[playerid] = 0;
    PBLeft[playerid] = 0;
    PBTotal[playerid] = 0;
    PBSub[playerid][0] = EOS;
    return 1;
}

public OnPBReady(playerid, browserid)
{
    PBReady[playerid] = true;

    if(PBActive[playerid])
    {
        CEF_SetBrowserVisible(playerid, PB_CEF_BROWSER, true);
        PBSendState(playerid);
        CEF_EmitEvent(playerid, PB_CEF_BROWSER, "pb:show");
    }
    return 1;
}


PBSendState(playerid)
{
    if(!PBReady[playerid]) return 0;

    new title[8], icon[3], sub[8];
    PBPackText(PBTitle[playerid], title, 8);
    PBPackText(PBIcon[playerid], icon, 3);
    PBPackText(PBSub[playerid], sub, 8);

    CEF_EmitEvent(playerid, PB_CEF_BROWSER, "pb:state",
        1, title[0], 1, title[1], 1, title[2], 1, title[3],
        1, title[4], 1, title[5], 1, title[6], 1, title[7],
        1, icon[0], 1, icon[1], 1, icon[2],
        1, PBPercent[playerid], 1, PBLeft[playerid],
        1, sub[0], 1, sub[1], 1, sub[2], 1, sub[3],
        1, sub[4], 1, sub[5], 1, sub[6], 1, sub[7]);
    return 1;
}


ShowProgressBar(playerid)
{
    PBActive[playerid] = true;
    PBPercent[playerid] = 0;
    PBLeft[playerid] = 0;
    PBTotal[playerid] = 0;

    if(!PBReady[playerid]) return 0;

    CEF_SetBrowserVisible(playerid, PB_CEF_BROWSER, true);
    PBSendState(playerid);
    CEF_EmitEvent(playerid, PB_CEF_BROWSER, "pb:show");
    return 1;
}

HideProgressBar(playerid)
{
    PBActive[playerid] = false;

    if(!PBReady[playerid]) return 0;

    CEF_EmitEvent(playerid, PB_CEF_BROWSER, "pb:hide");
    return 1;
}

PB_SetLabel(playerid, const title[])
{
    PBFormatTitle(title, PBTitle[playerid], 32);
    PBSub[playerid][0] = EOS;
    PBPickIcon(title, PBIcon[playerid], 12);

    if(PBActive[playerid]) PBSendState(playerid);
    return 1;
}

stock PB_SetSub(playerid, const sub[])
{
    format(PBSub[playerid], 32, "%s", sub);
    if(PBActive[playerid]) PBSendState(playerid);
    return 1;
}

PB_SetProgress(playerid, Float:value, Float:total)
{
    if(total <= 0.0) return 0;
    PBTotal[playerid] = floatround(total);

    new pct = floatround(value * 100.0 / total);
    if(pct < 0) pct = 0;
    if(pct > 100) pct = 100;

    new left = floatround(total - value);
    if(left < 0) left = 0;

    PBPercent[playerid] = pct;
    PBLeft[playerid] = left;

    if(PBActive[playerid]) PBSendState(playerid);
    return 1;
}
