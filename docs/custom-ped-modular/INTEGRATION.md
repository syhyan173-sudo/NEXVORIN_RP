# Custom Ped Modular: Panduan Integrasi

PR ini menambahkan modul **custom ped modular** (karakter kustom, pakaian, barber, tato, dan
toko pakaian berbasis CEF) sebagai file mandiri. **PR ini belum mengubah alur game apa pun**:
file gamemode bersama (`main.pwn`, login, spawn, dialog, toko) belum disentuh. Fitur baru aktif
setelah titik integrasi di bawah dipasang.

## Isi PR

| Path | Fungsi |
|---|---|
| `gamemodes/core/custom_char/` | Modul inti custom char (`custom_char.inc`, `_cef`, `_cmds`, `_police`) |
| `scriptfiles/cef/custom-clothes/` | UI CEF custom char (creator, shop, barber, tattoo, police) |
| `qawno/include/sampx.inc`, `sampx_char.inc` | Wrapper PAWN untuk plugin sampx |
| `tools/asset-server/` | Server aset Node.js (tanpa dependensi), melayani `models/` dan UI custom-clothes |
| `database/migrations/custompedmodular.sql` | Migrasi tabel baru (`CREATE TABLE IF NOT EXISTS`, tanpa data) |
| `docs/sampx-plugin/` | Dokumentasi sampx |

## Yang TIDAK ada di PR ini (harus disiapkan terpisah)

- **`models/`** (aset model, ±174 MB): diunduh dari GitHub Release
  `<LINK RELEASE: diisi pemilik repo>`, lalu diekstrak ke `models/` di root repo.
- **Binary plugin sampx server:** `linux/components/sampx.so` (Linux) atau
  `components/sampx.dll` (Windows), dari Release yang sama. Taruh di folder components
  open.mp server.
- **Plugin klien sampx (`.asi`):** wajib dipasang di sisi pemain agar model custom tampil.
  Tanpa plugin ini pemain memakai model stock, dan gamemode tetap berjalan.
- **Konfigurasi server:** tambahkan blok di bawah ke `config.json` lokal (jangan di-commit).

## 1. Migrasi database

Jalankan sekali di database server:

```sql
SOURCE database/migrations/custompedmodular.sql;
```

Aman dijalankan ulang (idempotent). Tabel yang dibuat: `player_custom_char` dan
`player_custom_char_parts`.

## 2. Konfigurasi server

Tambahkan ke `config.json` (blok `sampx`) dan sesuaikan `YOUR_SERVER_IP`:

```json
"sampx": {
    "asset_url": "http://YOUR_SERVER_IP:7877/",
    "http": {
        "enabled": false,
        "port": 7777,
        "dir": "models",
        "max_connections": 64,
        "max_per_ip": 4
    }
}
```

Pada `gamemodes/core/custom_char/custom_char.inc` juga ada macro `CUSTOMCHAR_ASSET_URL`
(default `http://YOUR_SERVER_IP:7877/`). Ganti dengan IP/domain server Anda, atau definisikan
sebelum include.

## 3. Jalankan asset server

```bash
cd tools/asset-server
node server.js
```

Default: port `7877`, membaca `../../models` dan `../../scriptfiles/cef`. Bisa diubah lewat
variabel `SAMPX_ASSET_PORT`, `SAMPX_MODELS_DIR`, dan `SAMPX_CEF_UI_DIR`. Cek kesehatan:
`http://YOUR_SERVER_IP:7877/health`.

## 4. Titik integrasi di gamemode (wajib, belum dipasang di PR ini)

Referensi berikut berasal dari implementasi asal. Nama fungsi dan urutan bisa berbeda di basis
kode Anda, jadi sesuaikan dengan alur masing-masing.

| Lokasi | Panggilan | Fungsi |
|---|---|---|
| Include sampx | `#include <sampx>`, `#include <sampx_char>` | Native sampx |
| Include modul | `#include "core/custom_char/custom_char"` | Dimuat sekali lewat file gabungan gamemode |
| `OnGameModeInit` | `CustomChar_Init()`, `CustomChar_CreateTables()` | Inisialisasi dan pembuatan tabel |
| `OnPlayerDisconnect` (sudah login) | `CustomChar_RestoreForDisconnect(playerid)` | Simpan state saat disconnect |
| `OnPlayerSpawn` (registrasi) | `if(CustomChar_HandleRegSpawn(playerid)) return 1;` | Spawn studio registrasi |
| `OnPlayerSpawn` (normal, setelah `SetPlayerSpawn`) | `CustomChar_OnPlayerSpawn(playerid)` | Terapkan penampilan karakter |
| Load data karakter saat login | `CustomChar_LoadPlayer(playerid)` | Muat data custom char |
| Dialog jenis kelamin registrasi | `return CustomChar_OpenForRegistration(playerid);` | Buka studio karakter |
| Anticheat fake login | `!CustomChar_IsRegStudio(playerid)` | Pengecualian saat di studio |
| `cef_api` | `#define CEF_*CUSTOMCHAR*`, `CUSTOMCHAR_CEF_BROWSER 202` | ID browser CEF (pastikan 202 tidak bentrok) |
| Toko pakaian (`ui_clothesshop`) | `CustomChar_CanOpenShop`, `CustomChar_IsShopOpen`, `CustomChar_OpenShopInPlace`, `CustomChar_CloseShopInPlace` | Arahkan toko ke studio custom char |
| Toko dinamis barber/tattoo | `CustomChar_OpenBarberInPlace`, `CustomChar_OpenTattooInPlace`, `CustomChar_IsShopOpen` | Buka barber dan tattoo di interior toko |
| Preload animasi (opsional) | `PreloadAnimLib(playerid, "CLOTHES")` | Animasi ganti baju |

Catatan: `CEF_AddResource("custom-clothes")` **tidak** dipakai. UI custom-clothes dilayani oleh
`tools/asset-server` (lihat `cef_api.inc` di sumber).

## 5. Tes manual setelah integrasi

1. Jalankan migrasi, lalu jalankan server dengan plugin sampx server dan asset server aktif.
2. Login dengan akun baru. Alur registrasi harus membuka studio custom char.
3. Simpan karakter, disconnect, lalu login lagi. Penampilan harus kembali.
4. Buka toko pakaian dan barber. Jika UI custom-clothes tidak tampil, cek `http://YOUR_SERVER_IP:7877/health`
   dan pastikan plugin klien sampx terpasang.

## Catatan

- Dokumentasi di `docs/sampx-plugin/` merujuk ke beberapa berkas di luar repo ini (mis.
  `tools/sampx_prep_char_assets.py` dan contoh filterscript). Berkas tersebut tidak ikut PR.
- Modul ini belum divalidasi kompilasi di repo ini karena belum di-include di build mana pun.
