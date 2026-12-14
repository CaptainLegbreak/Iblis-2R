extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct EnumEntry_1406A6FB0
{
    const char* szName;                     // 0x00
    char pad08[0x28 - 0x08];
    int nValue;                             // 0x28
};

struct EnumNode_1406A6FB0
{
    EnumNode_1406A6FB0* pNext;              // 0x00
    EnumEntry_1406A6FB0 tEntry;             // 0x08
};

// The name table of an enum type: a hash map of name nodes.
struct EnumNames_1406A6FB0
{
    unsigned long long nBucketCount;        // 0x00
    EnumNode_1406A6FB0** ppBuckets;         // 0x08

    struct Iterator
    {
        EnumNode_1406A6FB0** ppBucket;
        EnumNode_1406A6FB0** ppEnd;
        EnumNode_1406A6FB0* pNode;

        Iterator() : ppBucket(0), ppEnd(0), pNode(0) {}
        explicit Iterator(const EnumNames_1406A6FB0* pNames) : ppBucket(pNames->ppBuckets), ppEnd(0), pNode(0)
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
        const EnumEntry_1406A6FB0& operator*() const { return pNode->tEntry; }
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

EnumNames_1406A6FB0* sub_0000000140695850();   // 0x0000000140695850

// Returns the name of an enum value, or an empty string.
// 0x00000001406A6FB0
const char* sub_00000001406A6FB0(void* pThis, int nValue)
{
    for (const EnumEntry_1406A6FB0& rEntry : *sub_0000000140695850())
    {
        if (rEntry.nValue == nValue)
            return rEntry.szName;
    }
    return g_00000001415F6C40;
}
