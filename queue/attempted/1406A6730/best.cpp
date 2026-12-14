extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct EnumEntry_1406A6730
{
    const char* szName;                     // 0x00
    char pad08[0x28 - 0x08];
    int nValue;                             // 0x28
};

struct EnumNode_1406A6730
{
    EnumNode_1406A6730* pNext;              // 0x00
    EnumEntry_1406A6730 tEntry;             // 0x08
};

// The name table of an enum type: a hash map of name nodes.
struct EnumNames_1406A6730
{
    unsigned long long nBucketCount;        // 0x00
    EnumNode_1406A6730** ppBuckets;         // 0x08

    struct Iterator
    {
        EnumNode_1406A6730** ppBucket;
        EnumNode_1406A6730** ppEnd;
        EnumNode_1406A6730* pNode;

        Iterator() : ppBucket(0), ppEnd(0), pNode(0) {}
        explicit Iterator(const EnumNames_1406A6730* pNames) : ppBucket(pNames->ppBuckets), ppEnd(0), pNode(0)
        {
            if (!ppBucket)
                return;
            pNode = *ppBucket;
            ppEnd = ppBucket + pNames->nBucketCount;
            if (pNode)
                return;
            NextBucket();
        }
        void NextBucket()
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                if ((pNode = *ppBucket) != 0)
                    break;
            }
        }
        const EnumEntry_1406A6730& operator*() const { return pNode->tEntry; }
        Iterator& operator++()
        {
            if (pNode)
                pNode = pNode->pNext;
            if (!pNode)
                NextBucket();
            return *this;
        }
        bool operator!=(const Iterator& rOther) const { return pNode != rOther.pNode; }
    };

    Iterator begin() const { return Iterator(this); }
    Iterator end() const { return Iterator(); }
};

EnumNames_1406A6730* sub_00000001406962B0();   // 0x00000001406962B0

// Returns the name of an enum value, or an empty string.
// 0x00000001406A6730
const char* sub_00000001406A6730(void* pThis, int nValue)
{
    for (const EnumEntry_1406A6730& rEntry : *sub_00000001406962B0())
    {
        if (rEntry.nValue == nValue)
            return rEntry.szName;
    }
    return g_00000001415F6C40;
}
