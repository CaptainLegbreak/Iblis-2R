# 1409EEBF0

## Round 27 slot selection

- Ranked list: slot rank 1 (unique-target selection), table 0x000000014165FF88 section .rdata family Game/unknown.
- Slot index 28 VA 0x0X00000001409EEBF0 size 866.
- Nearest matched slot 29 VA 0X00000001409EDB00 size 877 gap 1.2702%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- If EQUAL, run the source audit before submission: same register set on entry, same byte/mask setup, same default values as the original.


## Round 27 result

- Name: `tt_face_load_strike_metrics` (FreeType 2.9.1 `src/sfnt/ttsbit.c`), table 0x14165FF88 matched slots 0-31 are FreeType TT_Face helpers; nearest matched 1409EDB00 is `tt_face_get_metrics` and 1409D57E0 is `FT_MulDiv`.
- Arguments: `FT_Error (TT_Face face, FT_ULong strike_index, FT_Size_Metrics* metrics)`.
- Target size: 866 bytes. Best: **EQUAL**, 866/866 bytes, 252/252 instructions. Match logged on real attempt 3 of the round (compile error, 900-byte DIFF, then EQUAL; scratch runs not counted as real attempts).
- Attempts: (1) compile error missing `root` member; (2) DIFF 900 vs 866 (register allocation, helper FT_MulDiv not visible); (3) EQUAL 866/866 after adding the verified noinline `FT_MulDiv` body and the canonical `FT_StreamRec*` declaration.
- Audit before submission: source initializes the same data and uses the same default values as the target. Entry register set is the target's `(rcx face, edx strike_index, r8 metrics)`; saved set is rsi/rdi/rbx/rbp/r14 with 8 unwind entries and the same frame layout. EBLC/CBLC byte setup uses strike[44]/[45] for x/y_ppem, signed strike[16]/[17]<<6 for ascender/descender, signed strike[24]/[25] for max_before_bl/min_after_bl (zero and sign heuristics identical), height = ascender - descender with zero-height fallback to y_ppem*64 and descender = ascender - height, max_advance = (signed strike[22] + unsigned strike[18] + signed strike[23])<<6. SBix setup reads the big-endian 32-bit offset, rejects offset+4 > ebdt_size with error 3, seeks ebdt_start+offset, enters 4 bytes, reads big-endian ppem and resolution (resolution discarded by FT_UNUSED), exits the frame (frees base only when stream->read and clears cursor/limit), then computes ascender/descender/height/max_advance through FT_MulDiv and x_scale/y_scale with the same 0x7fffffff default on zero units_per_EM. Error defaults match: 6 invalid argument, 3 invalid file format, 2 unknown format, 0x55 stream operation.
