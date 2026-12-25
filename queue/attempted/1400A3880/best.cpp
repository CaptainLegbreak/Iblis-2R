struct Item_1400A3880
{
    char pad00[0x18];
    unsigned int nFlags;                    // 0x18
    char pad1C[0x48 - 0x1C];
};
struct Lists_1400A3880
{
    Item_1400A3880* pFirst;                  // 0x00
    unsigned int nFirst;                    // 0x08
    char pad0C[0x14];
    Item_1400A3880* pSecond;                 // 0x20
    unsigned int nSecond;                   // 0x28
};
struct Source_1400A3880
{
    void* unk00;
    Lists_1400A3880* pLists;                 // 0x08
    char pad10[8];
    void* pOwner;                           // 0x18
};
struct Result_1400A3880
{
    char pad00[8];
    char aSecond[0x28];                     // 0x08
    char aFirst[0x28];                      // 0x30
    char aRest[0x28];                       // 0x58
};
extern bool g_0000000141C79047;   // 0x0000000141C79047
void sub_00000001400A1470(unsigned char nVersion, Item_1400A3880* pItem, void* pOwner, void* pResult);   // 0x00000001400A1470
void sub_00000001400A3710(Source_1400A3880* pSource, void* pResult);   // 0x00000001400A3710

inline bool IsWanted_1400A3880(unsigned int nFlags, int bAll)
{
    if (nFlags & 8)
        return false;
    return (nFlags & 0x20000) || g_0000000141C79047 || bAll;
}

struct Owner { void* p; };
struct Owner2 { void* p; void* q; };
// Collects both lists of the source, leaving out what is hidden, then the rest of it.
// 0x00000001400A3880
void sub_00000001400A3880(unsigned char nVersion, Source_1400A3880* pSource, int bAll, Result_1400A3880* pResult)
{
    Owner2 tOwner; tOwner.p = pSource->pOwner;
    if (pSource->pLists)
    {
        const unsigned int nCount = pSource->pLists->nSecond;
        Item_1400A3880* pItems = pSource->pLists->pSecond;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (IsWanted_1400A3880(pItems[i].nFlags, bAll))
                sub_00000001400A1470(nVersion, &pItems[i], tOwner.p, pResult->aSecond);
        }
    }
    const unsigned int nCount = pSource->pLists->nFirst;
    Item_1400A3880* pItems = pSource->pLists->pFirst;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (IsWanted_1400A3880(pItems[i].nFlags, bAll))
            sub_00000001400A1470(nVersion, &pItems[i], tOwner.p, pResult->aFirst);
    }
    sub_00000001400A3710(pSource, pResult->aRest);
}
