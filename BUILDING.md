# Building from source

Back to [README.md](README.md).

Cross-compiled on macOS with clang-cl, lld-link and an xwin sysroot, against an installed CommonLibSSE-NG
(`alandtse/CommonLibSSE-NG`, branch `ng`) and its vcpkg dependencies. On Windows, MSVC and the same CMake commands work.

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=<winsdk>/toolchain/clang-cl-msvc.cmake \
  "-DCMAKE_PREFIX_PATH=<CommonLibSSE-NG>/build-install;<vcpkg>/installed/x64-windows-cross"
cmake --build build -j4
```

Output: `build/KSABReloadSkinFix.dll`.

Package: `python3 ../../tools/mod-release/release.py . github|nexus|package` (config `release.toml`; the GitHub archive
adds an MO2 `meta.ini`).

No input from another mod is needed: the plugin finds KSAB's items by their plugin name, `KSAB.esp`, at run time.
