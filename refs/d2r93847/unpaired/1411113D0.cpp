// 0x00000001411113D0  forwards its seven arguments to 0x14110FAA0 with the flag false
// D2R-only: one of a pair of wrappers (0x1411113D0 false, 0x141111410 true) around the same worker.

void sub_000000014110FAA0(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7, bool bFlag);   // 0x000000014110FAA0

// 0x00000001411113D0
void sub_00000001411113D0(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7)
{
    sub_000000014110FAA0(p1, p2, p3, p4, p5, p6, p7, false);
}
