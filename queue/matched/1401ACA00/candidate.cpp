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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const String_1400357E0& tOther);
    ~String_1400357E0();   // 0x000000014005FB00
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960

__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)
{
    sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
}

// non-original: the constant references only steer which registers the compiler hands out.
inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long& nLeftSize = nLeft;
    unsigned long long nCompare = nRight >= nLeftSize ? nLeftSize : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeftSize - nRight);
}

struct Entry_1401ACA00
{
    String_1400357E0 tKey;                  // 0x00
    int nValue;                             // 0x28
};

struct BlzHashTable;
void sub_1401ADEB0(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001401ADEB0
// non-original: the map's ppBuckets (+0x08 of g_0000000141E9DB40) under a second name, read only. The original reads it twice:
// it is compared with zero at 0x00000001401EF36C and loaded again at 0x00000001401EF388; under one name our compiler reads it once.
extern void* g_0000000141E9DB48;   // 0x0000000141E9DB48

// A chained hash map from names to values.
struct Map_1401ACA00
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Entry_1401ACA00 tEntry;             // 0x08

        __forceinline Node(const Entry_1401ACA00& t) : pNext(nullptr), tEntry(t) {}
    };

    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    static __forceinline Node** FindLink(Node** ppBucket, const String_1400357E0& tKey)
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
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        return pfnAlloc(pAllocator, nBytes, nAlign);
    }
    __forceinline Map_1401ACA00(std::initializer_list<Entry_1401ACA00> tEntries)
    {
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
        unsigned long long nBuckets = nBucketCount;

        for (const Entry_1401ACA00& tEntry : tEntries)
        {
            const unsigned long long nHash = sub_000000014005F960(tEntry.tKey.pData, tEntry.tKey.nSize);
            if (!g_0000000141E9DB48)
            {
                sub_1401ADEB0(nullptr, nBuckets);
                nBuckets = nBucketCount;
            }
            Node** ppNode = FindLink(&ppBuckets[nHash & (nBuckets - 1)], tEntry.tKey);
            if (*ppNode)
                continue;
            Node* pNode = new (Allocate(sizeof(Node), 16)) Node(tEntry);
            *ppNode = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                sub_1401ADEB0(nullptr, nBucketCount + nBucketCount);
            nBuckets = nBucketCount;
        }
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler takes the block behind a guard for one that hardly ever runs and lays it out at the end, in
// pieces, where the retail build's profile kept it in place. It knows the block by the header's plain name, so the two helpers
// stand in a namespace here. The object's destructor runs from the function handed to atexit, 0x0000000141523870, which only
// stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141523870();   // 0x0000000141523870
extern int g_0000000141E9DB8C;   // 0x0000000141E9DB8C
extern char g_0000000141E9DB40[];   // 0x0000000141E9DB40

// The values by name, built on first use: inventory, character, skills_tree, vendorand so on
// 0x00000001401ACA00
Map_1401ACA00* sub_00000001401ACA00()
{
    if (g_0000000141E9DB8C > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000141E9DB8C);
        if (g_0000000141E9DB8C == -1)
        {
            new (g_0000000141E9DB40) Map_1401ACA00({
                { "inventory", 1 },
                { "character", 2 },
                { "skills_tree", 4 },
                { "vendor", 11 },
                { "imbue", 13 },
                { "quest_log", 14 },
                { "scroll_of_inifuss", 15 },
                { "waypoints", 19 },
                { "party", 21 },
                { "trade", 22 },
                { "stash", 24 },
                { "horadric_cube", 25 },
                { "hireling_inventory", 30 },
                { "pause", 9 },
            });
            atexit(sub_0000000141523870);
            crt::_Init_thread_footer(&g_0000000141E9DB8C);
        }
    }
    return (Map_1401ACA00*)g_0000000141E9DB40;
}
