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
    ~String_140035890();   // 0x00000001401EF550
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860

__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
}

// non-original: the constant references only steer which registers the compiler hands out.
inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const char* const& pRightText = pRight;
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRightText, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

struct Entry_1406BA5A0
{
    String_140035890 tKey;                  // 0x00
    int nValue;                             // 0x28
};

struct BlzHashTable;
void sub_1406BB820(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001406BB820
extern void* g_0000000142064390;   // 0x0000000142064390

// A chained hash map from names to values.
struct Map_1406BA5A0
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Entry_1406BA5A0 tEntry;             // 0x08

        __forceinline Node(const Entry_1406BA5A0& t) : pNext(nullptr), tEntry(t) {}
    };

    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    static __forceinline Node** FindLink(Node** ppBucket, const String_140035890& tKey)
    {
        Node* pNode = *ppBucket;
        if (pNode)
        {
            const unsigned long long nLength = tKey.nSize;
            const char* pData = tKey.pData;
            do
            {
                if (CompareText(pData, nLength, pNode->tEntry.tKey.pData, pNode->tEntry.tKey.nSize) == 0)
                    break;
                ppBucket = &pNode->pNext;
                pNode = pNode->pNext;
            } while (pNode);
        }
        return ppBucket;
    }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlign)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        return pfnAlloc(pAllocator, nBytes, nAlign);
    }
    __forceinline Map_1406BA5A0(std::initializer_list<Entry_1406BA5A0> tEntries)
    {
        fMaxLoadFactor = 1.0f;
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        unsigned long long nBuckets = nBucketCount;

        for (const Entry_1406BA5A0& tEntry : tEntries)
        {
            const unsigned long long nHash = sub_0000000140064860(tEntry.tKey.pData, tEntry.tKey.nSize);
            if (!g_0000000142064390)
            {
                sub_1406BB820(nullptr, nBuckets);
                nBuckets = nBucketCount;
            }
            Node** ppNode = FindLink(&ppBuckets[nHash & (nBuckets - 1)], tEntry.tKey);
            if (*ppNode)
                continue;
            Node* pNode = new (Allocate(sizeof(Node), 16)) Node(tEntry);
            *ppNode = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                sub_1406BB820(nullptr, nBucketCount + nBucketCount);
            nBuckets = nBucketCount;
        }
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: a function-local static's guard, spelled out. Under its plain name the compiler takes the header call for the
// start of a block that hardly ever runs and lays the block out at the end, in pieces; the retail build's profile kept it in place.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B8660();   // 0x00000001415B8660
extern int g_0000000142064438;   // 0x0000000142064438
extern char g_0000000142064388[];   // 0x0000000142064388

// The values by name, built on first use: top, center, bottom, fit.
// 0x00000001406BA5A0
Map_1406BA5A0* sub_00000001406BA5A0()
{
    if (g_0000000142064438 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000142064438);
        if (g_0000000142064438 == -1)
        {
            new (g_0000000142064388) Map_1406BA5A0({
                { "top", 0 },
                { "center", 1 },
                { "bottom", 2 },
                { "fit", 3 },
            });
            atexit(sub_00000001415B8660);
            crt::_Init_thread_footer(&g_0000000142064438);
        }
    }
    return (Map_1406BA5A0*)g_0000000142064388;
}
