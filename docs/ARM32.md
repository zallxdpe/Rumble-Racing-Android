# 32-bit ARM (armeabi-v7a) status

Experimental source work on the `arm32-port` branch. There is **no arm32 APK** yet; this
branch only makes the shared runtime sources compile for ARMv7 NEON where they used to
require AArch64. See upstream issue #1 for the request.

## What this branch changes

- `android/shim/sse2neon.h`: the minimal SSE-to-NEON shim now also builds on ARMv7. Adds a
  `__m128d` fallback type, 64-bit lane zip/unpack helpers without AArch64-only `vzip*q`,
  byte table shuffle via `vtbl2_u8`, scalar `_mm_div_ps` / `_mm_sqrt_ps` (ARMv7 NEON has no
  vector divide or square root), and `_mm_movemask_ps` via `vpadd_u32`. The AArch64 paths keep
  their original instructions.
- `android/shim/android_native_app_glue.h`: bundled declarations from the NDK r28c glue
  header (Apache-2.0, struct layout and prototypes unchanged) instead of an include of
  `D:/AndroidSDK/.../android_native_app_glue.h`. The matching `android_native_app_glue.c` is
  already compiled by raylib's Android build.
- `engine/ps2xRuntime/src/lib/android_profiler.inl`: read `arm_pc` / `arm_lr` from the ARM32
  `sigcontext` (AArch64 uses `pc` / `regs[30]`).

## What was verified

On Linux with Android NDK r28c, CMake configured with `ANDROID_ABI=armeabi-v7a`,
`ANDROID_PLATFORM=android-26`, `ANDROID_STL=c++_static`, `RelWithDebInfo` (`-O2 -g0`),
`PS2X_ENABLE_DILIGENT_GS=OFF`, `PS2X_ENABLE_DEBUG_UI=OFF`, `PS2X_ENABLE_FFMPEG=OFF`.
Every `ps2_runtime` source (including `rumble_vu_native.cpp`, `ps2_runtime.cpp` and the
raylib Android backend/glue) compiled for ARMv7 and `libps2_runtime.a` was produced. The
final shared link stopped only on the missing Diligent GS symbols (`RunGSReplay`,
`hw_share::*`), which is expected because the GS backend was switched off.

Not verified: Diligent GS on ARMv7, FFmpeg for ARMv7, runtime behaviour on a real 32-bit
device, and AArch64 regression builds (the AArch64 branches of the shim are unchanged).

## Still needed for a playable arm32 APK

1. The translated game code and generated VU/dictionary files are not in this repository.
   They are generated locally from a USA disc (SLUS-20174); see `docs/BUILDING.md`.
2. `PS2X_ENABLE_DILIGENT_GS=ON` needs the DiligentCore submodules and its Vulkan backend
   built for armeabi-v7a, plus ARMv7 FFmpeg (`avcodec`, `avutil`, `swscale`).
3. Packaging is still arm64-only: `android/configure.ps1` uses `-mtune=cortex-a78`,
   `android/apk.ps1` copies from `lib/arm64-v8a`, and Windows scripts hardcode `D:\` SDK paths.
4. Performance: the AArch64 NEON fast paths in `rumble_vu_native.cpp`, `gs_hw_backend.inl`
   and the generated `rumble_vu*_gen.inl` are guarded by `__aarch64__`. On arm32 the game
   falls back to scalar/interpreter paths, so expect it to be much slower on a Snapdragon 450.
