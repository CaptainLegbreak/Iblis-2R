// Turns the names of a filter into bits: any of the first list, any of the second, and the one group they belong to.
struct StringView_0000000140086090
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_0000000140086090(const StringView_0000000140086090& t) : pData(t.pData), nSize(t.nSize) {}
};
struct Node_0000000140086090
{
    Node_0000000140086090* pNext;           // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    unsigned short nValue;                  // 0x18
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
Node_0000000140086090* sub_0000000140086090(void* pTable, Node_0000000140086090* pBefore, const StringView_0000000140086090* pKey);   // 0x0000000140086090
struct Table_140618BD0
{
    unsigned long long nBuckets;            // 0x00
    Node_0000000140086090** ppBuckets;      // 0x08

    __forceinline Node_0000000140086090* Find(StringView_0000000140086090 tKey)
    {
        Node_0000000140086090** const ppAll = ppBuckets;
        if (!ppAll)
            return nullptr;
        unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        return sub_0000000140086090(nullptr, (Node_0000000140086090*)&ppAll[nHash], &tKey)->pNext;
    }
    __forceinline unsigned short Get(StringView_0000000140086090 tKey)
    {
        unsigned short nValue = 0;
        const Node_0000000140086090* pNode = Find(tKey);
        if (pNode)
            nValue = pNode->nValue;
        return nValue;
    }
};
struct List_140618BD0
{
    StringView_0000000140086090* pData;     // 0x00
    unsigned long long nSize;               // 0x08
};
struct Filter_140618BD0
{
    unsigned short nAny;                    // 0x00
    unsigned short nOther;                  // 0x02
    unsigned short nGroup;                  // 0x04

    __forceinline Filter_140618BD0()
    {
        nOther = 0xFFFF;
        nGroup = 0;
        nAny = 0;
    }
};
struct Names_140618BD0
{
    char unk0x00[0x20];
    Table_140618BD0 tBits;                  // 0x20
    char unk0x30[0x10];
    Table_140618BD0 tGroups;                // 0x40

    Filter_140618BD0 Build(const List_140618BD0& tFirst, const List_140618BD0& tSecond, const StringView_0000000140086090& tGroup);
};

// 0x0000000140618BD0
Filter_140618BD0 Names_140618BD0::Build(const List_140618BD0& tFirst, const List_140618BD0& tSecond, const StringView_0000000140086090& tGroup)
{
    Filter_140618BD0 tFilter;
    for (unsigned long long i = 0; i < tFirst.nSize; ++i)
        tFilter.nAny |= tBits.Get(tFirst.pData[i]);
    tFilter.nOther = 0;
    for (unsigned long long i = 0; i < tSecond.nSize; ++i)
        tFilter.nOther |= tBits.Get(tSecond.pData[i]);
    tFilter.nGroup = tGroups.Get(tGroup);
    return tFilter;
}
