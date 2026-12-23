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

struct Entry_140695380
{
    String_140035890 tKey;                  // 0x00
    int nValue;                             // 0x28
};

struct BlzHashTable;
void sub_1406AA140(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001406AA140
// non-original: the map's ppBuckets (+0x08 of g_0000000142061C20) under a second name, read only. The original reads it twice:
// it is compared with zero at 0x000000014069566C and loaded again at 0x0000000140695688; under one name our compiler reads it once.
extern void* g_0000000142061C28;   // 0x0000000142061C28

// A chained hash map from names to values.
struct Map_140695380
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Entry_140695380 tEntry;             // 0x08

        __forceinline Node(const Entry_140695380& t) : pNext(nullptr), tEntry(t) {}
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
    __forceinline Map_140695380(std::initializer_list<Entry_140695380> tEntries)
    {
        fMaxLoadFactor = 1.0f;
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        unsigned long long nBuckets = nBucketCount;

        for (const Entry_140695380& tEntry : tEntries)
        {
            const unsigned long long nHash = sub_0000000140064860(tEntry.tKey.pData, tEntry.tKey.nSize);
            if (!g_0000000142061C28)
            {
                sub_1406AA140(nullptr, nBuckets);
                nBuckets = nBucketCount;
            }
            Node** ppNode = FindLink(&ppBuckets[nHash & (nBuckets - 1)], tEntry.tKey);
            if (*ppNode)
                continue;
            Node* pNode = new (Allocate(sizeof(Node), 16)) Node(tEntry);
            *ppNode = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                sub_1406AA140(nullptr, nBucketCount + nBucketCount);
            nBuckets = nBucketCount;
        }
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler takes the block behind a guard for one that hardly ever runs and lays it out at the end, in
// pieces, where the retail build's profile kept it in place. It knows the block by the header's plain name, so the two helpers
// stand in a namespace here. The object's destructor runs from the function handed to atexit, 0x00000001415B76A0, which only
// stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B76A0();   // 0x00000001415B76A0
extern int g_0000000142061428;   // 0x0000000142061428
extern char g_0000000142061C20[];   // 0x0000000142061C20

// The values by name, built on first use: run, showitems, standstill, force_moveand so on
// 0x0000000140695380
Map_140695380* sub_0000000140695380()
{
    if (g_0000000142061428 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000142061428);
        if (g_0000000142061428 == -1)
        {
            new (g_0000000142061C20) Map_140695380({
                { "run", 34 },
                { "showitems", 37 },
                { "standstill", 36 },
                { "force_move", 59 },
                { "zoom", 57 },
                { "automap", 7 },
                { "help", 6 },
                { "exitmenu", 56 },
                { "chat", 5 },
                { "toggle_renderer", 58 },
                { "hirelingscreen", 54 },
                { "skill1", 14 },
                { "skill8", 21 },
                { "belt1", 23 },
                { "belt2", 24 },
                { "belt3", 25 },
                { "belt4", 26 },
            });
            atexit(sub_00000001415B76A0);
            crt::_Init_thread_footer(&g_0000000142061428);
        }
    }
    return (Map_140695380*)g_0000000142061C20;
}
