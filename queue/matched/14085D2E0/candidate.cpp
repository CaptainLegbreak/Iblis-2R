// The Debug build's source for this function (Iblis-2R-Debug 0x142D6B710) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_142D57F50 {
static __forceinline int sub_0000000142D57F50(int nArg1, int nArg2, int nArg3)
{
    int nLocal1 = nArg3 - nArg2 + 1;
    if (nArg1 < nArg2)
        nArg1 += nLocal1 * ((nArg2 - nArg1) / nLocal1 + 1);
    return nArg2 + (nArg1 - nArg2) % nLocal1;
}

}
extern int g_0000000141E81160;   // 0x0000000141E81160
extern int g_0000000141E81164;   // 0x0000000141E81164
static __forceinline int sub_0000000142D57F50(int a0, int a1, int a2) { return dbg_142D57F50::sub_0000000142D57F50(a0, a1, a2); }

// 0x000000014085D2E0
int sub_000000014085D2E0(void* pArg1)
{
    int nLocal1 = sub_0000000142D57F50((int)pArg1 + g_0000000141E81160, 0, 17);
    int nLocal2 = sub_0000000142D57F50(*(int*)((char*)&pArg1 + 4) + g_0000000141E81164, 0, 17);
    return nLocal1 + nLocal2 * 18;
}
