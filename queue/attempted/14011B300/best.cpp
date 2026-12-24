#include <cstring>
#include <ctype.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct AllocatorTable_14011B300
{
    void* pSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_000000014005F960(const char* pData, unsigned long long nSize);   // 0x000000014005F960
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70
struct Hash_14054D2D0;
bool sub_0000000140077410(Hash_14054D2D0* pHash);   // 0x0000000140077410
struct Object_140086290;
Object_140086290* sub_0000000140086290(Object_140086290* self, const Object_140086290* source);   // 0x0000000140086290
struct Object_140083490;
void sub_0000000140083490(Object_140083490* pThis);   // 0x0000000140083490
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct View_14011B300
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_14011B300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the text is not owned
    char aBuffer[16];                       // 0x18

    String_14011B300(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
    ~String_14011B300()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// A text kept in upper case.
struct Key_14011B300 : String_14011B300
{
    Key_14011B300(const View_14011B300& tText) : String_14011B300(g_0000000141568C30, 0)
    {
        sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(this), tText.pData, { tText.nSize });
        for (char *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            *p = (char)toupper(*p);
    }
};
struct Value_14011B300
{
    char aData[0x40];

    Value_14011B300(const Value_14011B300& tOther) { sub_0000000140086290(reinterpret_cast<Object_140086290*>(this), reinterpret_cast<const Object_140086290*>(&tOther)); }
    ~Value_14011B300() { sub_0000000140083490(reinterpret_cast<Object_140083490*>(this)); }
};
struct Pair_14011B300
{
    Key_14011B300 tKey;                     // 0x00
    Value_14011B300 tValue;                 // 0x28

    Pair_14011B300(const View_14011B300& tText, const Value_14011B300& t) : tKey(tText), tValue(t) {}
};
struct Node_14011B300
{
    Node_14011B300* pNext;                  // 0x00
    Pair_14011B300 tPair;                   // 0x08
};
struct Iterator_14011B300
{
    Node_14011B300* pNode;                  // 0x00
    Node_14011B300** ppBucket;              // 0x08
    Node_14011B300** ppEnd;                 // 0x10

    Iterator_14011B300(Node_14011B300* p, Node_14011B300** ppAt, Node_14011B300** ppLast) : pNode(p), ppBucket(ppAt), ppEnd(ppLast) {}
};
struct Result_14011B300
{
    Iterator_14011B300 tAt;                 // 0x00
    bool bInserted;                         // 0x18

    Result_14011B300(const Iterator_14011B300& t, bool b) : tAt(t), bInserted(b) {}
};

inline bool CompareText(const char* pLeft, const unsigned long long& nLeft, const char* pRight, const unsigned long long& nRight)
{
    const unsigned long long& nCompare = nRight < nLeft ? nRight : nLeft;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return false;
    }
    return (int)nLeft == (int)nRight;
}

inline void* Allocate_14011B300(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorTable_14011B300**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, nAlignment);
}

struct Map_14011B300
{
    unsigned long long nBucketCount;        // 0x00
    Node_14011B300** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14011B300** GetBucket(const String_14011B300& tKey) const
    {
        return &ppBuckets[sub_000000014005F960(tKey.pData, tKey.nSize) & (nBucketCount - 1)];
    }
    Result_14011B300 sub_000000014011B300(const View_14011B300& tText, const Value_14011B300& tValue);
};

// The link that points at the node with the key, or the chain's last link when it has none.
__forceinline Node_14011B300** FindLink(Node_14011B300** ppLink, const String_14011B300& tKey, unsigned long long nSize)
{
    Node_14011B300* pNode = *ppLink;
    while (pNode)
    {
        if (CompareText(tKey.pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize))
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}

// Makes a node from the text and the value and adds it, unless the map has the key already.
// 0x000000014011B300
Result_14011B300 Map_14011B300::sub_000000014011B300(const View_14011B300& tText, const Value_14011B300& tValue)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorTable_14011B300**>(pAllocator))->pfAllocate;
    Node_14011B300* pNode = static_cast<Node_14011B300*>(pfAllocate(pAllocator, sizeof(Node_14011B300), 16));
    pNode->pNext = nullptr;
    struct { Pair_14011B300* p; } tPlace = { &pNode->tPair };
    Pair_14011B300* const& pPair = tPlace.p;
    new (pPair) Pair_14011B300(tText, tValue);
    const unsigned long long nLength = pPair->tKey.nSize;
    Node_14011B300** ppBucket = &ppBuckets[::sub_000000014005F960(pPair->tKey.pData, nLength) & (nBucketCount - 1)];
    Node_14011B300** ppLink = FindLink(ppBucket, pPair->tKey, nLength);
    Node_14011B300* pFound = *ppLink;
    if (pFound)
    {
        pPair->~Pair_14011B300();
        sub_0000000140B3AC60()->Free(pNode);
        return Result_14011B300(Iterator_14011B300(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    bool bGrown = sub_0000000140077410(reinterpret_cast<Hash_14054D2D0*>(this));
    const unsigned long long n = nBucketCount;
    Node_14011B300** pp = ppBuckets;
    if (bGrown)
        ppBucket = &pp[::sub_000000014005F960(pPair->tKey.pData, pPair->tKey.nSize) & (n - 1)];
    return Result_14011B300(Iterator_14011B300(pNode, ppBucket, pp + n), true);
}
