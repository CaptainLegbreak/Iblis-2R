# 0x140408200

Returns true when the unit's room (UNITS_GetRoom) is one of the rooms in the list at owner+0x2F0 ({rooms pointer at +0x00, count at +0x40}). Declare the begin pointer and count (initialized to null and 0) before the D2_ASSERT, so the `xor ebx,ebx` and count zero land ahead of the null test. Load `*pp` into a local before the call so it lives in rdi across UNITS_GetRoom (comparing `*pp` directly re-reads it after the call), and return true or false from inside the loop: a found flag with break adds a bool register and a movzx.
