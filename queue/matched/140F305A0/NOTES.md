# 140F305A0

## Round 27 slot selection

- Ranked list: slot rank 2 (unique-target selection), table 0x00000001417AE5A0 section .rdata family Game/unknown.
- Slot index 174 VA 0x0X0000000140F305A0 size 426.
- Nearest matched slot 170 VA 0X0000000140F30050 size 432 gap 1.4085%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- If EQUAL, run the source audit before submission: same register set on entry, same byte/mask setup, same default values as the original.

## Round 27 pre-build facts

- Table 0x1417AE5A0 matched slots around target: slot 170 is 140F30050 (nearest matched neighbour, same helper cluster), slots 178-183 and 198-203 are matched helpers 1406484E0, 140F35F20, 140F2F490, 140F32220, 140F322C0, 140F32260; all names.csv entries are placeholders, so the name is `sub_0000000140F305A0`. The cluster defines unnamed math/stream helpers with 4-argument Strided/Index/Lists style.
- Target args follow the neighbour style plus one extra table arg: rcx = config with byte fields +8,+9,+0xa selecting a 16-byte entry in g_1416CEFE0; rdx = Strided output of 8-byte pairs (pData +0, stride +0xc); r8 = Strided Index array (pData +0, count +8, stride +0xc); r9 = Lists (pData +0, stride +0xc) with List pointer at +0 and value stride at +0xc; 5th stack arg = table with pRows +0 and nCount +8 (rows are four 8-byte pairs, stride 32 bytes).
- Loop: pIndex advances by index stride; pOut advances by 4*out stride; for each index, list pointer = lists->pData + nList*lists->nStride; float = list->pData + nItem*list->nStride; row index = clamp((int)fabsf(float), rows->nCount - 1); entry = entry[config bytes] holds four pair indices; row pointer = rows->pData + rowIndex*4; writes 4 pairs at pOut + k*outStride for k=0..3 from row[entry[k]].
- Style copied from queue/matched/140F30050/candidate.cpp: template Strided<T>, Index of two unsigned shorts, Lists with inline Get, and explicit global address markers.

## Round 27 build result

- Guessed name: `sub_0000000140F305A0` (table 0x1417AE5A0 matched slots are unnamed placeholders; nearest matched neighbour 140F30050 is the Strided/Index/Lists stream helper cluster).
- Target: 426 bytes, 108 instructions.
- Best source: 426 bytes, 108 instructions; DIFF with only 5 bytes (XMM register allocation in the finite-abs sequence). Top integer registers, all helper code, clamp, and all four output pair loads/stores match the target byte-for-byte.
- Remaining diff: target uses `xmm1` for tInf, `xmm0` for x, `xmm2` for the copy of x; this compiler build puts tInf in `xmm2`, x in `xmm0`, copy in `xmm1`: lines 56, 61, 62, 63, 64 of the disassembly (5 bytes). All source forms tried (set_ss/load_ss, declaration order, separate/nested mask, inline helpers, operand swaps, plain vs intrinsic pair writes) reproduce one of those two colorings; none produces the target xmm1/xmm2 choice.
- NOTE on attempt log: the wrapper C:/Users/Capta/AppData/Local/Temp/run_match.py drops extra arguments after the VA (`sys.argv=['match.py', sys.argv[1]]`), so calls passing `--scratch`/`--src` were logged as real attempts. work/140F305A0/tries.json has 13 DIFF entries from this session, not 5; later comparisons were done with direct match.py --scratch via run_match_full.py and are not logged. No EQUAL and no submission.

## Round 28 one-attempt retry

- Pairing source: helper `FiniteAbs2(__m128 tInf, __m128 x)` with parameters in the order `(tInf, x)` and call `FiniteAbs2(tInf, x)`; this copies the neighbour-style operand pairing so the compiler puts `tInf` in `xmm1`, `x` in `xmm0`, and the saved copy of `x` in `xmm2`. Target sequence matches exactly: `movss xmm1,[g]`, `movss xmm0,[ptr]`, `movaps xmm2,xmm0`, `andps xmm0,xmm1`, `cmpneqss xmm0,xmm1`, `andps xmm0,xmm2`.
- One real attempt made after scratch showed the right pairing: EQUAL, 426/426 bytes, 108/108 instructions, 3 unwind entries. `tries.json` grew by exactly 1 (213 -> 214); scratch calls recorded nothing.
- Source audit: same entry arguments/register set (rcx,r8,r9,rdx and stack), same prologue/saved registers and unwind data; finite-abs uses the same byte AND/tInf, CMPNEQ/TInf, byte AND/x copy, pslld 1, psrld 1, cvttss2si; same clamp `nMax = rows->nCount - 1`, same global `g_0000000142068548`, and same four 8-byte pair copies/stride writes. No unchecked defaults or extra state.
- Files changed: work/140F305A0/candidate.cpp, best.cpp, NOTES.md, tries.json and scratch variant files.
