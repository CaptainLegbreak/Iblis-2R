# 140223C80

## Round 29 slot selection

- Ranked list rank 17, table 0x00000001417224A0 section .rdata family D2Client.
- Slot index 27 VA 0x0000000140223C80 size 226.
- Nearest matched slot 26 VA 0X0000000140223B80 size 246 gap 8.8496%.
- Before building, read matched slots in the same table (vtable_nbr2.json / vtable_nbr.json) for the name and argument style, and read the nearest matched neighbour candidate for code style.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.


## Round 29 pre-build facts

- Table 0x1417224A0 family D2Client; matched slot 26 140223B80 is ItemPanel::Use; nearby matched 140223B80 source gives D2Client Unit/ItemData style. Target uses Panel fields +0x5C4 nUnitId, +0x5C8 nUnitType, +0x630 nPage, same as open 140222000 Panel::Drop source in queue/attempted/140222000/best.cpp.
- Target callees: 140222000 Drop(this, tPosition) first; if true return true. Then 140073B10(g_PlayerIndex) -> player; 14027D6D0(player) -> inventory; check signature 0x1020304 and pCursorItem +0x40; derive item page +0x55 with 0xFF default; call 14006DD30(nUnitId,nUnitType) unless -1/6; call 14016B660(pItem,pTarget,nPage,itemPage,false,empty optional position).
- Initial source uses std::optional<Position> because target sets empty optional engaged byte [rsp+0x38]=0 and passes &optional at [rsp+0x28].


## Round 29 result

- Guessed name: sub_0000000140223C80 (D2Client panel action; fields match Panel_140222000 from queue/attempted/140222000 and ItemPanel_140223B80 style). Signature guessed bool (Panel_140223C80* pThis, const std::optional<Position_140223C80>& tPosition).
- Calls 140222000 Drop(this, tPosition) first; if true returns true. Then gets player via 140073B10(g_PlayerIndex), inventory via 14027D6D0, checks signature 0x1020304 and cursor item +0x40, computes item page +0x55 with 0xFF default, gets panel target via 14006DD30 unless nUnitId==-1 && nUnitType==6, then calls 14016B660(item, target, nBasePage, itemPage, false, empty optional).
- Best source: work/140223C80/candidate.cpp (copied best.cpp), 227/226 bytes, DIFF (1-byte size gap; prologue and first call/test/jne match target, then branch layout differs). Earlier initial source was 223 bytes. Scratch variants v2-v18 tried helper/branch/register layouts; none reached 226 bytes with matching body.
- Target has 59 instructions. Best candidate instruction count measured from candidate.obj.
- No EQUAL, so no source audit, claim, submit, push, or commit.
