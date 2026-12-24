// Turns the names of a filter into bits: any of the first list, any of the second, and the one group they belong to.
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_0000000140077380(const StringView_0000000140077380& t) : pData(t.pData), nSize(t.nSize) {}
};
struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    unsigned short nValue;                  // 0x18
};
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380
struct Table_1405A93F0
{
    unsigned long long nBuckets;            // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08

    __forceinline Node_0000000140077380* Find(StringView_0000000140077380 tKey)
    {
        Node_0000000140077380** const ppAll = ppBuckets;
        if (!ppAll)
            return nullptr;
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        return sub_0000000140077380(nullptr, (Node_0000000140077380*)&ppAll[nHash], &tKey)->pNext;
    }
    __forceinline unsigned short Get(StringView_0000000140077380 tKey)
    {
        unsigned short nValue = 0;
        const Node_0000000140077380* pNode = Find(tKey);
        if (pNode)
            nValue = pNode->nValue;
        return nValue;
    }
};
struct List_1405A93F0
{
    StringView_0000000140077380* pData;     // 0x00
    unsigned long long nSize;               // 0x08
};
struct Filter_1405A93F0
{
    unsigned short nAny;                    // 0x00
    unsigned short nOther;                  // 0x02
    unsigned short nGroup;                  // 0x04

    __forceinline Filter_1405A93F0()
    {
        nOther = 0xFFFF;
        nGroup = 0;
        nAny = 0;
    }
};
struct Names_1405A93F0
{
    char unk0x00[0x20];
    Table_1405A93F0 tBits;                  // 0x20
    char unk0x30[0x10];
    Table_1405A93F0 tGroups;                // 0x40

    Filter_1405A93F0 Build(const List_1405A93F0& tFirst, const List_1405A93F0& tSecond, const StringView_0000000140077380& tGroup);
};

// 0x00000001405A93F0
Filter_1405A93F0 Names_1405A93F0::Build(const List_1405A93F0& tFirst, const List_1405A93F0& tSecond, const StringView_0000000140077380& tGroup)
{
    Filter_1405A93F0 tFilter;
    for (unsigned long long i = 0; i < tFirst.nSize; ++i)
        tFilter.nAny |= tBits.Get(tFirst.pData[i]);
    tFilter.nOther = 0;
    for (unsigned long long i = 0; i < tSecond.nSize; ++i)
        tFilter.nOther |= tBits.Get(tSecond.pData[i]);
    tFilter.nGroup = tGroups.Get(tGroup);
    return tFilter;
}
