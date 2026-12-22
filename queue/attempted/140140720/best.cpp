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
struct AllocatorTable_140140720
{
    void* pSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
struct Hash_1405BBDA0;
bool sub_0000000140095600(Hash_1405BBDA0* pHash);   // 0x0000000140095600
struct Object_1400968E0;
Object_1400968E0* sub_00000001400968E0(Object_1400968E0* self, const Object_1400968E0* source);   // 0x00000001400968E0
struct Object_1400940E0;
void sub_00000001400940E0(Object_1400940E0* pThis);   // 0x00000001400940E0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct View_140140720
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140140720
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the text is not owned
    char aBuffer[16];                       // 0x18

    String_140140720(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
    ~String_140140720()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// A text kept in upper case.
struct Key_140140720 : String_140140720
{
    Key_140140720(const View_140140720& tText) : String_140140720(g_00000001415F6C40, 0)
    {
        sub_0000000140069E00(reinterpret_cast<String_140035890*>(this), tText.pData, { tText.nSize });
        for (char *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            *p = (char)toupper(*p);
    }
};
struct Value_140140720
{
    char aData[0x40];

    Value_140140720(const Value_140140720& tOther) { sub_00000001400968E0(reinterpret_cast<Object_1400968E0*>(this), reinterpret_cast<const Object_1400968E0*>(&tOther)); }
    ~Value_140140720() { sub_00000001400940E0(reinterpret_cast<Object_1400940E0*>(this)); }
};
struct Pair_140140720
{
    Key_140140720 tKey;                     // 0x00
    Value_140140720 tValue;                 // 0x28

    Pair_140140720(const View_140140720& tText, const Value_140140720& t) : tKey(tText), tValue(t) {}
};
struct Node_140140720
{
    Node_140140720* pNext;                  // 0x00
    Pair_140140720 tPair;                   // 0x08
};
struct Iterator_140140720
{
    Node_140140720* pNode;                  // 0x00
    Node_140140720** ppBucket;              // 0x08
    Node_140140720** ppEnd;                 // 0x10

    Iterator_140140720(Node_140140720* p, Node_140140720** ppAt, Node_140140720** ppLast) : pNode(p), ppBucket(ppAt), ppEnd(ppLast) {}
};
struct Result_140140720
{
    Iterator_140140720 tAt;                 // 0x00
    bool bInserted;                         // 0x18

    Result_140140720(const Iterator_140140720& t, bool b) : tAt(t), bInserted(b) {}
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

inline void* Allocate_140140720(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorTable_140140720**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, nAlignment);
}

struct Map_140140720
{
    unsigned long long nBucketCount;        // 0x00
    Node_140140720** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_140140720** GetBucket(const String_140140720& tKey) const
    {
        return &ppBuckets[sub_0000000140064860(tKey.pData, tKey.nSize) & (nBucketCount - 1)];
    }
    Result_140140720 sub_0000000140140720(const View_140140720& tText, const Value_140140720& tValue);
};

// The link that points at the node with the key, or the chain's last link when it has none.
__forceinline Node_140140720** FindLink(Node_140140720** ppLink, const String_140140720& tKey, unsigned long long nSize)
{
    Node_140140720* pNode = *ppLink;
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
// 0x0000000140140720
Result_140140720 Map_140140720::sub_0000000140140720(const View_140140720& tText, const Value_140140720& tValue)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorTable_140140720**>(pAllocator))->pfAllocate;
    Node_140140720* pNode = static_cast<Node_140140720*>(pfAllocate(pAllocator, sizeof(Node_140140720), 16));
    pNode->pNext = nullptr;
    struct { Pair_140140720* p; } tPlace = { &pNode->tPair };
    Pair_140140720* const& pPair = tPlace.p;
    new (pPair) Pair_140140720(tText, tValue);
    const unsigned long long nLength = pPair->tKey.nSize;
    Node_140140720** ppBucket = &ppBuckets[::sub_0000000140064860(pPair->tKey.pData, nLength) & (nBucketCount - 1)];
    Node_140140720** ppLink = FindLink(ppBucket, pPair->tKey, nLength);
    Node_140140720* pFound = *ppLink;
    if (pFound)
    {
        pPair->~Pair_140140720();
        sub_0000000140BB4BD0()->Free(pNode);
        return Result_140140720(Iterator_140140720(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    bool bGrown = sub_0000000140095600(reinterpret_cast<Hash_1405BBDA0*>(this));
    const unsigned long long n = nBucketCount;
    Node_140140720** pp = ppBuckets;
    if (bGrown)
        ppBucket = &pp[::sub_0000000140064860(pPair->tKey.pData, pPair->tKey.nSize) & (n - 1)];
    return Result_140140720(Iterator_140140720(pNode, ppBucket, pp + n), true);
}
