// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407FB750)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
// The two hooks are defined here, as the link saw them: only the function below sets them, so no store through a pointer can.
static AllocHook_1407FB750 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
static Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407FB750(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_0000000140614050() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline void Release()
    {
        if (Count()-- == 1)
        {
            Destroy(0);
            Free_1407FB750(this);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0

extern const char g_00000001417566F8[];   // 0x00000001417566F8

static __forceinline void Release_1407EFD90(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd((long volatile*)&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Node_7EF8F0;
struct NodeRef_1407EFD90
{
    Node_7EF8F0* pNode;
    NodeRef_1407EFD90(Node_7EF8F0* pNodeIn) : pNode(pNodeIn) { if (pNode) _InterlockedIncrement((long volatile*)&((Shared_0000000140614050*)pNode)->nRefs); }
    NodeRef_1407EFD90(const NodeRef_1407EFD90& other) : pNode(other.pNode) { if (pNode) _InterlockedIncrement((long volatile*)&((Shared_0000000140614050*)pNode)->nRefs); }
    ~NodeRef_1407EFD90() { Release_1407EFD90((Shared_0000000140614050*)pNode); }
};
void sub_00000001407EFD90(Node_7EF8F0* pNode, NodeRef_1407EFD90 tParent);   // 0x00000001407EFD90

// A shared string; the length's top bit clear says the text is not inside.
struct String_1407FA8F0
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
struct StringRef_1407FA8F0
{
    String_1407FA8F0* pString;

    StringRef_1407FA8F0(const StringRef_1407FA8F0& other) : pString(other.pString) { if (pString) _InterlockedIncrement(&pString->nRefs); }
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

struct NodeBase_1407FA8F0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    Shared_0000000140614050* pPrevious;     // 0x10
    Shared_0000000140614050* pNext;         // 0x18

    NodeBase_1407FA8F0()
    {
        nRefs = 0;
        nUnk0C = 0;
        pPrevious = nullptr;
        pNext = nullptr;
        pVtbl = g_00000001417566F8;
    }
};
struct Node_1407FA8F0 : NodeBase_1407FA8F0
{
    StringRef_1407FA8F0 tKey;               // 0x20
    unsigned int nHash;                     // 0x28
    StringRef_1407FA8F0 tValue;             // 0x30

    Node_1407FA8F0(const StringRef_1407FA8F0& tKeyIn, unsigned int nHashIn, const StringRef_1407FA8F0& tValueIn)
        : NodeBase_1407FA8F0(), tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn)
    {
    }
};
struct Map_1407FA8F0
{
    unsigned int nBuckets;                  // 0x00
    SharedRef_0000000140614050* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10
    int nCount;                             // 0x14
};


// Adds a string pair to the map and returns its value's place; null when there is no memory for the node.
// 0x00000001407FA8F0
__declspec(noinline) StringRef_1407FA8F0* sub_00000001407FA8F0(Map_1407FA8F0* pMap, const StringRef_1407FA8F0& tKey, const StringRef_1407FA8F0& tValue)
{
    unsigned int nLength;
    const char* pText;
    if (String_1407FA8F0* pString = tKey.pString)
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
    unsigned int nHash = sub_00000001407E73C0(pText, nLength, nLength);
    void* pMemory;
    if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(sizeof(Node_1407FA8F0), 16, 0);
    else
        pMemory = sub_00000001407E2F70(sizeof(Node_1407FA8F0), 16, 0);
    StringRef_1407FA8F0* pResult = nullptr;
    if (pMemory)
    {
        Node_1407FA8F0* pNode = new (pMemory) Node_1407FA8F0(tKey, nHash, tValue);
        NodeRef_1407EFD90 tNode((Node_7EF8F0*)pNode);
        unsigned int nBucket = (pMap->nBuckets - 1) & nHash;
        if (nBucket < pMap->nFirst)
            pMap->nFirst = nBucket;
        if (pMap->pBuckets[nBucket].pShared)
            sub_00000001407EFD90(tNode.pNode, (Node_7EF8F0*)pMap->pBuckets[nBucket].pShared);
        sub_000000014061D0E0(&pMap->pBuckets[nBucket], (Shared_0000000140614050*)tNode.pNode);
        ++pMap->nCount;
        pResult = &pNode->tValue;
    }
    return pResult;
}

struct Name_1407FB750 { Shared_0000000140614050* pText; };
struct Value_1407FB750 { Shared_0000000140614050* pText; };

struct Node_1407FB750 : Shared_0000000140614050
{
    Node_1407FB750* pPrevious;              // 0x10
    Node_1407FB750* pNext;                  // 0x18
    Name_1407FB750 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_1407FB750 tValue;                 // 0x30
};

__forceinline void* Allocate_1407FB750(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct TableStart_1407FB750 {};
struct Table_1407FB750
{
    unsigned int nBuckets;                  // 0x00
    Node_1407FB750** pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline void Insert(const Name_1407FB750& tKey, const Value_1407FB750& tValue)
    {
        sub_00000001407FA8F0((Map_1407FA8F0*)this, (const StringRef_1407FA8F0&)tKey, (const StringRef_1407FA8F0&)tValue);
    }
    __forceinline Table_1407FB750() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) {}
    __forceinline explicit Table_1407FB750(unsigned int nNew);
    __forceinline explicit Table_1407FB750(TableStart_1407FB750) : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) { Rehash(0x200); }
    __forceinline ~Table_1407FB750();
    __forceinline void Rehash(unsigned int nNew);
};

struct Item_1407FC010;

struct List_1407FC010
{
    unsigned int nCount;                    // 0x00
    char pad04[0x4];
    Item_1407FC010** ppItems;               // 0x08
    unsigned int n10;                       // 0x10
    unsigned int n14;                       // 0x14
};

void sub_00000001407FC070(Item_1407FC010* pItem); // 0x00000001407FC070

// 0x00000001407FC010
__declspec(noinline) void sub_00000001407FC010(List_1407FC010* pList)
{
    pList->n14 = 0;
    pList->n10 = pList->nCount;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        if (pList->ppItems[i])
            sub_00000001407FC070(pList->ppItems[i]);
        sub_000000014061D0E0((SharedRef_0000000140614050*)&pList->ppItems[i], nullptr);
    }
}

__forceinline Table_1407FB750::Table_1407FB750(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Node_1407FB750**)Allocate_1407FB750(nBuckets * sizeof(void*), 8);
    if (pBuckets)
    {
        memset(pBuckets, 0, nNew * sizeof(void*));
        nFirst = nBuckets;
    }
    else
        nBuckets = 0;
}
__forceinline Table_1407FB750::~Table_1407FB750()
{
    sub_00000001407FC010((List_1407FC010*)this);
    if (pBuckets)
        Free_1407FB750(pBuckets);
}
__forceinline void Table_1407FB750::Rehash(unsigned int nNew)
{
    Table_1407FB750 tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_1407FB750* p = pBuckets[i]; p; p = p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Node_1407FB750** const pp = tNew.pBuckets;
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
struct Index_1407FB750
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140

struct ThreadSlot_140EDE1C0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern ThreadSlot_140EDE1C0* g_0000000141E2A280;   // 0x0000000141E2A280

// The calling thread's slot in the table of registered threads.
static __forceinline Index_1407FB750 GetThreadSlot_1407FB750()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141E2A280[i].nThreadId == nThreadId)
                return Index_1407FB750{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_1407FB750*)&g_0000000141D38140);
}

struct Map_1407FBC20;
struct Object_1407FB510;
typedef void (*Listener_1407FB750)(Map_1407FBC20* pObjects, Object_1407FB510* pPack, int nEvent);
void sub_00000001407FB510(Map_1407FBC20* pObjects, Object_1407FB510* pPack, int nEvent);   // 0x00000001407FB510

struct Files_1407FB750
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
    virtual void Listen(Listener_1407FB750 pfnListener, void* pObject);   // 0x100
};
struct Registry_140F799B0
{
    Files_1407FB750* pFiles;                // 0x00
};
extern Registry_140F799B0* g_0000000141DEA0C0;   // 0x0000000141DEA0C0

extern const char g_0000000141756700[];   // 0x0000000141756700

struct Lock_1407FB750
{
    CRITICAL_SECTION tSection;

    __forceinline Lock_1407FB750() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};
struct __declspec(novtable) SystemBase_1407FB750
{
    virtual ~SystemBase_1407FB750();
    virtual Registry_140F799B0* GetRegistry();   // 0x08

    Registry_140F799B0* pRegistry;          // 0x08

    __forceinline SystemBase_1407FB750() { *(const void**)this = g_0000000141756700; pRegistry = g_0000000141DEA0C0; }
};
// A table of texts by name with its lock, which listens to the changes of the sets of files.
struct __declspec(novtable) System_1407FB750 : SystemBase_1407FB750
{
    Table_1407FB750 tTable;                 // 0x10
    Lock_1407FB750 tLock;                   // 0x28
    bool b50;                               // 0x50
    int n54;                                // 0x54
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    Index_1407FB750 tThread;                // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80

    System_1407FB750();
};

// 0x00000001407FB750
System_1407FB750::System_1407FB750()
    : tTable(TableStart_1407FB750()), b50(false), n54(0), p58(nullptr), p60(nullptr), tThread{0xFFFFFFFF}, p70(nullptr), p78(nullptr), p80(nullptr)
{
    tThread = GetThreadSlot_1407FB750();
    if (GetRegistry()->pFiles)
        GetRegistry()->pFiles->Listen(sub_00000001407FB510, this);
}
