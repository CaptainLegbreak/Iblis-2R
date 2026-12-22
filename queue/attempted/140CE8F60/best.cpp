extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

#include <new>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
struct AllocatorVTable_140CE8F60
{
    void (*pfUnk00)();
    void* (*pfAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
typedef void* (*Allocate_140CE8F60)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Hash_1405BBDA0;
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, Par_E<unsigned long long> nBuckets);   // 0x0000000140086D30
// iblis: differs the argument is passed as a small class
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

struct Node_140CE8F60
{
    Node_140CE8F60* pNext;                        // 0x00
    String_140035890 tKey;                  // 0x08
    void* pValue;                           // 0x30

    template <int N>
    __forceinline Node_140CE8F60(const char (&t)[N], void* const& p) : pNext(nullptr), tKey(t), pValue(p) {}
};
template <class T>
struct Held_140CE8F60
{
    T v;
};
struct Iterator_140CE8F60
{
    Node_140CE8F60* pNode;                        // 0x00
    Node_140CE8F60** ppBucket;                    // 0x08
    Node_140CE8F60** ppEnd;                       // 0x10

    Iterator_140CE8F60(Node_140CE8F60* p, Node_140CE8F60** pp, Node_140CE8F60** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};
struct Inserted_140CE8F60
{
    Iterator_140CE8F60 tWhere;                    // 0x00
    bool bInserted;                         // 0x18

    Inserted_140CE8F60(const Iterator_140CE8F60& t, bool b) : tWhere(t), bInserted(b) {}
};

inline int Compare(const char* pLeft, unsigned long long nLeftSize, const String_140035890& tRight)
{
    struct W_nCount_6 { unsigned long long v; }; W_nCount_6 w_nCount; w_nCount.v = tRight.nSize < nLeftSize ? tRight.nSize : nLeftSize; unsigned long long nCount = w_nCount.v;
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
    int const nResult = (int)nLeft - (int)nRight;
    return nResult;
}

__forceinline void* Allocate2_140CE8F60(IAllocator_415AEB00* p, unsigned long long nSize, unsigned long long nAlign)
{
    Allocate_140CE8F60 pfAllocate = (*(const AllocatorVTable_140CE8F60**)p)->pfAlloc;
    return pfAllocate(p, nSize, nAlign);
}

// A table of values under names.
struct Map_140CE8F60
{
    unsigned long long nBucketCount;        // 0x00
    Node_140CE8F60** ppBuckets;                   // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_140CE8F60** FindLink(Node_140CE8F60** ppLink, Node_140CE8F60* pFirst, Node_140CE8F60* pNew, unsigned long long nLength)
    {
        Held_140CE8F60<Node_140CE8F60**> tLink;
        tLink.v = ppLink;
        Held_140CE8F60<Node_140CE8F60*> tNode;
        { tNode.v = pFirst; if ( tNode.v) do
        {
            if (Compare2(pNew->tKey.pData, nLength, tNode.v->tKey) == 0)
                break;
            tLink.v = &tNode.v->pNext;
             tNode.v = tNode.v->pNext;
        } while ( tNode.v); }
        return tLink.v;
    }
    __forceinline unsigned long long Index(unsigned long long nHash) const { return nHash & (nBucketCount - 1); }
    __forceinline Node_140CE8F60** Bucket(const char* pText, unsigned long long nLength)
    {
        return &ppBuckets[(nBucketCount - 1) & sub_0000000140064860(pText, nLength)];
    }
    Node_140CE8F60** End() const { return ppBuckets + nBucketCount; }
    template <int N>
    __forceinline Node_140CE8F60* Create(const char (&t)[N], void* const& p)
    {
        Node_140CE8F60* pNode = (Node_140CE8F60*)Allocate(sizeof(Node_140CE8F60), 16);
        ::new (pNode) Node_140CE8F60(t, p);
        return pNode;
    }
    __forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
    {

        Allocate_140CE8F60 pfAllocate = (*(const AllocatorVTable_140CE8F60**)(sub_0000000140BB4BD0()))->pfAlloc;
        return pfAllocate((sub_0000000140BB4BD0()), nSize, nAlign);
    }
    __forceinline static void Destroy(Node_140CE8F60* p)
    {
        p->~Node_140CE8F60();
        sub_0000000140BB4BD0()->Free(p);
    }
    Inserted_140CE8F60 Insert(const char* pName, void* const& pValue);
};

// Puts a value under the name unless there is one already; says where the entry is and whether it is new.
// 0x0000000140CE8F60
Inserted_140CE8F60 Map_140CE8F60::Insert(const char* pName_p, void* const& pValue)
{
    const char* pName = pName_p;
    if (!ppBuckets)
        sub_0000000140086D30((Set_140086D30*)this, nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Allocate_140CE8F60 pfAllocate = (*(Allocate_140CE8F60**)pAllocator)[1];
    Node_140CE8F60* c_pNode = (Node_140CE8F60*)pfAllocate(pAllocator, sizeof(Node_140CE8F60), 16); Node_140CE8F60* pNode = c_pNode;
    pNode->pNext = nullptr;
    sub_000000014005CDA0(&pNode->tKey, "TextureQuality", sizeof("TextureQuality") - 1);
    pNode->pValue = pValue;
    const String_140035890& tKey = pNode->tKey;
    unsigned long long nLength = tKey.nSize;
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, nLength);
    nBucket &= nBucketCount - 1;
    Node_140CE8F60* pFirst = ppBuckets[nBucket];
    Node_140CE8F60** ppBucket = &ppBuckets[nBucket];
    Node_140CE8F60** ppLink = FindLink(ppBucket, pFirst, pNode, nLength);
    Node_140CE8F60* pFound = *ppLink;
    if (pFound)
    {
        pNode->~Node_140CE8F60();
        sub_0000000140BB4BD0()->Free(pNode);
        return Inserted_140CE8F60(Iterator_140CE8F60(pFound, ppBucket, End()), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    bool bGrown = sub_0000000140086120((Hash_1405BBDA0*)this);
    unsigned long long nCount = nBucketCount;
    Node_140CE8F60** ppAll = ppBuckets;
    if (bGrown)
        ppBucket = &ppAll[sub_0000000140064860(pNode->tKey.pData, pNode->tKey.nSize) & (nCount - 1)];
    return Inserted_140CE8F60(Iterator_140CE8F60(pNode, ppBucket, ppAll + nCount), true);
}

