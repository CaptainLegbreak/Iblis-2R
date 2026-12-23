#include <cstring>
#include <new>
#include <initializer_list>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const String_140035890& tOther);
    ~String_140035890();   // 0x0000000140064A00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__declspec(noalias) unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860

__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
}

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
inline int Compare(StringView tFirst, StringView tSecond)
{
    int nResult = 0;
    const unsigned long long nCount = tSecond.nSize < tFirst.nSize ? tSecond.nSize : tFirst.nSize;
    if (nCount)
        nResult = memcmp(tFirst.pData, tSecond.pData, nCount);
    if (nResult == 0)
        nResult = static_cast<int>(tFirst.nSize) - static_cast<int>(tSecond.nSize);
    return nResult;
}

struct Entry_1404E00F0
{
    String_140035890 tKey;                  // 0x00
    int nValue;                             // 0x28
};

struct BlzHashTable;
void sub_1404E1FB0(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001404E1FB0

// A chained hash map from names to values.
struct Map_1404E00F0
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Entry_1404E00F0 tEntry;             // 0x08

        __forceinline Node(const Entry_1404E00F0& t) : pNext(nullptr), tEntry(t) {}
    };

    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_1404E00F0(std::initializer_list<Entry_1404E00F0> tEntries) : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f)
    {
        for (const Entry_1404E00F0& tEntry : tEntries)
            Insert(tEntry);
    }
    ~Map_1404E00F0();   // 0x0000000140069240

    __forceinline Node** Find(const String_140035890& tKey)
    {
        const unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        if (!ppBuckets)
            Rehash(nBucketCount);
        Node** ppNode = &ppBuckets[nHash & (nBucketCount - 1)];
        const StringView tView = { tKey.pData, tKey.nSize };
        for (Node* pNode = *ppNode; pNode; pNode = pNode->pNext)
        {
            if (Compare(tView, StringView{ pNode->tEntry.tKey.pData, pNode->tEntry.tKey.nSize }) == 0)
                break;
            ppNode = &pNode->pNext;
        }
        return ppNode;
    }
    __forceinline void Insert(const Entry_1404E00F0& tEntry)
    {
        Node** ppNode = Find(tEntry.tKey);
        if (*ppNode)
            return;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        Node* pNode = new (pfnAlloc(pAllocator, sizeof(Node), 16)) Node(tEntry);
        *ppNode = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            Rehash(nBucketCount * 2);
    }
    __forceinline void Rehash(unsigned long long nBuckets) { sub_1404E1FB0(nullptr, nBuckets); }
};

// The armour weights' values by name, built on first use.
// 0x00000001404E00F0
Map_1404E00F0* sub_00000001404E00F0()
{
    static Map_1404E00F0 s_tMap = {
        { "Undefined", 0 },
        { "Light", 1 },
        { "Medium", 2 },
        { "Heavy", 3 },
    };
    return &s_tMap;
}
