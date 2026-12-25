#include <YSI_Coding/y_hooks>

#define MAX_INVOICES 5

enum e_invoicedata
{
    invoiceID,
    invoiceOwner,
    invoiceName[34],
    invoiceCost,
    invoiceIssuerDB,
    invoiceIssuerName[MAX_PLAYER_NAME + 1],
    invoiceFactID,
    invoiceWsID,

    //not save
    bool:invoiceExists
};
new InvoiceData[MAX_PLAYERS][MAX_INVOICES][e_invoicedata],
    ListedInvoices[MAX_PLAYERS][MAX_INVOICES],
    pTempIvcReason[MAX_PLAYERS][34];

enum
{
    INVOICE_PAY_NONE = 0,
    INVOICE_PAY_CASH,
    INVOICE_PAY_BANK
}

forward OnInvoiceAssigned(playerid, ivcid);
public OnInvoiceAssigned(playerid, ivcid)
{
    InvoiceData[playerid][ivcid][invoiceID] = cache_insert_id();
    ShowTDN(playerid, NOTIFICATION_WARNING, "Anda baru saja menerima ~b~tagihan/invoice ~l~baru, segera dibayar!");
    return 1;
}

forward LoadPlayerInvoices(playerid);
public LoadPlayerInvoices(playerid)
{
	if(!IsPlayerConnected(playerid)) return 1;
    if(cache_num_rows() > 0)
	{
        for(new i; i < cache_num_rows(); i++)
		{
            if(!InvoiceData[playerid][i][invoiceExists])
            {
                InvoiceData[playerid][i][invoiceExists] = true;
                cache_get_value_name_int(i, "ID", InvoiceData[playerid][i][invoiceID]);
                cache_get_value_name_int(i, "Owner", InvoiceData[playerid][i][invoiceOwner]);
                cache_get_value_name(i, "Name", InvoiceData[playerid][i][invoiceName]);
                cache_get_value_name_int(i, "Cost", InvoiceData[playerid][i][invoiceCost]);
                cache_get_value_name_int(i, "IssuerDB", InvoiceData[playerid][i][invoiceIssuerDB]);
                cache_get_value_name(i, "IssuerName", InvoiceData[playerid][i][invoiceIssuerName]);
                cache_get_value_name_int(i, "Faction", InvoiceData[playerid][i][invoiceFactID]);
                cache_get_value_name_int(i, "Workshop", InvoiceData[playerid][i][invoiceWsID]);
            }
        }
        printf("[Player Invoices] Jumlah total Invoices yang dimuat untuk %s [DBID: %d]: %d.", AccountData[playerid][pUCP], AccountData[playerid][pID], cache_num_rows());
    }
    return 1;
}

Dialog:InvoiceSetName(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
    }
    new targetid = NearestSingle[playerid];
    if(!IsPlayerConnected(targetid)) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    }
    if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Pemain tersebut tidak dekat dengan anda!");
    }
    if(isnull(inputtext)) return Dialog_Show(playerid, "InvoiceSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Error: Tidak dapat dikosongkan!\n\
    Mohon masukkan nama dari invoice ini:", "Input", "Batal");
    if(strlen(inputtext) < 3 || strlen(inputtext) > 34) return Dialog_Show(playerid, "InvoiceSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Error: Nama tagihan harus mengandung 3 - 34 karakter!\n\
    Mohon masukkan nama dari invoice ini:", "Input", "Batal");

    if(strfind(inputtext, "%", true) != -1 || strfind(inputtext, "#", true) != -1)  return Dialog_Show(playerid, "InvoiceSetName", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Error: Tidak dapat memasukkan simbol persen!\n\
    Mohon masukkan nama dari invoice ini:", "Input", "Batal");
    
    strcopy(pTempIvcReason[targetid], inputtext);
    Dialog_Show(playerid, "InvoiceSetCost", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Mohon masukkan nominal untuk tagihan ini:", "Input", "Batal");
    return 1;
}

Dialog:InvoiceSetCost(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
    }
    new targetid = NearestSingle[playerid];
    if(!IsPlayerConnected(targetid)) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut tidak terkoneksi ke server!");
    }
    if(!IsPlayerNearPlayer(playerid, targetid, 3.0)) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Pemain tersebut tidak dekat dengan anda!");
    }
    if(isnull(inputtext))
    {
        return Dialog_Show(playerid, "InvoiceSetCost", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
        "Error: Tidak dapat dikosongkan!\n\
        Mohon masukkan nominal biaya untuk tagihan ini:", "Input", "Batal");
    }

    if(!IsNumericEx(inputtext)) return Dialog_Show(playerid, "InvoiceSetCost", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Error: Masukkan hanya angka!\n\
    Mohon masukkan nominal biaya untuk tagihan ini:", "Input", "Batal");

    if(strval(inputtext) < 1) return Dialog_Show(playerid, "InvoiceSetCost", DIALOG_STYLE_INPUT, ""NEXVORIN"Nexvorin Roleplay "WHITE"- Invoice", 
    "Error: Invalid ammount, Tidak dapat kurang dari $1!\n\
    Mohon masukkan nominal biaya untuk tagihan ini:", "Input", "Batal");

    for(new ivcid; ivcid < MAX_INVOICES; ++ivcid)
    {
        if(!InvoiceData[targetid][ivcid][invoiceExists]) 
        {
            InvoiceData[targetid][ivcid][invoiceCost] = strval(inputtext);
            InvoiceData[targetid][ivcid][invoiceExists] = true;
            InvoiceData[targetid][ivcid][invoiceOwner] = AccountData[targetid][pID];
            strcopy(InvoiceData[targetid][ivcid][invoiceName], pTempIvcReason[targetid]);
            
            InvoiceData[targetid][ivcid][invoiceIssuerDB] = AccountData[playerid][pID];
            strcopy(InvoiceData[targetid][ivcid][invoiceIssuerName], AccountData[playerid][pName]);

            new wsid = GetEmployeWorkshopID(playerid);

            if(AccountData[playerid][pFaction] != FACTION_NONE)
            {
                InvoiceData[targetid][ivcid][invoiceFactID] = AccountData[playerid][pFaction];
                InvoiceData[targetid][ivcid][invoiceWsID] = -1;
            }
            else if(wsid != -1)
            {
                InvoiceData[targetid][ivcid][invoiceWsID] = wsid;
                InvoiceData[targetid][ivcid][invoiceFactID] = FACTION_NONE;
            }

            new invstr[250];
            mysql_format(g_SQL, invstr, sizeof(invstr), "INSERT INTO `invoices` SET `Owner`=%d, `Name`='%e', `Cost`=%d, `IssuerDB`=%d, `IssuerName`='%e', `Faction`=%d, `Workshop`=%d", InvoiceData[targetid][ivcid][invoiceOwner], InvoiceData[targetid][ivcid][invoiceName], InvoiceData[targetid][ivcid][invoiceCost], InvoiceData[targetid][ivcid][invoiceIssuerDB], InvoiceData[targetid][ivcid][invoiceIssuerName], InvoiceData[targetid][ivcid][invoiceFactID], InvoiceData[targetid][ivcid][invoiceWsID]);
            mysql_pquery(g_SQL, invstr, "OnInvoiceAssigned", "id", targetid, ivcid);

            ShowTDN(playerid, NOTIFICATION_SUCCESS, "Anda berhasil memberikan invoice kepada Pemain tersebut.");

            NearestSingle[playerid] = INVALID_PLAYER_ID;
            break;
        }

        if(ivcid == (MAX_INVOICES - 1))
        {
            NearestSingle[playerid] = INVALID_PLAYER_ID;
            ShowTDN(playerid, NOTIFICATION_ERROR, "Pemain tersebut memiliki 5 invoice belum terbayar!");
        }
    }
    StopLoopingAnim(playerid);
    RemovePlayerAttachedObject(playerid, 9);
    return 1;
}

Dialog:InvoicePay(playerid, response, listitem, inputtext[])
{
    if(!response) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_INFO, "Anda telah membatalkan pilihan!");
    }

    if(listitem < 0 || listitem > 4)
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda belum memilih invoice apapun!");
    }
    if(ListedInvoices[playerid][listitem] == -1) 
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Anda belum memilih invoice apapun!");
    }
    if(!InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceExists] && InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceOwner] != AccountData[playerid][pID])
    {
        StopLoopingAnim(playerid);
        RemovePlayerAttachedObject(playerid, 9);
        return ShowTDN(playerid, NOTIFICATION_WARNING, "Invoice tersebut tidak ada atau bukan milik anda!");
    }

    ListedItem[playerid] = listitem;

    
    AllGuiHide(playerid);

    ShowInvoiceTD(playerid);
    SelectTextDraw(playerid, X11_GRAY);

    PlayerTextDrawSetString(playerid, InvoiceTD[playerid][24], sprintf("%s", FormatMoney(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost])));
    PlayerTextDrawSetString(playerid, InvoiceTD[playerid][26], sprintf("%s", FormatMoney(InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceCost])));
    PlayerTextDrawSetString(playerid, InvoiceTD[playerid][23], InvoiceData[playerid][ListedInvoices[playerid][listitem]][invoiceName]);

    return 1;
}