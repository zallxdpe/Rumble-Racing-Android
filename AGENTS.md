# Tugas: port Rumble Racing Android ke armeabi-v7a

## Tujuan
Menghasilkan APK debug `armeabi-v7a` dari https://github.com/Cholifbima/Rumble-Racing-Android
yang bisa boot, masuk menu, dan menyelesaikan satu balapan di perangkat v7a dengan Vulkan.

## Kondisi awal
- Repo resmi hanya mendukung ARM64. Dukungan v7a belum ada dan belum pernah diuji.
- `rr_neon_compat.h` (di folder kerja) hanya titik awal yang belum diuji compile.
- Lisensi kode: GPL-3.0. Data game bukan bagian dari lisensi itu.

## Aturan
1. Jangan mengunduh ISO/BIN game atau file game dari mana pun. Pakai hanya image disc
   yang disediakan pengguna (USA, SLUS-20174). Kalau belum ada dan dibutuhkan, minta.
2. Jangan commit data game, kode hasil terjemahan dari disc (kecuali memang sudah ada di repo),
   APK berisi data game, atau keystore.
3. Minta izin sebelum memakai sudo, menghapus file di luar folder kerja, atau push ke remote.
4. Kerja di branch `port/armeabi-v7a`. Satu commit per perbaikan.
5. Jangan merusak build arm64. Lindungi perubahan dengan `#if defined(__arm__)` atau
   `if(ANDROID_ABI STREQUAL "armeabi-v7a")`.
6. Jangan membungkam error dengan menghapus fungsi, stub kosong, atau mematikan fitur inti.
7. Laporkan apa adanya. "Berhasil compile" tidak sama dengan "jalan di perangkat".

## Fase 0: pelajari repo
- Baca README.md, docs/BUILDING.md, docs/HOW_IT_WORKS.md, CONTRIBUTING.md, NOTICE.md.
- Cari konfigurasi: `grep -rnE "abiFilters|compileSdk|ndkVersion|cmake|armv8|arm64" android engine tools`
- Cari kode khusus 64-bit:
  `grep -rnE "__int128|__aarch64__|float64x2|vaddvq|vqtbl|vzip[12]q|vdivq" engine android`
- Cari library prebuilt: `find . -name "*.so" -o -name "*.a"`
- Keluaran: ringkasan cara build, daftar risiko, dan apa yang dibutuhkan dari pengguna.

## Fase 1: siapkan alat
- Git, JDK 17 (atau versi yang diminta repo), Android SDK, NDK, CMake, Ninja, adb.
- Versi SDK/NDK/CMake mengikuti file build repo, jangan menebak.
- Cek perangkat: `adb shell getprop ro.product.cpu.abilist` dan
  `adb shell pm list features | grep vulkan`. Kalau tidak ada Vulkan, BERHENTI dan laporkan.

## Fase 2: patokan arm64
- Build sesuai docs/BUILDING.md, simpan log ke `build-arm64.log`.
- Jangan lanjut sebelum berhasil. Kalau gagal, laporkan penyebabnya.

## Fase 3: aktifkan v7a
- Set `abiFilters` ke `armeabi-v7a`, argumen CMake `-DANDROID_ARM_NEON=ON`.
- Untuk v7a saja: `-mfpu=neon-vfpv4`, `-include rr_neon_compat.h` (khusus file C/C++),
  dan link `atomic` bila perlu.
- neon-vfpv4 tidak jalan di CPU lama seperti Cortex-A9. Cek CPU perangkat dulu.

## Fase 4: perbaiki error compile
Ulangi: build, ambil error pertama, cari akar masalah, perbaiki, build lagi.
- `__int128`: ganti dengan struct 128-bit atau vektor NEON, jaga semantik carry dan sign.
- Intrinsic AArch64: tambahkan padanan di `rr_neon_compat.h` atau jalur `#else` skalar.
- Inline assembly AArch64: tulis padanan C++.
- Pointer/`size_t` 32-bit: periksa cast, shift >= 32, format printf, dan mmap besar.
- Library prebuilt: build ulang dari source untuk v7a.
- Kode VU native (NEON) adalah risiko terbesar. Uji hasilnya, jangan hanya sampai compile.

## Fase 5: pisahkan dari layanan asli
- Ganti `applicationId`.
- Matikan updater (`latest.json`), fitur online (`online.json`), dan laporan bug,
  supaya fork tidak memakai server pembuat asli.

## Fase 6: uji di perangkat
- `unzip -l <apk> | grep lib/` harus menunjukkan `lib/armeabi-v7a/`.
- `adb install -r <apk>`, lalu `adb logcat -c && adb logcat > run.log`.
- Uji berurutan: buka app, pilih image disc, film pembuka, menu, satu balapan, replay, save/load.
- Crash native: symbolize dengan `ndk-stack -sym <folder .so unstripped> -dump run.log`.
- Catat FPS dan RAM. Kalau lambat, profil dulu (simpleperf) sebelum mengoptimalkan.

## Kapan berhenti dan bertanya
- Butuh image disc, perangkat, atau keputusan pengguna.
- Error yang sama masih muncul setelah 3 percobaan berbeda.
- Perbaikan menuntut penulisan ulang renderer atau recompiler.

## Format laporan tiap fase
Yang dikerjakan, hasil (beserta potongan log), yang belum diuji, langkah berikutnya.

## Mode cloud (berlaku kalau agent jalan di server, tanpa PC atau perangkat)
Bagian ini mengalahkan bagian lain jika bertentangan.
- Pasang JDK, Android SDK, dan NDK sendiri di sandbox. Kalau domain diblokir, sebutkan domainnya
  supaya pengguna bisa mengubah network access.
- Lewati semua perintah `adb` dan seluruh Fase 6. Tidak ada perangkat.
- Buat workflow GitHub Actions yang membangun APK v7a di fork dan mengunggahnya sebagai artifact.
- Jangan minta atau meng-commit image disc ke GitHub. Kalau build ternyata butuh kode yang
  dibuat dari disc dan tidak ada di repo, BERHENTI dan laporkan.
- Tandai hasil akhir sebagai "berhasil compile, belum diuji di perangkat".
