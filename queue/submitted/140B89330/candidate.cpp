// iblis: std:c++17
#include <cstring>
#include <new>

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs this unit reads the allocator's slot into a register before the call, which a C++ virtual call does not give

__forceinline void* Allocate(unsigned long long nSize)
{
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    return pAllocator->pVTable->pfAlloc(pAllocator, nSize, 0x10);
}

__forceinline void Free(void* pMemory)
{
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVTable->pfFree(pAllocator, pMemory);
}

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    __forceinline String_1400357E0(const char* szText) { sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pText = pData;
            Free(pText);
        }
    }
};

// What goes into the cache: the name and its value.
struct Pair_140B89120
{
    const char* szName;             // 0x00
    const char* szValue;            // 0x08
};
struct StringPair_140B89330
{
    String_1400357E0 tKey;          // 0x00
    String_1400357E0 tValue;        // 0x28

    __forceinline StringPair_140B89330(const Pair_140B89120& t) : tKey(t.szName), tValue(t.szValue) {}
};

struct Entry_140B89120
{
    Entry_140B89120* pNext;         // 0x00
    StringPair_140B89330 tPair;     // 0x08

    __forceinline Entry_140B89120(const Pair_140B89120& t) : pNext(nullptr), tPair(t) {}
};

struct Set_140077F70;
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pData, unsigned long long nSize);   // 0x000000014005F960
// iblis: differs the original was built knowing that this function only reads the text; noalias says the same, and only when the address isn't a pointer
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        const int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

struct Iterator_140B89330
{
    Entry_140B89120* pNode;          // 0x00
    Entry_140B89120** ppBucket;      // 0x08
    Entry_140B89120** ppEnd;         // 0x10
    __forceinline Iterator_140B89330(Entry_140B89120* p, Entry_140B89120** pp, Entry_140B89120** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
// Where a name belongs: its bucket.
struct Place_140B89330
{
    Entry_140B89120** ppBucket;
};
// Where a name is, and whether it is new.
struct Result_140B89120
{
    Iterator_140B89330 it;          // 0x00
    bool bNew;                      // 0x18
    __forceinline Result_140B89120(const Iterator_140B89330& i, bool b) : it(i), bNew(b) {}
};

// A hash map from a name to a value, both texts.
struct Table_140B89090
{
    unsigned long long nBuckets;        // 0x00
    Entry_140B89120** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10
    float fMaxLoadFactor;               // 0x18

    static __forceinline Entry_140B89120** FindLink(Entry_140B89120** ppBucket, const String_1400357E0& tKey)
    {
        Entry_140B89120* pNode = *ppBucket;
        if (pNode)
        {
            const unsigned long long nSize = tKey.nSize;
            do
            {
                if (CompareText(tKey.pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
                    break;
                ppBucket = &pNode->pNext;
                pNode = pNode->pNext;
            } while (pNode);
        }

        return ppBucket;
    }
    __forceinline Entry_140B89120** Bucket(const String_1400357E0& tKey) const
    {
        return &ppBuckets[sub_000000014005F960((unsigned long long)tKey.pData, tKey.nSize) & (nBuckets - 1)];
    }
    Result_140B89120 sub_0000000140B89330(const Pair_140B89120& tPair);
};

// Adds a name with its value unless the name is there; gives back its place and whether it is new.
// 0x0000000140B89330
Result_140B89120 Table_140B89090::sub_0000000140B89330(const Pair_140B89120& tPair)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Place_140B89330 tPlace;
    tPlace.ppBucket = Bucket(tPair.szName);
    Entry_140B89120** ppBucket = tPlace.ppBucket;
    Entry_140B89120** ppLink = FindLink(ppBucket, tPair.szName);
    if (*ppLink)
        return Result_140B89120(Iterator_140B89330(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    Entry_140B89120* pNode = new (Allocate(sizeof(Entry_140B89120))) Entry_140B89120(tPair);
    *ppLink = pNode;
    ++nCount;
    if (sub_0000000140077410((Set_140077F70*)this))
        ppBucket = Bucket(tPair.szName);
    return Result_140B89120(Iterator_140B89330(pNode, ppBucket, ppBuckets + nBuckets), true);
}
