# Nexvorin Roleplay

Source gamemode open.mp (SA-MP) Nexvorin Roleplay, resource CEF, dan bot Discord UCP.

## Struktur

- `gamemodes/` — source Pawn gamemode (`main.pwn`, `core/`, `utils/`).
- `filterscripts/` — source filter script mapping.
- `scriptfiles/cef/` — source UI CEF (HTML, CSS, JavaScript, dan aset gambar).
- `qawno/include/` — include Pawn untuk kompilasi.
- `bot/nexvorin/` dan `bot/kuyland/` — bot Discord UCP; source `src/` keduanya identik.
- `compile.bat` — script kompilasi gamemode.

## Konfigurasi

File yang berisi rahasia atau data lokal tidak disertakan:

- `.env` bot: salin dari `.env.example`, lalu isi token Discord dan kredensial MySQL.
- `config.json`: salin dari `config.example.json`, lalu ganti `rcon.password`.
- `scriptfiles/yt_api_key.txt`: buat file ini bila fitur YouTube dipakai.
- Kredensial database di `gamemodes/utils/utils_defines.inc` masih berupa placeholder; isi dengan kredensial server kamu.
- `gamemodes/main.amx`, `filterscripts/mapping.amx`, dan `scriptfiles/cef/*.pak` adalah hasil build dan tidak disertakan. Binary compiler (`qawno/pawncc.exe`, `qawno/pawnc.dll`) juga tidak disertakan; pasang toolchain qawno/Pawn untuk kompilasi.

## Bot Discord

```bash
cd bot/nexvorin   # atau bot/kuyland
npm install
cp .env.example .env
npm test
npm start
```

Jangan commit `.env`, dump database, log, arsip, atau file biner hasil build.
