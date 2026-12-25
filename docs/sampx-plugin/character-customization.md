# Panduan Lengkap Kustomisasi Karakter (`sampx`)

Sistem kustomisasi karakter pada `sampx` memungkinkan pemain mengubah **wajah, warna kulit, rambut, jenggot, alis, makeup, pakaian, sepatu, aksesoris, dan tato** secara dinamis di dalam game dengan sinkronisasi otomatis ke semua pemain lain yang berada dalam jangkauan stream.

Arsitektur hybrid yang didukung:
- **Server:** Komponen native `open.mp` (sampx.dll / `sampx.so`) atau legacy SA-MP + `Pawn.RakNet` (sampx.inc).
- **Client PC (Prioritas Utama):** `sampx.asi` (SA-MP 0.3.7-R1 & 0.3.DL-R1).
- **Client Android:** `libsampx.so` (AML 32-bit/64-bit) dan `libsampx_resamp.so` (ReSAMP 64-bit).
- **Vanilla Fallback:** Pemain tanpa plugin tetap melihat skin dasar (`7`, `9`, `271`, `272`) tanpa error atau spam chat.

---

## 1. Persiapan Aset (`sampx_assets/`)

Aset karakter terdiri dari **4 model dasar (.dff/.txd)** dan **folder tekstur (`clothes/`)** berformat `.png`, `.jpg`/`.jpeg`, atau `.webp`.

### Opsi A — Salin Langsung dari Referensi MTA
Jalankan skrip utilitas tools/sampx_prep_char_assets.py dari root repositori:

```powershell
python tools/sampx_prep_char_assets.py examples/mta-custom/core/assets sampx_assets
```

Struktur hasil di `sampx_assets/`:
```text
sampx_assets/
├── male.dff / male.txd                  # Carrier skin 7
├── female.dff / female.txd              # Carrier skin 9
├── male_police.dff / male_police.txd    # Carrier skin 271
├── female_police.dff / female_police.txd# Carrier skin 272
└── clothes/
    ├── 7/ (heads, torso, leg, feet, hair, beards, eyebrown, tshirts, pants, slipper, boot, ...)
    └── 9/ (torso, leg, feet, hair, makeup, tshirts, pants, boot, ear, ...)
```

### Opsi B — Konversi ke WebP + Resize `512x512` (Direkomendasikan untuk Produksi)
Korpus asli MTA berukuran ~151 MB (1.721 file, beberapa berukuran `2048x2048`). Client `sampx` otomatis me-resample tekstur ke Power-of-Two ≤ `512`, tetapi mengonversi aset ke `.webp` di server menghemat bandwidth unduhan pemain hingga 60–80%:

```powershell
pip install Pillow
python tools/sampx_prep_char_assets.py examples/mta-custom/core/assets sampx_assets --webp --max-size 512 --quality 82
```

Jika menggunakan WebP, definisikan `SXCHAR_EXT` sebelum `#include <sampx_char>`:
```pawn
#define SXCHAR_EXT ".webp"
#include <sampx_char>
```

> **Catatan Unduhan Lazy:** Tekstur pakaian/wajah/tato di `clothes/` **tidak** diunduh seluruhnya saat pemain join. Client hanya mengunduh tekstur yang sedang dipakai pemain yang *streamed-in*, lalu menyimpannya di `sampx_cache/`.

---

## 2. Konfigurasi Server (`open.mp`)

1. Letakkan `sampx.dll` (Windows) atau `sampx.so` (Linux) di folder `components/` server `open.mp`.
2. Pastikan `config.json` mengaktifkan HTTP asset server bawaan (atau arahkan `sampx.asset_url` ke CDN/web server eksternal):
   ```json
   "sampx": {
     "asset_url": "",
     "http": {
       "enabled": true,
       "port": 7777,
       "dir": "sampx_assets",
       "max_connections": 64,
       "max_per_ip": 4
     }
   }
   ```
3. Jika tidak memakai `sampx.asset_url` di `config.json`, panggil `SX_SetAssetURL("http://IP_SERVER:7777/");` pada `OnGameModeInit()` / `OnFilterScriptInit()`.

---

## 3. Contoh Filterscript & Asset Loader

Tersedia dua contoh siap pakai di `examples/`:
- **examples/sxchar_loader.pwn:** Filterscript minimal khusus mendaftarkan model dasar (`male`, `female`, `male_police`, `female_police`) dan konfigurasi tekstur karakter (`SXChar_RegisterAssets("1")`). Cocok digabung dengan gamemode Anda sendiri.
- **examples/sxchar.pwn:** Demo lengkap dengan menu dialog `/char` (ganti gender, warna kulit, wajah, rambut, baju, celana, sepatu, tato).

---

## 4. Panduan API Pawn (`sampx_char.inc`)

Include pawn/sampx_char.inc membungkus seluruh aturan slot material dan *anti-clipping* dari referensi MTA dengan batching otomatis.

### 4.1 Inisialisasi
```pawn
#include <open.mp>
#include <sampx>
#include <sampx_char>

public OnFilterScriptInit()
{
    SXChar_RegisterAssets("1"); // Daftarkan model dasar + ptcfg|1|clothes/
    return 1;
}

public SX_OnPlayerReady(playerid, client)
{
    if (client != SX_CLIENT_NONE) {
        SXChar_InitPlayer(playerid, SXCHAR_SKIN_MALE);
    }
    return 1;
}
```

### 4.2 Mengubah Tampilan Pemain
```pawn
// Ganti gender / carrier skin (7 = Male, 9 = Female, 271 = Male Police, 272 = Female Police)
SXChar_SetGender(playerid, SXCHAR_SKIN_FEMALE);

// Ganti warna kulit (1..5)
SXChar_SetSkinTone(playerid, 2);

// Ganti bagian spesifik: SXChar_SetPart(playerid, E_SXCHAR_PART:part, style, tex, color = 0xFFFFFFFF)
SXChar_SetPart(playerid, SXCHAR_PART_FACE, 1, 3);
SXChar_SetPart(playerid, SXCHAR_PART_HAIR, 2, 4, 0x332211FF); // dengan tint warna RRGGBBAA
SXChar_SetPart(playerid, SXCHAR_PART_SHIRT, 2, 5);
SXChar_SetPart(playerid, SXCHAR_PART_PANTS, 1, 2);
SXChar_SetPart(playerid, SXCHAR_PART_SHOES, 4, 1);
SXChar_SetPart(playerid, SXCHAR_PART_TATTOO_ARM_L, 1, 3);

// Lepas item (style = 0, tex = 0) -> otomatis memulihkan warna kulit/tato di bawahnya
SXChar_SetPart(playerid, SXCHAR_PART_SHIRT, 0, 0);
```

### 4.3 Mode Preview Toko (Hanya Terlihat oleh Pemain Lokal)
```pawn
// Preview baju tanpa mengirim paket ke pemain lain
SXChar_PreviewPart(playerid, "horizon_m_torso2", "7/tshirts/2/12.png");

// Jika batal membeli, kembalikan tampilan authoritative dari server
SXChar_CancelPreview(playerid);
```

---

## 5. Native Low-Level (`sampx.inc`) untuk Model Kustom Lain

Jika Anda menggunakan model `.dff` komposit buatan sendiri di luar paket MTA, gunakan langsung native generik di pawn/sampx.inc:

- `SX_SetPedTexConfig(version[], prefix[])`: Atur versi cache global & prefix URL relatif.
- `SX_BeginPlayerPedBatch(playerid)` ... `SX_SetPlayerPedTexture(...)` / `SX_ResetPlayerPedTexture(...)` ... `SX_CommitPlayerPedBatch(playerid, replaceAll)`: Menggabungkan banyak perubahan slot menjadi satu paket `#SX:` yang dikirim hanya ke pemain bersangkutan dan viewer yang *streamed-in*.
- `SX_SetPlayerPedTextureFor(forplayerid, targetid, material[], texture[], color)`: Mengirim override hanya untuk satu viewer (ideal untuk preview toko).
- `SX_SyncPlayerPedTextures(playerid, forplayerid = -1)`: Mengirim ulang snapshot authoritative.
- `SX_ClearPlayerPedTextures(playerid)` / `SX_HasPlayerPedTextures(playerid)`.

---

## 6. Pengaturan Khusus Android (`sampx.ini`)

Pada client Android (`libsampx.so` / `libsampx_resamp.so`), batas resolusi dan memori VRAM tekstur dapat disesuaikan di `sampx.ini`:
```ini
[ped_custom]
max_tex_size=512
vram_mb=48
```
Untuk perangkat RAM rendah, turunkan `max_tex_size=256` dan `vram_mb=32`.

---

## 7. Troubleshooting

- **Karakter terlihat polos/transparan sebagian:** Pastikan `male.dff`/`male.txd` (dan varian lainnya) sudah ada di `sampx_assets/` dan `SX_SetAssetURL` dapat diakses dari client. Cek `sampx.log` di folder game GTA SA untuk status unduhan atau error decode.
- **Perubahan aset gambar di server tidak muncul di client lama:** Naikkan argumen versi di `SXChar_RegisterAssets("2")` atau `SX_SetPedTexConfig("2", "clothes/")` agar client mengunduh ulang versi terbaru.
- **Kinerja / frame drop:** Client membatasi upload ke GPU maksimal 3 tekstur/frame (PC) dan 2 tekstur/frame (Android) serta melakukan decode di thread terpisah; mengonversi aset ke `.webp` `512x512` akan mempercepat unduhan pertama kali secara signifikan.
