extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
struct AllocatorVTable_140CE9600
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
typedef void* (*Allocate_140CE9600)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Hash_1405BBDA0;
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120
unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nLength);   // 0x0000000140064860

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// A string that frees its text when it owns it (the capacity's sign says so).
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    template <int N>
    __forceinline String_140035890(const char (&t)[N]) { sub_000000014005CDA0(this, t, N - 1); }
    __forceinline unsigned long long Hash() const { return sub_0000000140064860(pData, nSize); }
    __forceinline int Compare(const String_140035890& o) const
    {
        unsigned long long nLeft = nSize;
        unsigned long long nRight = o.nSize;
        unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
        if (nCount)
        {
            int nResult = memcmp(pData, o.pData, nCount);
            if (nResult)
                return nResult;
        }
        int nResult = (int)nLeft - (int)nRight;
        return nResult;
    }
    __forceinline bool operator==(const String_140035890& o) const { return Compare(o) == 0; }
    __forceinline ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Node_140CE9600
{
    Node_140CE9600* pNext;                        // 0x00
    String_140035890 tKey;                  // 0x08
    void* pValue;                           // 0x30

    template <int N>
    __forceinline Node_140CE9600(const char (&t)[N], void* const& p) : pNext(nullptr), tKey(t), pValue(p) {}
};
template <class T>
struct Held_140CE9600
{
    T v;
};
struct Iterator_140CE9600
{
    Node_140CE9600* pNode;                        // 0x00
    Node_140CE9600** ppBucket;                    // 0x08
    Node_140CE9600** ppEnd;                       // 0x10

    Iterator_140CE9600(Node_140CE9600* p, Node_140CE9600** pp, Node_140CE9600** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};
struct Inserted_140CE9600
{
    Iterator_140CE9600 tWhere;                    // 0x00
    bool bInserted;                         // 0x18

    Inserted_140CE9600(const Iterator_140CE9600& t, bool b) : tWhere(t), bInserted(b) {}
};

inline int Compare(const char* pLeft, unsigned long long nLeftSize, const String_140035890& tRight)
{
    unsigned long long nCount = tRight.nSize < nLeftSize ? tRight.nSize : nLeftSize;
    if (nCount)
    {
        int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeftSize - (int)tRight.nSize;
}

inline int Compare2(const char* const& pLeft, unsigned long long nLeft, const String_140035890& tRight)
{
    unsigned long long nRight = tRight.nSize;
    unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
    if (nCount)
    {
        int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    int nResult = (int)nLeft - (int)nRight;
    return nResult;
}

__forceinline void* Allocate2_140CE9600(IAllocator_415AEB00* p, unsigned long long nSize, unsigned long long nAlign)
{
    Allocate_140CE9600 pfAllocate = (*(const AllocatorVTable_140CE9600**)p)->pfAlloc;
    return pfAllocate(p, nSize, nAlign);
}

// A table of values under names.
struct Map_140CE9600
{
    unsigned long long nBucketCount;        // 0x00
    Node_140CE9600** ppBuckets;                   // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_140CE9600** FindLink(Node_140CE9600** ppLink, Node_140CE9600* pNew, unsigned long long nLength)
    {
        Held_140CE9600<Node_140CE9600**> tLink;
        tLink.v = ppLink;
        Held_140CE9600<Node_140CE9600*> tNode;
        for (tNode.v = *tLink.v; tNode.v; tNode.v = tNode.v->pNext)
        {
            if (Compare2(pNew->tKey.pData, nLength, tNode.v->tKey) == 0)
                break;
            tLink.v = &tNode.v->pNext;
        }
        return tLink.v;
    }
    __forceinline unsigned long long Index(unsigned long long nHash) const { return nHash & (nBucketCount - 1); }
    __forceinline Node_140CE9600** Bucket(const char* pText, unsigned long long nLength)
    {
        return &ppBuckets[(nBucketCount - 1) & sub_0000000140064860(pText, nLength)];
    }
    Node_140CE9600** End() const { return ppBuckets + nBucketCount; }
    template <int N>
    __forceinline Node_140CE9600* Create(const char (&t)[N], void* const& p)
    {
        Node_140CE9600* pNode = (Node_140CE9600*)Allocate(sizeof(Node_140CE9600), 16);
        ::new (pNode) Node_140CE9600(t, p);
        return pNode;
    }
    __forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        Allocate_140CE9600 pfAllocate = (*(const AllocatorVTable_140CE9600**)pAllocator)->pfAlloc;
        return pfAllocate(pAllocator, nSize, nAlign);
    }
    __forceinline static void Destroy(Node_140CE9600* p)
    {
        p->~Node_140CE9600();
        sub_0000000140BB4BD0()->Free(p);
    }
    Inserted_140CE9600 Insert(const char* pName, void* const& pValue);
};

// Puts a value under the name unless there is one already; says where the entry is and whether it is new.
// 0x0000000140CE9600
Inserted_140CE9600 Map_140CE9600::Insert(const char* pName, void* const& pValue)
{
    if (!ppBuckets)
        sub_0000000140086D30((Set_140086D30*)this, nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Allocate_140CE9600 pfAllocate = (*(Allocate_140CE9600**)pAllocator)[1];
    Node_140CE9600* pNode = (Node_140CE9600*)pfAllocate(pAllocator, sizeof(Node_140CE9600), 16);
    pNode->pNext = nullptr;
    sub_000000014005CDA0(&pNode->tKey, "DynamicResolutionScaling", sizeof("DynamicResolutionScaling") - 1);
    pNode->pValue = pValue;
    const String_140035890& tKey = pNode->tKey;
    unsigned long long nLength = tKey.nSize;
    Node_140CE9600** ppBucket = Bucket(tKey.pData, nLength);
    Node_140CE9600** ppLink = FindLink(ppBucket, pNode, nLength);
    Node_140CE9600* pFound = *ppLink;
    if (pFound)
    {
        pNode->~Node_140CE9600();
        sub_0000000140BB4BD0()->Free(pNode);
        return Inserted_140CE9600(Iterator_140CE9600(pFound, ppBucket, End()), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    bool bGrown = sub_0000000140086120((Hash_1405BBDA0*)this);
    unsigned long long nCount = nBucketCount;
    Node_140CE9600** ppAll = ppBuckets;
    if (bGrown)
        ppBucket = &ppAll[sub_0000000140064860(pNode->tKey.pData, pNode->tKey.nSize) & (nCount - 1)];
    return Inserted_140CE9600(Iterator_140CE9600(pNode, ppBucket, ppAll + nCount), true);
}

