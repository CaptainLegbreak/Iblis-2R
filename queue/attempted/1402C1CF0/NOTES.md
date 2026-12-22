
## 2r-7a4c (claude), 2026-12-13 07:08:06

# 0x1402C1CF0

D2_ASSERT(nType in 1..3), then 0x1402C0CA0(nType, a, b, c, -, -, -, callback, table[nType].pData + offset).
Arguments 5 to 7 of 0x1402C0CA0 are never set up: its body reads only args 8 and 9 ([rsp+4A8h], [rsp+4B0h]
after its 0x468-byte frame), so LTCG dropped their setup. 0x1402C0CA0 is not in build/ltcg_dropped_args.json, so
match.py doesn't strip our three zero stores (109/116 vs 92 bytes). candidate.cpp should match once the owner adds
0x1402C0CA0 args 5-7 to that table (tools/ltcg.py --scan). Siblings: 0x1402C14E0, 0x1402C1540, 0x1402C1A40, 0x1402C1CF0.

## 2r-5fe7 (claude), 2026-12-22 12:10:23Z

# 0x1402C1CF0

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x00000001402C0CA0, arguments 4, 5 and 6 (counted from 0, [rsp+0x20], [rsp+0x28] and [rsp+0x30]).
Evidence: all six call sites store only [rsp+0x38] and [rsp+0x40] and keep the three slots below them in a 0x58 frame; the callee reads arguments 7 and 8 and never touches the three slots.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
#include "D2Assert.h"

struct sub_00000001402C1CF0_Entry { char* pData; void* pExtra; };
extern sub_00000001402C1CF0_Entry g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001402C1C90();   // 0x00000001402C1C90
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001402C0CA0(unsigned char nType, void* pA, void* pB, void* pC, int nUnused5, int nUnused6, int nUnused7, void (*pfnCallback)(), void* pTable);   // 0x00000001402C0CA0

// 0x00000001402C1CF0
void sub_00000001402C1CF0(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_00000001402C0CA0(nType, pA, pB, pC, 1, 2, 3, sub_00000001402C1C90, g_aDataTables[nType].pData + 0x260);
}
```
