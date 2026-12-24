# 1409F6750

## Round 28 slot selection

- Ranked list rank 11, table 0x00000001416602E0 section .rdata family Game/unknown.
- Slot index 15 VA 0x00000001409F6750 size 881.
- Nearest matched slot 14 VA 0X00000001409F46D0 size 835 gap 5.2213%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py now forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 28 result

- Name: `cf2_decoder_parse_charstrings` from FreeType 2.9.1 `src/psaux/psft.c` (table 0x1416602E0 slot 15 is the `t1_decoder_funcs` parse_charstrings entry; nearest matched slot 14 is `t1_decoder_parse_metrics`).
- Arguments: `FT_Error (PS_Decoder* decoder, FT_Byte* charstring_base, FT_ULong charstring_len)`.
- Target size: 881 bytes. Best: DIFF 881/881 bytes, 216/216 instructions, only 6 bytes differ at +0x146.
- Diff: target schedule is `mov [rsp+0x70],r13; mov [rsp+0x4c],rdi`, ours is `mov [rsp+0x4c],rdi; mov [rsp+0x70],r13`; all later instructions match. This comes from instruction scheduling of `FT_ZERO(&transform)` versus the compiler-inserted save of r13 for `no_stem_darkening_driver`.
- Tried source orders, explicit field zeros, declaration order changes, and barriers; barrier variants changed other scheduling/size. Best source kept in candidate.cpp/best.cpp.

## Round 29 one-attempt retry

- Target remains 881/881 bytes and 216/216 instructions; only the 6-byte store order at +0x146 differs. Target: `mov [rsp+0x70],r13; mov [rsp+0x4c],rdi`; build: `mov [rsp+0x4c],rdi; mov [rsp+0x70],r13`.
- Checked the matched neighbour 1409F46D0 (`t1_decoder_parse_metrics`) and FreeType 2.9.1 source shape. `[rsp+0x4c]` is the 8-byte zero of transform.b/c; `[rsp+0x58]` is transform.tx/ty; `[rsp+0x70]` is the shrink-wrapped save of r13 used later by no_stem_darkening_driver.
- Scratch variants tried source/declaration orders, split builder/driver/internal declarations, explicit face pointer, const/volatile pointers, helper inlining, `FT_ZERO(&transform)` and aggregate init, and barriers. No variant preserved 881 bytes and the target order together; barriers and memset variants changed size.
- Kept the best 881-byte source in candidate.cpp/best.cpp. One real attempt recorded: DIFF 881/881 bytes, 216/216 instructions, 6-byte store-order difference remains. No EQUAL, no claim or submit.
