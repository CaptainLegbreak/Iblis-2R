# 140973F80

## Round 29 slot selection

- Ranked list rank 18, table 0x000000014165FF88 section .rdata family Game/unknown.
- Slot index 2 VA 0x0000000140973F80 size 2292.
- Nearest matched slot 3 VA 0X0000000140974880 size 2575 gap 12.3473%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 29 facts before coding

- Table 0x14165FF88 matched slots: 0 140991060, 1 140979B90, 3 140974880 sfnt_load_face, 4 140975290 sfnt_done_face, 5 140972EE0, 6 14097A210 (tt_face_load_any), 7 14097A2C0, 8 14097AE70 (tt_face_load_hhea), 9 14097A9F0 (tt_face_load_cmap), etc. The table is the FreeType SFNT service/helper cluster; slot 2 target 140973F80 is FreeType 2.9.1 `sfnt_init_face(FT_Stream stream, TT_Face face, FT_Int face_instance_index, FT_Int num_params, FT_Parameter* params)`.
- Style copied from nearest matched neighbour 140974880 sfnt_load_face (FreeType published source with cut-down records) and the matched FreeType helpers 140979B90/140981E10/140995B10 (inlined FT_Stream_Seek/Pos/Skip/ReadUShort/ReadULong, FT_Get_Module, ft_module_get_service, ft_mem_alloc/free).
- Source uses `FT_UNUSED(arg) ((arg)=(arg))` so num_params and params homing stores match the target prologue. Direct callees: 1409660C0 (FT_Get_Module for sfnt), 140966A60 (FT_Stream_ReadAt with verified prototype), 140973C70 open (sfnt_open_font); load_font_dir via sfnt+0xb0.
- Real attempts: scratch experiment only before the first real call; run_match.py --scratch recorded nothing.

## Round 29 result

- Guessed name: FreeType 2.9.1 `sfnt_init_face`.
- Target: 2292 bytes, 626 instructions, 4 unwind entries.
- Best: **EQUAL**, 2292/2292 bytes, 626/626 instructions, 4 unwind entries on the single real attempt.
- Source audit before submission: entry registers match (rcx stream, rdx face, r8d face_instance_index, r9d num_params, stack params); prologue homes r9d/r8d/rdx and saves rbp/rsi/rdi/r12/r13/r15; same 8 unwind entries? (tool reports 4 unwind entries). No missing defaults: sfnt absent returns 0xb; face_index negative decrement and out-of-range returns 6 or resets 0; GX fvar invalid/absent zeroes version/offset/axes/instance fields, checks 0x00010000/20/1..0x3ffe/instance sizes/0x7eff/bounds, sets variation_support bit 1, zeroed allocation of num_axes*4, default values offset array_start+8 stepping axis_size, instance values stepped by instance_size, memcmp default instance, synthesize increment, free both blocks; glyf/CFF2/CFF precedence; style_flags = num_instances<<16; num_faces=ttc count, face_index=given. All strings and error defaults match; bytes equal.
- Files changed: work/140973F80/NOTES.md, candidate.cpp, best.cpp, tries.json, last_compare.json. No claim/submit/push/commit done (parent handles).
