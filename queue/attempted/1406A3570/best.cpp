extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct EnumEntry_1406A3570
{
    const char* szName;                     // 0x00
    char pad08[0x28 - 0x08];
    int nValue;                             // 0x28
};

struct EnumNode_1406A3570
{
    EnumNode_1406A3570* pNext;              // 0x00
    EnumEntry_1406A3570 tEntry;             // 0x08
};

// The name table of an enum type: a hash map of name nodes.
struct EnumNames_1406A3570
{
    unsigned long long nBucketCount;        // 0x00
    EnumNode_1406A3570** ppBuckets;         // 0x08

    struct Iterator
    {
        EnumNode_1406A3570** ppBucket;
        EnumNode_1406A3570** ppEnd;
        EnumNode_1406A3570* pNode;

        Iterator() : ppBucket(0), ppEnd(0), pNode(0) {}
        explicit Iterator(const EnumNames_1406A3570* pNames) : ppBucket(pNames->ppBuckets), ppEnd(0), pNode(0)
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
        const EnumEntry_1406A3570& operator*() const { return pNode->tEntry; }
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

EnumNames_1406A3570* sub_00000001401C8D50();   // 0x00000001401C8D50

// Returns the name of an enum value, or an empty string.
// 0x00000001406A3570
const char* sub_00000001406A3570(void* pThis, int nValue)
{
    for (const EnumEntry_1406A3570& rEntry : *sub_00000001401C8D50())
    {
        if (rEntry.nValue == nValue)
            return rEntry.szName;
    }
    return g_00000001415F6C40;
}
