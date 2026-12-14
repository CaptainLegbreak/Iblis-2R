struct Entry_140644C20
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    char unk0x10[0x40 - 0x10];
};

Entry_140644C20* sub_0000000140644C20(void* pMap, const int* pKey);   // 0x0000000140644C20

struct Map_14091A190
{
    Entry_140644C20* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Inner_14091A190
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    Map_14091A190 tMap;                     // 0x1D0, searched by 0x140644C20
};

struct Object_14091A190
{
    char unk0x000[0x20];
    Inner_14091A190* pInner;                // 0x020
    char unk0x028[0x640 - 0x28];
    unsigned char bCycle;                   // 0x640
};

// Returns the inner object's key, or (when cycling is on) the next key if the map has an entry for it.
// 0x000000014091A190
unsigned char sub_000000014091A190(Object_14091A190* pThis)
{
    Inner_14091A190* pInner = pThis->pInner;
    unsigned char nKey = pInner->nKey;
    if (!pThis->bCycle)
        return nKey;
    int nNext = (unsigned char)(nKey + 1);
    Entry_140644C20* pEntry = sub_0000000140644C20(&pInner->tMap, &nNext);
    if (pEntry != pInner->tMap.pEntries + pInner->tMap.nCount)
        return (unsigned char)nNext;
    return nKey;
}
