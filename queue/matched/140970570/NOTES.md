# 140970570

## Round 28 slot selection

- Ranked list rank 13, table 0x000000014165E1C0 section .rdata family Game/unknown.
- Slot index 1 VA 0x0000000140970570 size 499.
- Nearest matched slot 0 VA 0X0000000140968DB0 size 471 gap 5.6112%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py now forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 28 facts before coding

- Matched slots in table 0x14165E1C0: slot 0 140968DB0 cff_get_advances, slot 1 target, slot 2 140970450 cff_size_select, slot 3 140969740 cff_get_ps_name. Table is FreeType CFF size helpers.
- Nearest matched neighbour 140968DB0 is cff_get_advances; nearby matched 140970450 is cff_size_select and has the same scaling-loop style. Target 140970570 is FreeType cff_size_request(size, req): checks fixed sizes via sfnt->set_sbit_strike, selects metrics or requests metrics, then calls cff_size_select-style scaling over subfonts. Callees 1409651B0 FT_Select_Metrics, 1409652F0 FT_Request_Metrics, 140970020 cff_size_get_globals_funcs, 140962BD0 FT_MulDiv.

## Round 28 result

- Guessed name: FreeType 2.9.1 `cff_size_request` (`cffobjs.c`), signature `FT_Error (FT_Size size, FT_Size_Request req)`.
- Target: 499 bytes, 134 instructions. Best: **EQUAL**, 499/499 bytes, 134/134 instructions on real attempt 1. Scratch runs recorded nothing.
- Source derivation: copied the nearest-neighbour matched style (140970450 cff_size_select and 140968DB0 cff_get_advances) and the published FreeType 2.9.1 cff_size_request/cff_size_select bodies; cff_size_select is inlined in both fixed-size and normal paths as in the target. Helper FT_MulDiv 140962BD0 is 145 bytes equal.
- Audit before submission: same entry arguments `(rcx size, rdx req)`, same prologue/saved register set and unwind data; same `face_flags & 2` byte/mask test; same default strike value `0xFFFFFFFF`; same null-funcs early return 0 and same scaling/subfont loop; 499 bytes and FT_MulDiv 145 bytes compare equal.
- Files changed: work/140970570/NOTES.md, candidate.cpp, best.cpp, tries.json and match outputs only. No claim/submit/push/commit done (parent agent handles submission).
