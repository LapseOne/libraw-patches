# derived/0.39.0

Source files of the proprietary `lapseone_raw_gpu` library, version 0.39.0, that are Modifications of
[LibRaw](https://www.libraw.org) within the meaning of the CDDL-1.0. They are byte-identical to the files
that release was built from, on both Windows and macOS. `MANIFEST.json` lists their SHA-256.

| File | Derived from (LibRaw commit `a8f6488f`) | What changed |
|---|---|---|
| `exposure_curve.inc` | `src/postprocessing/postprocessing_utils.cpp`: LibRaw::exp_bef | only fills the table, which the caller provides, and leaves applying it to the caller; shift is not limited to [0.25, 8] here. |
| `phase_one_column.inc` | `src/decoders/load_mfbacks.cpp`: LibRaw::phase_one_fix_col_pixel_avg, LibRaw::phase_one_fix_pixel_grad | translated to a shader; returns the repaired value instead of storing it; samples are read through a macro. |
| `phase_one_offsets.inc` | `src/decoders/load_mfbacks.cpp`: the tables of LibRaw::phase_one_fix_col_pixel_avg and LibRaw::phase_one_fix_pixel_grad | flattened into int2 arrays, unused entries dropped. |

* Everything in `derived/` is licensed under the **CDDL-1.0 only** (`LICENSE.CDDL`). This differs from the
  patches in `patches/`, which are offered under LGPL-2.1 or CDDL-1.0.
* The other source files of the library are not part of this repository. They are proprietary to LapseOne or
  covered by their own third-party licenses.
* The files are fragments: they are included by other source files of the library, which supply the few macros
  named in each file header. They are not a stand-alone library.
* Upstream: https://github.com/LibRaw/LibRaw/tree/a8f6488f4403ea3bd8d7ec6b16e904b2e82b89b3

`0.39.0` is the version of the library, recorded in the file `rawgpu_sdk_MANIFEST.json` shipped with the application.
Directories of released versions are never changed or removed while that release is available.
