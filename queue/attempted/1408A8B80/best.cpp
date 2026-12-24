struct Entry_1405D52B0
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    char unk0x10[0x40 - 0x10];
};

Entry_1405D52B0* sub_00000001405D52B0(void* pMap, const int* pKey);   // 0x00000001405D52B0

struct Map_1408A8B80
{
    Entry_1405D52B0* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Inner_1408A8B80
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    Map_1408A8B80 tMap;                     // 0x1D0, searched by 0x1405D52B0
};

struct Object_1408A8B80
{
    char unk0x000[0x20];
    Inner_1408A8B80* pInner;                // 0x020
    char unk0x028[0x640 - 0x28];
    unsigned char bCycle;                   // 0x640
};

// Returns the inner object's key, or (when cycling is on) the next key if the map has an entry for it.
// 0x00000001408A8B80
unsigned char sub_00000001408A8B80(Object_1408A8B80* pThis)
{
    Inner_1408A8B80* pInner = pThis->pInner;
    unsigned char nKey = pInner->nKey;
    if (!pThis->bCycle)
        return nKey;
    int nNext = (unsigned char)(nKey + 1);
    Entry_1405D52B0* pEntry = sub_00000001405D52B0(&pInner->tMap, &nNext);
    if (pEntry != pInner->tMap.pEntries + pInner->tMap.nCount)
        return (unsigned char)nNext;
    return nKey;
}
