# libraw-patches

Modifications of [LibRaw](https://www.libraw.org), maintained by LapseOne.

* `patches/` - our changes to the LibRaw library itself, as patch files. The official source tree stays pristine; patches are applied at build time only. LGPL-2.1 or CDDL-1.0.
* `derived/` - source files of our own library that are derived from LibRaw. CDDL-1.0 only. See the README in each version directory.

The patches of the current version (below) and the files in `derived/` are byte-identical to the ones we build from. The patches in `patches/0.22.2/` are an earlier set, published with comments removed; the notes below say which of them we do not use.

## Current version: `patches/0.22.90.20261224/`

| Item | Value |
|---|---|
| Upstream repository | https://github.com/LibRaw/LibRaw |
| Upstream commit | `a8f6488f4403ea3bd8d7ec6b16e904b2e82b89b3` (2026-12-24, `master`, 0.23.0-Snapshot202611 line) |
| Reported version | `0.23.0-Snapshot202611-a8f6488f-p2d2a9f` |

`0.22.90.20261224` is only our directory name for this upstream commit; it is not an official LibRaw version number. The same patches are used for the Windows and macOS builds.

| Patch | Description | Files |
|---|---|---|
| `0001-ahd-cbrt-shared-table.patch` | Shared cbrt lookup table for AHD interpolation, pinning the table bits so MSVC and clang builds produce bit-identical output. | `src/demosaic/ahd_demosaic.cpp`, `src/demosaic/ahd_cbrt_shared.h` |
| `0002-pana6-tail-tolerance.patch` | Tail tolerance for pana6 files without a `data_size` tag (e.g. DC-GH5M2) so trailing appendages do not break the size check. | `src/utils/open.cpp` |
| `0003-kodak-dc120-model-prefix.patch` | Truncate the Kodak DC120 model string so lookup keys match. | `src/metadata/identify.cpp` |
| `0004-nikon-e5700-wb.patch` | Nikon E5000/E5700 (makernote length 1280): set `cam_mul` to 0 instead of 1. | `src/metadata/nikon.cpp` |
| `0005-thread-safe-function-statics.patch` | Replace two mutable function-local statics with thread-safe equivalents. | `src/decoders/decoders_dcraw.cpp`, `src/demosaic/misc_demosaic.cpp` |
| `0006-phaseone-gpu-hooks.patch` | Phase One: optional callbacks that hand curve, flat-field and defect corrections to the caller; behaviour is unchanged when no callback is set. Also marks the version string and the ABI number of this modified build. | `libraw/libraw.h`, `libraw/libraw_version.h`, `src/decoders/load_mfbacks.cpp`, `src/utils/phaseone_processing.cpp` |
| `0007-nikon-he-switch.patch` | Compile-time switch `LIBRAW_NO_NIKON_HE` that leaves the Nikon HE/HE* decoder out, `LibRaw::has_nikon_he()` to query it, and an optional caller-supplied parallel runner. The decoding code itself is unchanged. | `libraw/libraw.h`, `src/decoders/nikonhe.cpp` |

### How to apply

```sh
git clone https://github.com/LibRaw/LibRaw.git
cd LibRaw
git checkout a8f6488f4403ea3bd8d7ec6b16e904b2e82b89b3
for p in ../libraw-patches/patches/0.22.90.20261224/*.patch; do
  git apply "$p"
done
```

Apply in numeric order. `patch -p1 < "$p"` works as well. The upstream repository has no generated `configure`; run `autoreconf --install` first if you build with autotools.

## Previous version: `patches/0.22.2/`

| Item | Value |
|---|---|
| LibRaw version | 0.22.2 |
| Official source | https://www.libraw.org/data/LibRaw-0.22.2.tar.gz |
| SHA-256 | `DE86B035655ACCFF8D4010F1A221FDF50D353CB7B1422BA26F14A0DB92612CFA` |

| Patch | Description | Files |
|---|---|---|
| `0001-pana8-c8-multisegment.patch` | Panasonic C8 multi-segment decode support (widen stripe arrays 5→8, add `stripe_total`, `row_base` in `pana8_decode_strip`) plus debug-output cleanup. | `libraw/libraw.h`, `libraw/libraw_internal.h`, `src/decoders/pana8.cpp`, `src/metadata/tiff.cpp` |
| `0002-sigma-x3f-color-fix.patch` | **Not part of our builds**, kept here for reference only. Sigma X3F color rendering fix for SD9/SD10/SD14/DP1/DP1S: corrected per-model color matrices and levels, a per-model decoding-domain transform, and neutral `cam_mul` (the stock greybox auto-WB fallback applies a second white-balance pass on already-balanced Foveon data). All other models are bit-identical to stock. | `src/tables/colordata.cpp`, `src/utils/open.cpp`, `src/x3f/x3f_parse_process.cpp` |
| `0003-colordata-xe5.patch` | Add the Fujifilm X-E5 colordata entry (X-Trans 5 HR; same color matrix as X100VI/X-T5) missing from 0.22.2. | `src/tables/colordata.cpp` |
| `0004-pana6-tail-tolerance.patch` | Tail tolerance for pana6 files without a `data_size` tag (e.g. DC-GH5M2) so trailing appendages do not break the size check. | `src/utils/open.cpp` |
| `0005-kodak-dc120-model.patch` | Truncate the Kodak DC120 model string so lookup keys match. | `src/metadata/identify.cpp` |
| `0006-ahd-cbrt-shared-table.patch` | Shared cbrt lookup table for AHD interpolation, pinning the table bits so MSVC and clang builds produce bit-identical output. | `src/demosaic/ahd_demosaic.cpp`, `src/demosaic/ahd_cbrt_shared.h` |
| `0007-nikon-e5700-wb.patch` | Nikon E5000/E5700 (makernote length 1280): set `cam_mul` to 0 instead of 1. | `src/metadata/nikon.cpp` |
| `0008-thread-safe-statics.patch` | Replace three mutable function-local statics with thread-safe equivalents. | `src/decoders/decoders_dcraw.cpp`, `src/demosaic/misc_demosaic.cpp`, `src/metadata/normalize_model.cpp` |

```sh
curl -LO https://www.libraw.org/data/LibRaw-0.22.2.tar.gz
tar xzf LibRaw-0.22.2.tar.gz
cd LibRaw-0.22.2
for p in ../libraw-patches/patches/0.22.2/*.patch; do
  patch -p1 < "$p"
done
```

Patches apply in numeric order onto a fresh copy of the official tarball.

Not carried over to the current version: Panasonic C8 multi-segment support, the Fujifilm X-E5 color entry and one of the three thread-safety changes are now in upstream LibRaw; the Sigma X3F patch is not part of our builds.

## License

LibRaw is dual-licensed under **LGPL-2.1** or **CDDL-1.0** (at your option). In accordance with LibRaw's license statement, the patches in `patches/` are also offered under both licenses: **LGPL-2.1 and CDDL-1.0**. The files in `derived/` are offered under the **CDDL-1.0 only**. The full texts are in [`LICENSE.LGPL`](LICENSE.LGPL) and [`LICENSE.CDDL`](LICENSE.CDDL), copied unchanged from LibRaw; its copyright notice is in `COPYRIGHT` in the upstream source tree.

When distributing binaries built with these patches, provide a link to this repository and to the official upstream source of the matching version (above) so that recipients can obtain the corresponding source of the modified library.

## Status

- Not merged upstream.
- Patches are applied at build time only; the official LibRaw source tree is never modified in place.
