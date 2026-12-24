// Removes the entry with the given name, ignoring case (the keys are upper case). When it is the current one, the
// current name is cleared. Returns whether there was one.
#include <cctype>
#include <new>
#include <algorithm>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Text_14011A790
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline Text_14011A790(const char* szText, unsigned long long nLength) { sub_000000014005CDB0(this, szText, nLength); }
};

struct Node_14011AB80;
struct Iterator_14011AB80
{
    Node_14011AB80* pNode;                  // 0x00
    Node_14011AB80** ppBucket;              // 0x08
    Node_14011AB80** ppEnd;                 // 0x10
};
struct Map_14011AB80
{
    unsigned long long nBuckets;            // 0x00
    Node_14011AB80** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18

    Iterator_14011AB80 Erase(const Iterator_14011AB80& tWhere);   // 0x000000014011AB80
};
struct Object_14011A790
{
    Map_14011AB80 tMap;                     // 0x00
    String_140C2E2D0 tCurrent;              // 0x20
};
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

static __forceinline int Compare(const String_140C2E2D0& a, const String_140C2E2D0& b)
{
    const unsigned long long nB = b.nSize;
    const unsigned long long nA = a.nSize;
    const unsigned long long nCommon = nB >= nA ? nA : nB;
    if (nCommon)
    {
        const int nResult = memcmp(a.pData, b.pData, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nA - (int)nB;
}
static __forceinline bool Equals(const String_140C2E2D0& a, const String_140C2E2D0& b)
{
    return Compare(a, b) == 0;
}

// 0x000000014011A790
bool sub_000000014011A790(Object_14011A790* pObject, const String_140C2E2D0* pName)
{
    union alignas(16) Scratch
    {
        Text_14011A790 tKey;
        Iterator_14011AB80 tWhere;
        __forceinline Scratch() {}
    } tScratch;
    Iterator_14011AB80 tFound;
    {
        Text_14011A790& tKey = tScratch.tKey;
        new (&tKey) Text_14011A790("", 0);
        sub_00000001400648B0(&tKey, pName->pData, pName->nSize);
        char* const pStart = tKey.pData;
        char* pEnd = pStart + tKey.nSize;
        for (char* p = pStart; p != pEnd; ++p)
            *p = (char)toupper(*p);
        unsigned long long nSize = tKey.nSize;
        char* pData = tKey.pData;
        const unsigned long long nBuckets = pObject->tMap.nBuckets;
        Node_14011AB80** ppBuckets = pObject->tMap.ppBuckets;
        if (!ppBuckets)
        {
            tFound.pNode = nullptr;
            tFound.ppBucket = ppBuckets + nBuckets;
            tFound.ppEnd = ppBuckets + nBuckets;
        }
        else
        {
            Node_14011AB80** ppBucket = &ppBuckets[sub_000000014005F960(pData, nSize) & (nBuckets - 1)];
            Node_14011AB80* pNode = *(Node_14011AB80**)sub_0000000140064A60(0, (Node_140C2E2D0**)ppBucket, (const String_140C2E2D0*)&tKey);
            if (!pNode)
            {
                _ReadWriteBarrier();
                ppBucket = ppBuckets + nBuckets;
            }
            tFound.pNode = pNode;
            tFound.ppBucket = ppBucket;
            tFound.ppEnd = ppBuckets + nBuckets;
        }
        if (tKey.nCapacity >= 0)
            sub_0000000140B3AC60()->Free(pData);
    }
    if (tFound.pNode)
    {
    new (&tScratch.tWhere) Iterator_14011AB80(tFound);
    pObject->tMap.Erase(tScratch.tWhere);
    if (Equals(pObject->tCurrent, *pName))
        sub_00000001400648B0(&pObject->tCurrent, "", 0);
        return true;
    }
    return false;
}
