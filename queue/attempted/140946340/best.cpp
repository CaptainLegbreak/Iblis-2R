// Appends an entry for the owner to the list and fills it from the owner's state (two positions, a 24-byte block
// and five values); false when the list has no room.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Index_14093F9D0
{
    int nValue;

    Index_14093F9D0() {}
    Index_14093F9D0(int nIndex) : nValue(nIndex) {}
};

struct Vec3_140946340
{
    int x, y, z;
};
// A position padded to 16 bytes.
struct Vec4_140946340
{
    Vec3_140946340 v;
    int w;

    Vec4_140946340() {}
    Vec4_140946340(const Vec3_140946340& tFrom) : v(tFrom) {}
};
struct Block_140946340
{
    float a[6];
};

struct Entry_140946340
{
    unsigned char pad00[0x8];
    struct Owner_140946340* pOwner;         // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    unsigned char pad18[0x4];
    Block_140946340 tBlock;                 // 0x1C
    int n34;                                // 0x34
    int n38;                                // 0x38
    unsigned char pad3C[0x48 - 0x3C];
    Vec4_140946340 vFrom;                   // 0x48
    Vec4_140946340 vTo;                     // 0x58
};

struct List_140946340
{
    Entry_140946340* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08

    Index_14093F9D0 sub_000000014093F9D0();   // 0x000000014093F9D0
};

struct Owner_140946340
{
    unsigned char pad000[0x530];
    Vec3_140946340 vFrom;                   // 0x530
    unsigned char pad53C[0x4];
    Vec3_140946340 vTo;                     // 0x540
    unsigned char pad54C[0x5D0 - 0x54C];
    int n5D0;                               // 0x5D0
    int n5D4;                               // 0x5D4
    Block_140946340 tBlock;                 // 0x5D8
    unsigned char pad5F0[0x5FC - 0x5F0];
    int n5FC;                               // 0x5FC
    int n600;                               // 0x600
};

// 0x0000000140946340
bool sub_0000000140946340(Owner_140946340* pOwner, List_140946340* pList)
{
    if (pList->sub_000000014093F9D0().nValue == g_0000000141D38140)
        return false;
    Entry_140946340* pEntry = &pList->pEntries[pList->nCount - 1];
    pEntry->pOwner = pOwner;
    pEntry->n10 = pOwner->n5D0;
    pEntry->tBlock = pOwner->tBlock;
    pEntry->vFrom = Vec4_140946340(pOwner->vFrom);
    pEntry->vTo = Vec4_140946340(pOwner->vTo);
    pEntry->n14 = pOwner->n5D4;
    pEntry->n34 = pOwner->n5FC;
    pEntry->n38 = pOwner->n600;
    return true;
}
