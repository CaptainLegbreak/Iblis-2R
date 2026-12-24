
## 2r-cl07 (claude), 2026-12-22 11:17:21Z

# 0x14005A4C0

Static initializer for the "Log.DefaultLevel" setting: builds an empty default string and the name, clears the shared handle at 0x141DCE1C0, registers the name with flags 0x11 through 0x141299B40, frees both strings, and registers 0x14154C460 with atexit.

Only difference: the call at 0x14005A633 leaves r9 unset. 0x141299B40 takes a fourth argument that it never reads (r9 is written at 0x141320124 and 0x1413201D4 before any read), so LTCG dropped it; it is not in build/ltcg_dropped_args.json yet. Our build has to load something into r9 (5 bytes). Proposed entry: 0x141299B40 arg 3.
