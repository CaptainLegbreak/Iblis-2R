
## 2r-8hy5 (claude), 2026-12-14 15:30:53

# 0x140254600
Unit stat read (assert unit, stats at 0x88, record via sub_1400F94C0, then sub_140250F10 with (id<<16)+layer).
Same instructions, but the original places the shared return-0 block right after the stats test (jne to the
call block) and moves `mov r8, rax` before the record test. Early-return and nested-if forms both give our
layout. Released as PGO block layout.
