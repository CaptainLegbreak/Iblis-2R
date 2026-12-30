struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct String_1400357E0;
struct View_140C40EE0;
String_1400357E0* sub_0000000140C40EE0(String_1400357E0* pString, const View_140C40EE0* pView);   // 0x0000000140C40EE0

// A string with a 0x27-character buffer of its own.
struct String_140C40C60
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x28];             // 0x18

    String_140C40C60(const String_140C40C60& tOther)
    {
        sub_0000000140C40EE0((String_1400357E0*)this, (const View_140C40EE0*)&tOther);
    }
    ~String_140C40C60()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Element_140B905F0
{
    String_140C40C60 tName;         // 0x00
    int nId;                        // 0x40

    Element_140B905F0(const Element_140B905F0& tOther) : tName(tOther.tName), nId(tOther.nId) {}
};
struct BlzHashNode
{
    BlzHashNode* pNext;             // 0x00
    Element_140B905F0 tPair;        // 0x08
};
struct Iterator_140C40820
{
    BlzHashNode* pNode;             // 0x00
    BlzHashNode** ppBucket;         // 0x08
    BlzHashNode** ppEnd;            // 0x10

    Iterator_140C40820() = default;
    Iterator_140C40820(BlzHashNode* p, BlzHashNode** pp, BlzHashNode** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
    Iterator_140C40820(BlzHashNode** pp, BlzHashNode** ppLast) : pNode(*pp), ppBucket(pp), ppEnd(ppLast) { if (!pNode) SkipEmpty(); }
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_140C40820& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator_140C40820& t) const { return pNode != t.pNode; }
    Element_140B905F0& operator*() const { return pNode->tPair; }
};
struct BlzHashTable
{
    unsigned long long nBucketCount;   // 0x00
    BlzHashNode** ppBuckets;           // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18

    Iterator_140C40820 end() const
    {
        Iterator_140C40820 it;
        it.ppBucket = ppBuckets + nBucketCount;
        it.pNode = nullptr;
        it.ppEnd = ppBuckets + nBucketCount;
        return it;
    }
    Iterator_140C40820 begin() const
    {
        if (ppBuckets)
        {
            Iterator_140C40820 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return end();
    }
};
extern BlzHashTable g_0000000141DBBC30;   // 0x0000000141DBBC30

inline bool HasId(const Element_140B905F0& tPair, int nId) { return tPair.nId == nId; }
inline bool IsPair(const Iterator_140C40820& it, int nId) { const Element_140B905F0 tPair = *it; return tPair.nId == nId; }
inline int GetId(const Element_140B905F0& t) { const Element_140B905F0 tPair = t; return tPair.nId; }
inline Iterator_140C40820 FindId(Iterator_140C40820 it, Iterator_140C40820 itEnd, int nId)
{
    for (; it != itEnd; ++it)
    {
        if (HasId(Element_140B905F0(*it), nId))
            break;
    }
    return it;
}

// The name that goes with this id in the second table of names; empty when there is none.
// 0x0000000140C40820
const char* sub_0000000140C40820(void* pUnused, int nId)
{
    Iterator_140C40820 it = FindId(g_0000000141DBBC30.begin(), g_0000000141DBBC30.end(), nId);
    if (it != g_0000000141DBBC30.end())
        return (*it).tName.pData;
    return g_0000000141568C30;
}
