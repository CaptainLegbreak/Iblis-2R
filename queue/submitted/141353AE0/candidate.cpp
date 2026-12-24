// iblis: std:c++17
// Removes from two maps every handler set whose flags (the high half of its id) meet the mask; a copy of the set is tested.
struct Handlers_1413586F0;
Handlers_1413586F0* sub_00000001413586F0(Handlers_1413586F0* pThis, const Handlers_1413586F0* pOther);   // 0x00000001413586F0
struct Object_141352000;
void sub_0000000141352000(Object_141352000* pThis);   // 0x0000000141352000
struct Entry_141353AE0
{
    unsigned long long nId;                 // 0x00
    char aValue[0x128];                     // 0x08

    Entry_141353AE0(const Entry_141353AE0& t) { sub_00000001413586F0(reinterpret_cast<Handlers_1413586F0*>(this), reinterpret_cast<const Handlers_1413586F0*>(&t)); }
    ~Entry_141353AE0() { sub_0000000141352000(reinterpret_cast<Object_141352000*>(aValue)); }
};
struct Node_1413585E0
{
    Node_1413585E0* pNext;                  // 0x00
    Entry_141353AE0 tEntry;                         // 0x08
};
// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413585E0
{
    Node_1413585E0* pNode;
    Node_1413585E0** ppBucket;
    Node_1413585E0** ppEnd;

    Entry_141353AE0& operator*() const { return pNode->tEntry; }
    Iterator_1413585E0& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};
inline unsigned long long Test_141353AE0(const Entry_141353AE0& t, unsigned int nMask)
{
    const Entry_141353AE0 tEntry = t;
    return tEntry.nId >> 32 & nMask;
}
struct HashMap_1413585E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413585E0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1413585E0 begin()
    {
        if (ppBuckets)
        {
            Iterator_1413585E0 t;
            t.pNode = *ppBuckets;
            t.ppBucket = ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            if (!t.pNode)
            {
                for (++t.ppBucket; t.ppBucket < t.ppEnd; ++t.ppBucket)
                {
                    t.pNode = *t.ppBucket;
                    if (t.pNode)
                        break;
                }
            }
            return t;
        }
        return end();
    }
    Iterator_1413585E0 end()
    {
        Iterator_1413585E0 t;
        t.pNode = nullptr;
        t.ppBucket = ppBuckets + nBuckets;
        t.ppEnd = ppBuckets + nBuckets;
        return t;
    }
    Iterator_1413585E0 Erase(Iterator_1413585E0 tWhere);   // 0x00000001413585E0
};
struct Object_141353AE0
{
    char a00[0x50];
    HashMap_1413585E0 tHandlers;            // 0x50
    char pad68[8];
    HashMap_1413585E0 tOthers;              // 0x70

    void sub_0000000141353AE0(unsigned int nMask);
};

__forceinline void RemoveAll_141353AE0(HashMap_1413585E0& tMap, unsigned int nMask)
{
    for (Iterator_1413585E0 t = tMap.begin(); t.pNode;)
    {
        if (Test_141353AE0(*t, nMask))
            t = tMap.Erase(t);
        else
            ++t;
    }
}

// 0x0000000141353AE0
void Object_141353AE0::sub_0000000141353AE0(unsigned int nMask)
{
    RemoveAll_141353AE0(tHandlers, nMask);
    RemoveAll_141353AE0(tOthers, nMask);
}
