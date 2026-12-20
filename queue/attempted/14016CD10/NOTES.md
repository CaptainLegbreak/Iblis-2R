
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:58:35

Unit flag check: excluded-unit test via protected sub_140073B10, unit types 0/1/3, D2_ASSERT on version 1..3, table nCount (+0x2D0) > 0xD1, attached data (+0x88) with negative +0x1C, returns flags (+0xB48) & 0x20000. Everything matches except block layout: the original places the shared "return 0" block right after the attached-pointer null test (jne over it), MSVC places it after the flag read. Tried nested ifs, early returns, a ternary and a separate inlined helper; none moves the block.
