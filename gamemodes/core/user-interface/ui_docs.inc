
#include "core/cef/cef_api"

#if defined _UI_DOCS_INC
	#endinput
#endif
#define _UI_DOCS_INC

#define DOCS_HIDE_DELAY			300
#define DOC_CHUNK_CHARS			32
#define DOC_CHUNK_CELLS			8
#define DOC_MAX_CHUNKS			8
#define DOC_TEXT_MAX			260

enum
{
	DOC_KTA,
	DOC_BPJS,
	DOC_SKS,
	DOC_SKCK,
	DOC_SKWB,
	DOC_SP,
	DOC_KTP,
	DOC_LICENSE
};

enum
{
	DF_NAME,
	DF_PART1,
	DF_PART2,
	DF_ID,
	DF_NIK,
	DF_BIRTH,
	DF_GENDER,
	DF_ORIGIN,
	DF_HEIGHT,
	DF_WEIGHT,
	DF_EXPIRY,
	DF_ISSUE,
	DF_BODY,
	DF_OFFICER,
	DF_RANK,
	DF_ORG,
	DF_CLASS,
	DF_SKIN,
	DF_LIC_STAT0,
	DF_LIC_STAT1,
	DF_LIC_STAT2,
	DF_LIC_STAT3,
	DF_LIC_STAT4,
	DF_LIC_STAT5,
	DF_LIC_DATE0,
	DF_LIC_DATE1,
	DF_LIC_DATE2,
	DF_LIC_DATE3,
	DF_LIC_DATE4,
	DF_LIC_DATE5
};

new bool:DocsReady[MAX_PLAYERS],
	bool:DocsOpen[MAX_PLAYERS],
	DocsHideTimer[MAX_PLAYERS];

forward OnDocsReady(playerid, browserid);
forward OnDocsClose(playerid, browserid);
forward OnDocsHideFinished(playerid);

DocsKillHideTimer(playerid)
{
	if(DocsHideTimer[playerid])
	{
		KillTimer(DocsHideTimer[playerid]);
		DocsHideTimer[playerid] = 0;
	}
	return 1;
}

stock DocsEmitField(viewerid, field, const text[])
{
	new
		len = strlen(text),
		chunks = (len + DOC_CHUNK_CHARS - 1) / DOC_CHUNK_CHARS;

	if(chunks == 0) chunks = 1;
	if(chunks > DOC_MAX_CHUNKS) chunks = DOC_MAX_CHUNKS;

	for(new k = 0; k < chunks; k++)
	{
		new cells[DOC_CHUNK_CELLS];

		for(new c = 0; c < DOC_CHUNK_CELLS; c++)
		{
			new value = 0;
			for(new b = 0; b < 4; b++)
			{
				new idx = (k * DOC_CHUNK_CHARS) + (c * 4) + b;
				if(idx < len) value |= (text[idx] & 0xFF) << (b * 8);
			}
			cells[c] = value;
		}

		CEF_EmitEvent(viewerid, DOCS_CEF_BROWSER, "doc:text",
			1, field, 1, k,
			1, cells[0], 1, cells[1], 1, cells[2], 1, cells[3],
			1, cells[4], 1, cells[5], 1, cells[6], 1, cells[7]);
	}
	return chunks;
}

DocsFillLetter(ownerid, viewerid, const body[], const issuer[], const issuerRank[], const issueDate[], duration, bool:withGender)
{
	new tmp[DOC_TEXT_MAX];

	format(tmp, sizeof(tmp), "%s", GetPlayerRoleplayName(ownerid));
	DocsEmitField(viewerid, DF_NAME, tmp);

	format(tmp, sizeof(tmp), "%s", AccountData[ownerid][pBirthday]);
	DocsEmitField(viewerid, DF_BIRTH, tmp);

	if(withGender)
	{
		format(tmp, sizeof(tmp), "%s", (AccountData[ownerid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
		DocsEmitField(viewerid, DF_GENDER, tmp);
	}

	DocsEmitField(viewerid, DF_OFFICER, issuer);
	DocsEmitField(viewerid, DF_RANK, issuerRank);
	DocsEmitField(viewerid, DF_ISSUE, issueDate);
	DocsEmitField(viewerid, DF_BODY, body);

	format(tmp, sizeof(tmp), "%s", ReturnTimelapse(gettime(), duration, "Habis"));
	DocsEmitField(viewerid, DF_EXPIRY, tmp);
	return 1;
}

DocsFillDocument(playerid, targetid, doctype)
{
	new tmp[DOC_TEXT_MAX];

	switch(doctype)
	{
		case DOC_KTA:
		{
			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pName]);
			DocsEmitField(targetid, DF_NAME, tmp);

			format(tmp, sizeof(tmp), "%s", GetRankName(playerid));
			DocsEmitField(targetid, DF_RANK, tmp);

			format(tmp, sizeof(tmp), "%s", GetFactionName(playerid));
			DocsEmitField(targetid, DF_ORG, tmp);

			if(AccountData[playerid][pFaction] == FACTION_LSPD || AccountData[playerid][pFaction] == FACTION_LSFD)
			{
				format(tmp, sizeof(tmp), "%d", AccountData[playerid][pBadge]);
			}
			else
			{
				tmp[0] = 0;
			}
			DocsEmitField(targetid, DF_ID, tmp);

			format(tmp, sizeof(tmp), "%d", GetPlayerSkin(playerid));
			DocsEmitField(targetid, DF_SKIN, tmp);

			format(tmp, sizeof(tmp), "Adalah benar data di atas merupakan anggota %s", GetFactionName(playerid));
			DocsEmitField(targetid, DF_BODY, tmp);
		}
		case DOC_BPJS:
		{
			format(tmp, sizeof(tmp), "%d", AccountData[playerid][pID]);
			DocsEmitField(targetid, DF_ID, tmp);

			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pName]);
			DocsEmitField(targetid, DF_NAME, tmp);

			new kelas = DocumentInfo[playerid][BPJSClass];
			format(tmp, sizeof(tmp), "%s", (kelas == 1) ? ("I") : ((kelas == 2) ? ("II") : ((kelas == 3) ? ("III") : ("-"))));
			DocsEmitField(targetid, DF_CLASS, tmp);

			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pBirthday]);
			DocsEmitField(targetid, DF_BIRTH, tmp);

			format(tmp, sizeof(tmp), "%d", AccountData[playerid][pSSN]);
			DocsEmitField(targetid, DF_NIK, tmp);

			if(DocumentInfo[playerid][BPJSDur] == 0)
			{
				format(tmp, sizeof(tmp), "%s", "Tidak terbatas");
			}
			else
			{
				format(tmp, sizeof(tmp), "%s", ReturnTimelapse(gettime(), DocumentInfo[playerid][BPJSDur], "Habis"));
			}
			DocsEmitField(targetid, DF_EXPIRY, tmp);
		}
		case DOC_KTP:
		{
			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pName]);
			DocsEmitField(targetid, DF_NAME, tmp);

			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pBirthday]);
			DocsEmitField(targetid, DF_BIRTH, tmp);

			format(tmp, sizeof(tmp), "%s", (AccountData[playerid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
			DocsEmitField(targetid, DF_GENDER, tmp);

			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pOrigin]);
			DocsEmitField(targetid, DF_ORIGIN, tmp);

			format(tmp, sizeof(tmp), "%d cm", AccountData[playerid][pBodyHeight]);
			DocsEmitField(targetid, DF_HEIGHT, tmp);

			format(tmp, sizeof(tmp), "%d kg", AccountData[playerid][pBodyWeight]);
			DocsEmitField(targetid, DF_WEIGHT, tmp);

			format(tmp, sizeof(tmp), "%s", ReturnSimpleDate(AccountData[playerid][pKTPTime]));
			DocsEmitField(targetid, DF_EXPIRY, tmp);

			format(tmp, sizeof(tmp), "%d", AccountData[playerid][pSSN]);
			DocsEmitField(targetid, DF_NIK, tmp);
		}
		case DOC_LICENSE:
		{
			format(tmp, sizeof(tmp), "%s", GetPlayerPartName(playerid, 1));
			DocsEmitField(targetid, DF_PART1, tmp);

			format(tmp, sizeof(tmp), "%s", GetPlayerPartName(playerid, 2));
			DocsEmitField(targetid, DF_PART2, tmp);

			format(tmp, sizeof(tmp), "%s", AccountData[playerid][pBirthday]);
			DocsEmitField(targetid, DF_BIRTH, tmp);

			format(tmp, sizeof(tmp), "%s", (AccountData[playerid][pGender] == 1) ? ("Laki-Laki") : ("Perempuan"));
			DocsEmitField(targetid, DF_GENDER, tmp);

			new licTime[6];
			licTime[0] = AccountData[playerid][pGVL1LicTime];
			licTime[1] = AccountData[playerid][pGVL2LicTime];
			licTime[2] = AccountData[playerid][pMBLicTime];
			licTime[3] = AccountData[playerid][pBLicTime];
			licTime[4] = AccountData[playerid][pAir1LicTime];
			licTime[5] = AccountData[playerid][pAir2LicTime];

			for(new i = 0; i < 6; i++)
			{
				if(gettime() <= licTime[i])
				{
					DocsEmitField(targetid, DF_LIC_STAT0 + i, "YES");
					format(tmp, sizeof(tmp), "%s", ReturnSimpleDate(licTime[i]));
				}
				else
				{
					DocsEmitField(targetid, DF_LIC_STAT0 + i, "NO");
					tmp[0] = 0;
				}
				DocsEmitField(targetid, DF_LIC_DATE0 + i, tmp);
			}
		}
		case DOC_SKS:
		{
			DocsFillLetter(playerid, targetid, DocumentInfo[playerid][SKSText], DocumentInfo[playerid][SKSIssuer], DocumentInfo[playerid][SKSIssuerRank], DocumentInfo[playerid][SKSIssueDate], DocumentInfo[playerid][SKSDur], true);
		}
		case DOC_SKCK:
		{
			DocsFillLetter(playerid, targetid, DocumentInfo[playerid][SKCKText], DocumentInfo[playerid][SKCKIssuer], DocumentInfo[playerid][SKCKIssuerRank], DocumentInfo[playerid][SKCKIssueDate], DocumentInfo[playerid][SKCKDur], false);
		}
		case DOC_SKWB:
		{
			DocsFillLetter(playerid, targetid, DocumentInfo[playerid][SKWBText], DocumentInfo[playerid][SKWBIssuer], DocumentInfo[playerid][SKWBIssuerRank], DocumentInfo[playerid][SKWBIssueDate], DocumentInfo[playerid][SKWBDur], true);
		}
		case DOC_SP:
		{
			DocsFillLetter(playerid, targetid, DocumentInfo[playerid][SPText], DocumentInfo[playerid][SPIssuer], DocumentInfo[playerid][SPIssuerRank], DocumentInfo[playerid][SPIssueDate], DocumentInfo[playerid][SPDur], true);
		}
	}
	return 1;
}

ShowDocument(playerid, targetid, doctype)
{
	if(!IsPlayerConnected(playerid) || !IsPlayerConnected(targetid)) return 0;

	if(!DocsReady[targetid])
	{
		ShowTDN(targetid, NOTIFICATION_ERROR, "Dokumen belum bisa ditampilkan, pastikan client CEF Anda aktif!");
		return 0;
	}

	DocsKillHideTimer(targetid);
	HideHBETD(targetid);

	DocsOpen[targetid] = true;
	CEF_EmitEvent(targetid, DOCS_CEF_BROWSER, "doc:open", 1, doctype, 1, (playerid == targetid) ? 1 : 0);

	DocsFillDocument(playerid, targetid, doctype);

	CEF_SetBrowserVisible(targetid, DOCS_CEF_BROWSER, true);
	CEF_FocusBrowser(targetid, DOCS_CEF_BROWSER, true);
	CEF_EmitEvent(targetid, DOCS_CEF_BROWSER, "doc:show");
	return 1;
}

HideDocument(playerid)
{
	if(!DocsOpen[playerid]) return 1;

	DocsOpen[playerid] = false;
	CEF_EmitEvent(playerid, DOCS_CEF_BROWSER, "doc:hide");

	DocsKillHideTimer(playerid);
	DocsHideTimer[playerid] = SetTimerEx("OnDocsHideFinished", DOCS_HIDE_DELAY, false, "i", playerid);

	AllGuiShow(playerid);
	return 1;
}

public OnDocsHideFinished(playerid)
{
	DocsHideTimer[playerid] = 0;

	if(!IsPlayerConnected(playerid) || DocsOpen[playerid]) return 1;

	CEF_FocusBrowser(playerid, DOCS_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DOCS_CEF_BROWSER, false);
	return 1;
}

public OnDocsClose(playerid, browserid)
{
	#pragma unused browserid

	DocsOpen[playerid] = false;
	DocsKillHideTimer(playerid);

	CEF_FocusBrowser(playerid, DOCS_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DOCS_CEF_BROWSER, false);
	AllGuiShow(playerid);
	return 1;
}

public OnDocsReady(playerid, browserid)
{
	#pragma unused browserid

	DocsReady[playerid] = true;
	return 1;
}

CreateDocsUI()
{
	CEF_AddResource(CEF_RESOURCE_DOCS);

	CEF_RegisterEvent("doc:ready", "OnDocsReady");
	CEF_RegisterEvent("doc:close", "OnDocsClose");
	return 1;
}

DocsOnCefInitialize(playerid, success)
{
	DocsReady[playerid] = false;
	DocsOpen[playerid] = false;
	DocsKillHideTimer(playerid);

	if(!success) return 1;

	CEF_CreateBrowser(playerid, DOCS_CEF_BROWSER, CEF_URL_DOCS, false, true);
	CEF_SetBrowserVisible(playerid, DOCS_CEF_BROWSER, false);
	return 1;
}

DocsOnBrowserCreated(playerid)
{
	CEF_FocusBrowser(playerid, DOCS_CEF_BROWSER, false);
	CEF_SetBrowserVisible(playerid, DOCS_CEF_BROWSER, false);
	return 1;
}
