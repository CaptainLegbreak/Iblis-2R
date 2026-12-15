
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:34:32

# 0x14159B3D0

Runtime library code: UCRT locale.cpp __acrt_add_locale_ref (refcount at +0x10, lconv and ctype1 refcounts, 6 lc_category entries {locale, wlocale, refcount, wrefcount} at +0x20 compared to __acrt_wide_c_locale_string, tail call to __acrt_locale_add_lc_time_reference with +0x120). candidate.cpp is the UCRT source shape; under the game's /O2 the 6-entry loop is unrolled to 341 bytes, while the UCRT was built by Microsoft with other flags and keeps the counted loop. Should be marked library (grey) rather than claimed.
