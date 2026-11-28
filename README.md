# Quirewise Base

Foundation primitives absorbed from the restored v0.3 stack:

- runtime status/format/page-contract types
- DEFLATE/inflate/gzip/zlib/XZ/7z/LZMA and checksums
- MD5/RIPEMD-128/SHA-2/AES/Blowfish/TEA/PDG crypto helpers
- charset conversion tables

This package is intentionally dependency-free except for libc. It does **not**
link an external v0.3 install tree and has no objcopy/prefix step; every exported
symbol uses the `qwbase_*` namespace.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Public headers live under `include/quirewise/base/`. CMake package:
`Quirewise::Base`.

Provenance: MIT-licensed code absorbed from the historical v0.3 tree; the original
copyright and license are preserved in `LICENSE`.
