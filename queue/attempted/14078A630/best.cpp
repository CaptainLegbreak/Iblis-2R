// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_14078A630)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
// The two hooks are defined here, as the link saw them: only the function below sets them, so no store through a pointer can.
static AllocHook_14078A630 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
static Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14078A630(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_00000001405A5060() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline void Release()
    {
        if (Count()-- == 1)
        {
            Destroy(0);
            Free_14078A630(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

extern const char g_00000001416695D0[];   // 0x00000001416695D0

static __forceinline void Release_14077EC70(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd((long volatile*)&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Node_7EF8F0;
struct NodeRef_14077EC70
{
    Node_7EF8F0* pNode;
    NodeRef_14077EC70(Node_7EF8F0* pNodeIn) : pNode(pNodeIn) { if (pNode) _InterlockedIncrement((long volatile*)&((Shared_00000001405A5060*)pNode)->nRefs); }
    NodeRef_14077EC70(const NodeRef_14077EC70& other) : pNode(other.pNode) { if (pNode) _InterlockedIncrement((long volatile*)&((Shared_00000001405A5060*)pNode)->nRefs); }
    ~NodeRef_14077EC70() { Release_14077EC70((Shared_00000001405A5060*)pNode); }
};
void sub_000000014077EC70(Node_7EF8F0* pNode, NodeRef_14077EC70 tParent);   // 0x000000014077EC70

// A shared string; the length's top bit clear says the text is not inside.
struct String_1407897D0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    unsigned int nLength : 30;              // 0x10
    unsigned int nFlag30 : 1;
    unsigned int bHeap : 1;
    bool IsHeap() const { return ((const int*)this)[4] < 0; }
    char unk0x14[0x0C];                     // 0x14
    char aText[1];                          // 0x20
};
struct StringRef_1407897D0
{
    String_1407897D0* pString;

    StringRef_1407897D0(const StringRef_1407897D0& other) : pString(other.pString) { if (pString) _InterlockedIncrement(&pString->nRefs); }
    unsigned int Length() const { return pString ? pString->nLength : 0; }
    const char* Text() const
    {
        if (!pString)
            return nullptr;
        const char* pText = pString->aText;
        if (((const int*)pString)[4] < 0)
            pText = *(const char* const*)pText;
        return pText;
    }
};

struct NodeBase_1407897D0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    Shared_00000001405A5060* pPrevious;     // 0x10
    Shared_00000001405A5060* pNext;         // 0x18

    NodeBase_1407897D0()
    {
        nRefs = 0;
        nUnk0C = 0;
        pPrevious = nullptr;
        pNext = nullptr;
        pVtbl = g_00000001416695D0;
    }
};
struct Node_1407897D0 : NodeBase_1407897D0
{
    StringRef_1407897D0 tKey;               // 0x20
    unsigned int nHash;                     // 0x28
    StringRef_1407897D0 tValue;             // 0x30

    Node_1407897D0(const StringRef_1407897D0& tKeyIn, unsigned int nHashIn, const StringRef_1407897D0& tValueIn)
        : NodeBase_1407897D0(), tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn)
    {
    }
};
struct Map_1407897D0
{
    unsigned int nBuckets;                  // 0x00
    SharedRef_00000001405A5060* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10
    int nCount;                             // 0x14
};


// Adds a string pair to the map and returns its value's place; null when there is no memory for the node.
// 0x00000001407897D0
__declspec(noinline) StringRef_1407897D0* sub_00000001407897D0(Map_1407897D0* pMap, const StringRef_1407897D0& tKey, const StringRef_1407897D0& tValue)
{
    unsigned int nLength;
    const char* pText;
    if (String_1407897D0* pString = tKey.pString)
    {
        nLength = *(const volatile unsigned int*)((const char*)pString + 0x10) & 0x3FFFFFFF;   // non-original: volatile keeps this read apart from the flag's
        pText = pString->aText;
        if (pString->IsHeap())
            pText = *(const char* const*)pText;
    }
    else
    {
        nLength = 0;
        pText = nullptr;
    }
    unsigned int nHash = sub_00000001407762A0(pText, nLength, nLength);
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(sizeof(Node_1407897D0), 16, 0);
    else
        pMemory = sub_0000000140771E50(sizeof(Node_1407897D0), 16, 0);
    StringRef_1407897D0* pResult = nullptr;
    if (pMemory)
    {
        Node_1407897D0* pNode = new (pMemory) Node_1407897D0(tKey, nHash, tValue);
        NodeRef_14077EC70 tNode((Node_7EF8F0*)pNode);
        unsigned int nBucket = (pMap->nBuckets - 1) & nHash;
        if (nBucket < pMap->nFirst)
            pMap->nFirst = nBucket;
        if (pMap->pBuckets[nBucket].pShared)
            sub_000000014077EC70(tNode.pNode, (Node_7EF8F0*)pMap->pBuckets[nBucket].pShared);
        sub_00000001405AD780(&pMap->pBuckets[nBucket], (Shared_00000001405A5060*)tNode.pNode);
        ++pMap->nCount;
        pResult = &pNode->tValue;
    }
    return pResult;
}

struct Name_14078A630 { Shared_00000001405A5060* pText; };
struct Value_14078A630 { Shared_00000001405A5060* pText; };

struct Node_14078A630 : Shared_00000001405A5060
{
    Node_14078A630* pPrevious;              // 0x10
    Node_14078A630* pNext;                  // 0x18
    Name_14078A630 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_14078A630 tValue;                 // 0x30
};

__forceinline void* Allocate_14078A630(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct TableStart_14078A630 {};
struct Table_14078A630
{
    unsigned int nBuckets;                  // 0x00
    Node_14078A630** pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline void Insert(const Name_14078A630& tKey, const Value_14078A630& tValue)
    {
        sub_00000001407897D0((Map_1407897D0*)this, (const StringRef_1407897D0&)tKey, (const StringRef_1407897D0&)tValue);
    }
    __forceinline Table_14078A630() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) {}
    __forceinline explicit Table_14078A630(unsigned int nNew);
    __forceinline explicit Table_14078A630(TableStart_14078A630) : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) { Rehash(0x200); }
    __forceinline ~Table_14078A630();
    __forceinline void Rehash(unsigned int nNew);
};

struct Item_14078AEF0;

struct List_14078AEF0
{
    unsigned int nCount;                    // 0x00
    char pad04[0x4];
    Item_14078AEF0** ppItems;               // 0x08
    unsigned int n10;                       // 0x10
    unsigned int n14;                       // 0x14
};

void sub_000000014078AF50(Item_14078AEF0* pItem); // 0x000000014078AF50

// 0x000000014078AEF0
__declspec(noinline) void sub_000000014078AEF0(List_14078AEF0* pList)
{
    pList->n14 = 0;
    pList->n10 = pList->nCount;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        if (pList->ppItems[i])
            sub_000000014078AF50(pList->ppItems[i]);
        sub_00000001405AD780((SharedRef_00000001405A5060*)&pList->ppItems[i], nullptr);
    }
}

__forceinline Table_14078A630::Table_14078A630(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Node_14078A630**)Allocate_14078A630(nBuckets * sizeof(void*), 8);
    if (pBuckets)
    {
        memset(pBuckets, 0, nNew * sizeof(void*));
        nFirst = nBuckets;
    }
    else
        nBuckets = 0;
}
__forceinline Table_14078A630::~Table_14078A630()
{
    sub_000000014078AEF0((List_14078AEF0*)this);
    if (pBuckets)
        Free_14078A630(pBuckets);
}
__forceinline void Table_14078A630::Rehash(unsigned int nNew)
{
    Table_14078A630 tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_14078A630* p = pBuckets[i]; p; p = p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Node_14078A630** const pp = tNew.pBuckets;
    const unsigned int nF = tNew.nFirst;
    const unsigned int nC = tNew.nCount;
    tNew.nBuckets = nBuckets;
    tNew.pBuckets = pBuckets;
    tNew.nFirst = nFirst;
    const unsigned int nOwn = nCount;
    nCount = nC;
    tNew.nCount = nOwn;
    nBuckets = n;
    pBuckets = pp;
    nFirst = nF;
}

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A slot number; the shared invalid one means there is none.
struct Index_14078A630
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct ThreadSlot_140E59EF0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern bool g_0000000141CF8314;   // 0x0000000141CF8314
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0

// The calling thread's slot in the table of registered threads.
static __forceinline Index_14078A630 GetThreadSlot_14078A630()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_14078A630{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_14078A630*)&g_0000000141C48F60);
}

struct Map_14078AB00;
struct Object_14078A3F0;
typedef void (*Listener_14078A630)(Map_14078AB00* pObjects, Object_14078A3F0* pPack, int nEvent);
void sub_000000014078A3F0(Map_14078AB00* pObjects, Object_14078A3F0* pPack, int nEvent);   // 0x000000014078A3F0

struct Files_14078A630
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Listen(Listener_14078A630 pfnListener, void* pObject);   // 0x100
};
struct Registry_140EF5680
{
    Files_14078A630* pFiles;                // 0x00
};
extern Registry_140EF5680* g_0000000141CFAEB8;   // 0x0000000141CFAEB8

extern const char g_00000001416695D8[];   // 0x00000001416695D8

struct Lock_14078A630
{
    CRITICAL_SECTION tSection;

    __forceinline Lock_14078A630() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};
struct __declspec(novtable) SystemBase_14078A630
{
    virtual ~SystemBase_14078A630();
    virtual Registry_140EF5680* GetRegistry();   // 0x08

    Registry_140EF5680* pRegistry;          // 0x08

    __forceinline SystemBase_14078A630() { *(const void**)this = g_00000001416695D8; pRegistry = g_0000000141CFAEB8; }
};
// A table of texts by name with its lock, which listens to the changes of the sets of files.
struct __declspec(novtable) System_14078A630 : SystemBase_14078A630
{
    Table_14078A630 tTable;                 // 0x10
    Lock_14078A630 tLock;                   // 0x28
    bool b50;                               // 0x50
    int n54;                                // 0x54
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    Index_14078A630 tThread;                // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80

    System_14078A630();
};

// 0x000000014078A630
System_14078A630::System_14078A630()
    : tTable(TableStart_14078A630()), b50(false), n54(0), p58(nullptr), p60(nullptr), tThread{0xFFFFFFFF}, p70(nullptr), p78(nullptr), p80(nullptr)
{
    tThread = GetThreadSlot_14078A630();
    if (GetRegistry()->pFiles)
        GetRegistry()->pFiles->Listen(sub_000000014078A3F0, this);
}
