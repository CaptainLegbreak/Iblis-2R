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
    const unsigned long long nRightSize = nRight;
    unsigned long long nCompare = nRightSize >= nLeftSize ? nLeftSize : nRightSize;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeftSize - nRightSize);
}

struct Entry_140060D80
{
    String_1400357E0 tKey;                  // 0x00
    int nValue;                             // 0x28
};

struct BlzHashTable;
void sub_140066250(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140066250
// non-original: the map's ppBuckets (+0x08 of g_0000000141E82928) under a second name, read only. The original reads it twice:
// it is compared with zero at 0x0000000140185BEC and loaded again at 0x0000000140185C07; under one name our compiler reads it once.
extern void* g_0000000141E82930;   // 0x0000000141E82930

// A chained hash map from names to values.
struct Map_140060D80
{
    struct Node
    {
        Node* pNext;                        // 0x00
        Entry_140060D80 tEntry;             // 0x08

        __forceinline Node(const Entry_140060D80& t) : pNext(nullptr), tEntry(t) {}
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
    template <class T>
    __forceinline Node* Find(const T& tKey) const
    {
        Node** ppAll = ppBuckets;
        if (!ppAll)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        Node** ppBucket = &ppAll[(nBucketCount - 1) & nHash];
        return *reinterpret_cast<Node**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), reinterpret_cast<const String_140C2E2D0*>(&tKey)));
    }

    __forceinline Map_140060D80(std::initializer_list<Entry_140060D80> tEntries)
    {
        fMaxLoadFactor = 1.0f;
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
        unsigned long long nBuckets = nBucketCount;

        for (const Entry_140060D80& tEntry : tEntries)
        {
            const unsigned long long nHash = sub_000000014005F960(tEntry.tKey.pData, tEntry.tKey.nSize);
            if (!g_0000000141E82930)
            {
                sub_140066250(nullptr, nBuckets);
                nBuckets = nBucketCount;
            }
            Node** ppNode = FindLink(&ppBuckets[nHash & (nBuckets - 1)], tEntry.tKey);
            if (*ppNode)
                continue;
            Node* pNode = new (Allocate(sizeof(Node), 16)) Node(tEntry);
            *ppNode = pNode;
            ++nSize;
            if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
                sub_140066250(nullptr, nBucketCount + nBucketCount);
            nBuckets = nBucketCount;
        }
    }
};

struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// A name for one lookup; its storage is freed in place here, where the map's own names are freed by a call.
struct Name_140060D80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline Name_140060D80(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, *szText ? strlen(szText) : 0);
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler takes the block behind a guard for one that hardly ever runs and lays it out at the end, in
// pieces, where the retail build's profile kept it in place. It knows the block by the header's plain name, so the two helpers
// stand in a namespace here. The object's destructor runs from the function handed to atexit, 0x000000014151EEC0, which only
// stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014151EEC0();   // 0x000000014151EEC0
extern int g_0000000141E82920;   // 0x0000000141E82920
extern char g_0000000141E82928[];   // 0x0000000141E82928

// What the program was started as: the value of the last known switch on the command line, -client (1) or -launcher (2), or 0.
// 0x0000000140060D80
int sub_0000000140060D80(int nArgs, const char** ppArgs)
{
    if (g_0000000141E82920 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000141E82920);
        if (g_0000000141E82920 == -1)
        {
            new (g_0000000141E82928) Map_140060D80({
                { "-client", 1 },
                { "-launcher", 2 },
            });
            atexit(sub_000000014151EEC0);
            crt::_Init_thread_footer(&g_0000000141E82920);
        }
    }
    Map_140060D80* pMap = reinterpret_cast<Map_140060D80*>(g_0000000141E82928);
    int nMode = 0;
    for (int i = 1; i < nArgs; ++i)
    {
        Name_140060D80 tName(ppArgs[i]);
        Map_140060D80::Node* pNode;
        Map_140060D80::Node** ppAll = pMap->ppBuckets;
        char* pText = tName.pData;
        if (!ppAll)
            pNode = nullptr;
        else
        {
            const unsigned long long nHash = sub_000000014005F960(pText, tName.nSize);
            Map_140060D80::Node** ppBucket = &ppAll[(pMap->nBucketCount - 1) & nHash];
            pNode = *reinterpret_cast<Map_140060D80::Node**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), reinterpret_cast<const String_140C2E2D0*>(&tName)));
        }
        if (!(tName.nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pText);
        if (pNode)
            nMode = pNode->tEntry.nValue;
    }
    return nMode;
}
