# Quirewise Base

Foundation primitives absorbed from the restored v0.3 stack:

- runtime status/format/page-contract types
- DEFLATE/inflate/gzip/zlib/XZ/7z/LZMA, a bzip2 decoder (`quirewise/base/bzip2.h`)
  and checksums
- MD5/RIPEMD-128/SHA-2/AES/Blowfish/TEA/PDG crypto helpers
- charset conversion tables
- ITU-T T.4/T.6 fax codec (`quirewise/base/ccitt.h`): Group 4 decode with the
  complete 2D mode set, Group 4 horizontal-mode encoding, one-dimensional
  and two-dimensional Group 3 decode/encode
- minimal grayscale PNG encoder (`quirewise/base/png.h`) for image payloads
- PNG decoder (`quirewise/base/png_decode.h`: colour types 0/2/3/4/6,
  1-16 bit, Adam7 interlace) and baseline JPEG decoder
  (`quirewise/base/jpeg.h`) and JPEG 2000 (JP2) decoder
  (`quirewise/base/jp2.h`) used by the PDF reader for DCT/JPX images
  that must travel through the IR as self-describing bytes
- JBIG2 codec (`quirewise/base/jbig2.h`): MQ arithmetic coder, generic-region
  decoding (templates 0-3, custom AT, TPGDON) and template-0 encoding, MMR
  (T.6), single-page embedded/sequential segment framing, striped pages and
  arithmetic symbol-dictionary + text-region decoding (including imports and
  retained coding statistics)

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
