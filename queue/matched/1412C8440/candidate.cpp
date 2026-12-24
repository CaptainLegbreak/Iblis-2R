// iblis: std:c++17
// Removes from two maps every handler set whose flags (the high half of its id) meet the mask; a copy of the set is tested.
struct Handlers_1412CD3A0;
Handlers_1412CD3A0* sub_00000001412CD3A0(Handlers_1412CD3A0* pThis, const Handlers_1412CD3A0* pOther);   // 0x00000001412CD3A0
struct Object_1412CCED0;
void sub_00000001412CCED0(Object_1412CCED0* pThis);   // 0x00000001412CCED0
struct Entry_1412C8440
{
    unsigned long long nId;                 // 0x00
    char aValue[0x128];                     // 0x08

    Entry_1412C8440(const Entry_1412C8440& t) { sub_00000001412CD3A0(reinterpret_cast<Handlers_1412CD3A0*>(this), reinterpret_cast<const Handlers_1412CD3A0*>(&t)); }
    ~Entry_1412C8440() { sub_00000001412CCED0(reinterpret_cast<Object_1412CCED0*>(aValue)); }
};
struct Node_1412CD290
{
    Node_1412CD290* pNext;                  // 0x00
    Entry_1412C8440 tEntry;                         // 0x08
};
// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412CD290
{
    Node_1412CD290* pNode;
    Node_1412CD290** ppBucket;
    Node_1412CD290** ppEnd;

    Entry_1412C8440& operator*() const { return pNode->tEntry; }
    Iterator_1412CD290& operator++()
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
inline unsigned long long Test_1412C8440(const Entry_1412C8440& t, unsigned int nMask)
{
    const Entry_1412C8440 tEntry = t;
    return tEntry.nId >> 32 & nMask;
}
struct HashMap_1412CD290
{
    unsigned long long nBuckets;            // 0x00
    Node_1412CD290** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1412CD290 begin()
    {
        if (ppBuckets)
        {
            Iterator_1412CD290 t;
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
    Iterator_1412CD290 end()
    {
        Iterator_1412CD290 t;
        t.pNode = nullptr;
        t.ppBucket = ppBuckets + nBuckets;
        t.ppEnd = ppBuckets + nBuckets;
        return t;
    }
    Iterator_1412CD290 Erase(Iterator_1412CD290 tWhere);   // 0x00000001412CD290
};
struct Object_1412C8440
{
    char a00[0x50];
    HashMap_1412CD290 tHandlers;            // 0x50
    char pad68[8];
    HashMap_1412CD290 tOthers;              // 0x70

    void sub_00000001412C8440(unsigned int nMask);
};

__forceinline void RemoveAll_1412C8440(HashMap_1412CD290& tMap, unsigned int nMask)
{
    for (Iterator_1412CD290 t = tMap.begin(); t.pNode;)
    {
        if (Test_1412C8440(*t, nMask))
            t = tMap.Erase(t);
        else
            ++t;
    }
}

// 0x00000001412C8440
void Object_1412C8440::sub_00000001412C8440(unsigned int nMask)
{
    RemoveAll_1412C8440(tHandlers, nMask);
    RemoveAll_1412C8440(tOthers, nMask);
}
