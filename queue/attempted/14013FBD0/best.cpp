// Removes the entry with the given name, ignoring case (the keys are upper case). When it is the current one, the
// current name is cleared. Returns whether there was one.
#include <cctype>
#include <new>
#include <algorithm>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Text_14013FBD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline Text_14013FBD0(const char* szText, unsigned long long nLength) { sub_000000014005CDA0(this, szText, nLength); }
};

struct Node_14013FFA0;
struct Iterator_14013FFA0
{
    Node_14013FFA0* pNode;                  // 0x00
    Node_14013FFA0** ppBucket;              // 0x08
    Node_14013FFA0** ppEnd;                 // 0x10
};
struct Map_14013FFA0
{
    unsigned long long nBuckets;            // 0x00
    Node_14013FFA0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18

    Iterator_14013FFA0 Erase(const Iterator_14013FFA0& tWhere);   // 0x000000014013FFA0
};
struct Object_14013FBD0
{
    Map_14013FFA0 tMap;                     // 0x00
    String_140CA9E50 tCurrent;              // 0x20
};
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

static __forceinline int Compare(const String_140CA9E50& a, const String_140CA9E50& b)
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
static __forceinline bool Equals(const String_140CA9E50& a, const String_140CA9E50& b)
{
    return Compare(a, b) == 0;
}

// 0x000000014013FBD0
bool sub_000000014013FBD0(Object_14013FBD0* pObject, const String_140CA9E50* pName)
{
    union alignas(16) Scratch
    {
        Text_14013FBD0 tKey;
        Iterator_14013FFA0 tWhere;
        __forceinline Scratch() {}
    } tScratch;
    Iterator_14013FFA0 tFound;
    {
        Text_14013FBD0& tKey = tScratch.tKey;
        new (&tKey) Text_14013FBD0("", 0);
        sub_0000000140069E00(&tKey, pName->pData, pName->nSize);
        char* const pStart = tKey.pData;
        char* pEnd = pStart + tKey.nSize;
        for (char* p = pStart; p != pEnd; ++p)
            *p = (char)toupper(*p);
        unsigned long long nSize = tKey.nSize;
        char* pData = tKey.pData;
        const unsigned long long nBuckets = pObject->tMap.nBuckets;
        Node_14013FFA0** ppBuckets = pObject->tMap.ppBuckets;
        if (!ppBuckets)
        {
            tFound.pNode = nullptr;
            tFound.ppBucket = ppBuckets + nBuckets;
            tFound.ppEnd = ppBuckets + nBuckets;
        }
        else
        {
            Node_14013FFA0** ppBucket = &ppBuckets[sub_0000000140064860(pData, nSize) & (nBuckets - 1)];
            Node_14013FFA0* pNode = *(Node_14013FFA0**)sub_0000000140069FB0(0, (Node_140CA9E50**)ppBucket, (const String_140CA9E50*)&tKey);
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
            sub_0000000140BB4BD0()->Free(pData);
    }
    if (tFound.pNode)
    {
    new (&tScratch.tWhere) Iterator_14013FFA0(tFound);
    pObject->tMap.Erase(tScratch.tWhere);
    if (Equals(pObject->tCurrent, *pName))
        sub_0000000140069E00(&pObject->tCurrent, "", 0);
        return true;
    }
    return false;
}
