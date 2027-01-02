// The Debug build's source for this function (Iblis-2R-Debug 0x143EAEA60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143EB9DD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000143EB9DD0(int nArg1, int nArg2, int nArg3)
{
    unsigned char nLocal1 = *(unsigned char*)&nArg1;
    unsigned char nLocal2 = *(unsigned char*)&nArg2;
    unsigned char nLocal3 = *(unsigned char*)&nArg3;
    unsigned char nLocal4 = (unsigned char)(nLocal1 * 2 + nLocal2 - nLocal3);
    nLocal4 = (unsigned char)(nLocal4 % 128);
    BC_ASSERT_TEXT(nLocal4 < 128, "tKey < FIND_TILE_HASH_SIZE");
    return *(bool*)&nLocal4;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_143EBA160 {
#define BC_ASSERT(...) ((void)0)
struct Object_143EBA160;
struct Object_143EBA160_1;
struct Object_143EBA160_1
{
    void* p00;                              // 0x00
    Object_143EBA160_1* p08;                // 0x08
};
struct Object_143EBA160
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    char _unk0x0C[0x4];
    Object_143EBA160_1* p10;                // 0x10
    Object_143EBA160* p18;                  // 0x18
};

static __forceinline bool sub_0000000143EB9DD0(int a0, int a1, int a2) { return dbg_143EB9DD0::sub_0000000143EB9DD0(a0, a1, a2); }

static __forceinline int sub_0000000143EBA160(Object_143EBA160** pArg1, void** hTileList, int nArg3, int nArg4, int nArg5, int nArg6)
{
    Object_143EBA160** ptHash = pArg1;
    Object_143EBA160* pLocal1 = nullptr;
    Object_143EBA160_1* pLocal2 = nullptr;
    bool bLocal3 = false;
    int nLocal4 = 0;
    int nLocal5 = 0;
    BC_ASSERT(ptHash);
    BC_ASSERT(hTileList);
    if (nArg3 == 0)
        return 0;
    bLocal3 = sub_0000000143EB9DD0(nArg6, nArg5, nArg4);
    pLocal1 = ptHash[(unsigned long long)bLocal3];
    while (pLocal1 && nLocal5 == 0)
    {
        if (pLocal1->n04 == nArg6 && pLocal1->n00 == nArg5 && pLocal1->n08 == nArg4)
            nLocal5 = 1;
        else
            pLocal1 = pLocal1->p18;
    }
    if (nLocal5 != 0)
    {
        pLocal2 = pLocal1->p10;
        unsigned int nLocal6 = 0;
        while (pLocal2 && nLocal6 < nArg3)
        {
            hTileList[(unsigned long long)nLocal6] = pLocal2->p00;
            ++nLocal4;
            ++nLocal6;
            pLocal2 = pLocal2->p08;
        }
    }
    return nLocal4;
}
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000143EBA160(void* a0, void* a1, int a2, int a3, int a4, int a5) { return dbg_143EBA160::sub_0000000143EBA160((dbg_143EBA160::Object_143EBA160**)a0, (void**)a1, a2, a3, a4, a5); }

// The link folded the last argument, the size of the array, into the function: every caller passes 40.
// 0x0000000140C25EE0
int sub_0000000140C25EE0(void** ptTileLibrary, int nArg2, int nArg3, int nArg4, void** pArg5)
{
    BC_ASSERT(ptTileLibrary);
    int nMaxTiles = 40;
    int nLocal1 = nMaxTiles;
    long long nLocal2 = 0;
    int nLocal3 = 0;
    for (int nLocal4 = 0; nLocal4 < 32; ++nLocal4)
    {
        if (ptTileLibrary[nLocal4])
        {
            nLocal2 = sub_0000000143EBA160(ptTileLibrary[nLocal4], &pArg5[nLocal3], nLocal1, nArg2, nArg3, nArg4);
            nLocal1 -= nLocal2;
            nLocal3 += nLocal2;
            if (nLocal1 == 0)
                return nMaxTiles;
        }
        else
            break;
    }
    return nMaxTiles - nLocal1;
}
