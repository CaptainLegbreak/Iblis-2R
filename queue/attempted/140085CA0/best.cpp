// iblis: std:c++17
#include <new>
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
#include <string.h>

template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

unsigned long long sub_000000014005F960(Par_E<const void*> pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the argument is passed as a small class
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, Par_E<unsigned long long> nRequested);   // 0x0000000140077F70
// iblis: differs the argument is passed as a small class
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
__forceinline unsigned long long LengthOf(const char* p)
{
    return *p ? strlen(p) : 0;
}
struct Pair_140085CA0
{
    Text_141311330 tKey;                    // 0x00
    Text_141311330 tValue;                  // 0x28

    __forceinline Pair_140085CA0(const char* const& szKey, const char* const& szValue) : tKey(szKey, LengthOf(szKey)), tValue(szValue, LengthOf(szValue)) {}
};
struct Node_140085CA0
{
    Node_140085CA0* pNext;                            // 0x00
    Pair_140085CA0 tPair;                             // 0x08

    __forceinline Node_140085CA0(const char* const& szKey, const char* const& szValue) : pNext(nullptr), tPair(szKey, szValue) {}
};
struct Iterator
{
    Node_140085CA0* pNode;                            // 0x00
    Node_140085CA0** ppBucket;                        // 0x08
    Node_140085CA0** ppEnd;                           // 0x10

    __forceinline Iterator(Node_140085CA0* p, Node_140085CA0** pp, Node_140085CA0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted
{
    Iterator tWhere;                        // 0x00
    bool bNew;                              // 0x18

    __forceinline Inserted(const Iterator& t, const bool& b) : tWhere(t), bNew(b) {}
};
__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
            for (int nNone = 0; nNone < 0; ++nNone) {}
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
__forceinline Node_140085CA0** FindLink(Node_140085CA0** ppLink, const Text_141311330& tKey, unsigned long long nSize)
{
    Node_140085CA0* pNode = *ppLink;
    if (pNode) do
    {
        if (CompareText(tKey.pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    } while (pNode);
    return ppLink;
}
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960(t.pData, t.nSize); }
struct Texts_140085CA0
{
    unsigned long long nBuckets;            // 0x00
    Node_140085CA0** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_140085CA0** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    Inserted Emplace(const char* const& szKey, const char* const& szValue);
};
__forceinline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140B3AC60())->Allocate(nSize, 16); }

// Adds a text under a name, unless there is one already: then the new one is thrown away again. The result says where the
// text is, and whether it is new.
// 0x0000000140085CA0
Inserted Texts_140085CA0::Emplace(const char* const& szKey, const char* const& szValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_140085CA0* pNew; pNew = new (operator_new_16(sizeof(Node_140085CA0))) Node_140085CA0(szKey, szValue);
    long long nSize0 = pNew->tPair.tKey.nSize;
    Node_140085CA0** ppBucket = BucketOf(sub_000000014005F960(pNew->tPair.tKey.pData, nSize0));
    Node_140085CA0** const ppLink = FindLink(ppBucket, pNew->tPair.tKey, nSize0);
    if (Node_140085CA0* const pOld = *ppLink)
    {
        pNew->~Node_140085CA0();
        sub_0000000140B3AC60()->Free(pNew);
            for (int nOnce = 1; nOnce; --nOnce) {}
        return Inserted(Iterator(pOld, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    const bool bMoved = sub_0000000140077410((Set_140077F70*)this);
    struct W_nCount_8 { unsigned long long v; }; W_nCount_8 w_nCount; w_nCount.v = nBuckets;
    Node_140085CA0** const ppFirst = ppBuckets;
    if (bMoved)
        ppBucket = &ppFirst[sub_000000014005F960(pNew->tPair.tKey.pData, pNew->tPair.tKey.nSize) & (w_nCount.v - 1)];
    return Inserted(Iterator(pNew, ppBucket, w_nCount.v + ppFirst), true);
}
