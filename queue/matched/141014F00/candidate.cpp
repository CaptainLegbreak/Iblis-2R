// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

typedef void* (*AllocHook_140EB7D00)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
// The two hooks are defined here, as the link saw them: only the function below sets them, so no store through a pointer can.
static AllocHook_140EB7D00 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
static Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EB9A20(void* p)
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
            Free_140EB9A20(this);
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

// Holds a counted object.
template <class T>
struct Ref_140EB9A20
{
    T* pShared;                             // 0x00

    __forceinline Ref_140EB9A20() : pShared(nullptr) {}
    __forceinline Ref_140EB9A20(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140EB9A20(const Ref_140EB9A20& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140EB9A20()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_140EB9A20& t)
    {
        if (t.pShared == pShared)
            return;
        if (t.pShared)
            t.pShared->AddRef();
        T* const pOld = pShared;
        pShared = t.pShared;
        if (pOld)
            pOld->Release();
    }
};

// The characters of a shared text.
struct Text_140EB9A20 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        if (nLength < 0)
            return *(const char* const*)aText;
        return aText;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
};
struct Name_140EB9A20
{
    Ref_140EB9A20<Text_140EB9A20> tText;

    __forceinline const char* Data() const { const Text_140EB9A20* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_140EB9A20* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_140EB9A20
{
    Ref_140EB9A20<Shared_00000001405A5060> tObject;   // 0x00
    unsigned int n8;                        // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140EB9A20 : Shared_00000001405A5060
{
    Link_140EB9A20* pPrevious;              // 0x10
    Link_140EB9A20* pNext;                  // 0x18

    __forceinline Link_140EB9A20() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
void sub_000000014077E7D0(Node_7EF8F0* p);   // 0x000000014077E7D0
struct __declspec(novtable) NodeBase_140EB9A20 : Link_140EB9A20
{
    __forceinline NodeBase_140EB9A20() { *(const void**)this = g_00000001416695D0; }
};
struct __declspec(novtable) Node_140EB9A20 : NodeBase_140EB9A20
{
    Name_140EB9A20 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140EB9A20 tValue;                 // 0x30

    __forceinline Node_140EB9A20(const Name_140EB9A20& tKeyIn, unsigned int nHashIn, const Value_140EB9A20& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140EB9A20(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Table_140EB9A20
{
    unsigned int nBuckets;                  // 0x00
    Ref_140EB9A20<Link_140EB9A20>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __declspec(noinline) Value_140EB9A20* Insert(const Name_140EB9A20& tKey, const Value_140EB9A20& tValue);
    __forceinline Table_140EB9A20() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) {}
    __forceinline explicit Table_140EB9A20(unsigned int nNew);
    __forceinline ~Table_140EB9A20();
    __forceinline void Rehash(unsigned int nNew);
};

__forceinline unsigned int HashOf_140EB9A20(const char* pText, unsigned int nLength) { return sub_00000001407762A0(pText, nLength, nLength); }

__forceinline void Set_140EB9A20(Link_140EB9A20** ppLink, Link_140EB9A20* p) { sub_00000001405AD780((SharedRef_00000001405A5060*)ppLink, p); }
// Puts pNode behind tAfter.
__forceinline void InsertAfter_140EB9A20(Link_140EB9A20* pNode, Ref_140EB9A20<Link_140EB9A20> tAfter)
{
    sub_000000014077E7D0((Node_7EF8F0*)pNode);
    Set_140EB9A20(&pNode->pNext, tAfter.pShared->pNext);
    if (pNode->pNext)
        Set_140EB9A20(&pNode->pNext->pPrevious, pNode);
    ((Ref_140EB9A20<Link_140EB9A20>&)pNode->pPrevious).Assign(tAfter);
    Set_140EB9A20(&pNode->pPrevious->pNext, pNode);
}

// Adds a value under a name; null when there is no memory for it.
// 0x0000000140EB9A20
Value_140EB9A20* Table_140EB9A20::Insert(const Name_140EB9A20& tKey, const Value_140EB9A20& tValue)
{
    const unsigned int nHash = HashOf_140EB9A20(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_140EB9A20(sizeof(Node_140EB9A20), 0x10);
    const Ref_140EB9A20<Node_140EB9A20> tNode(pMemory ? new (pMemory) Node_140EB9A20(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        InsertAfter_140EB9A20(tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_140EB9A20<Link_140EB9A20>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}

struct Item_14078AEF0;
void sub_000000014078AF50(Item_14078AEF0* p);   // 0x000000014078AF50
// Empties a table, whose first bucket in use becomes the end.
// 0x000000014078C610
static __declspec(noinline) void sub_000000014078C610(Table_140EB9A20* pTable)
{
    pTable->nCount = 0;
    pTable->nFirst = pTable->nBuckets;
    for (unsigned int i = 0; i < pTable->nBuckets; ++i)
    {
        if (pTable->pBuckets[i].pShared)
            sub_000000014078AF50((Item_14078AEF0*)pTable->pBuckets[i].pShared);
        pTable->pBuckets[i].Assign(nullptr);
    }
}

__forceinline Table_140EB9A20::Table_140EB9A20(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Ref_140EB9A20<Link_140EB9A20>*)Allocate_140EB9A20(nBuckets * sizeof(void*), 8);
    if (pBuckets)
    {
        memset(pBuckets, 0, nNew * sizeof(void*));
        nFirst = nBuckets;
    }
    else
        nBuckets = 0;
}
__forceinline Table_140EB9A20::~Table_140EB9A20()
{
    sub_000000014078C610(this);
    if (pBuckets)
        Free_140EB9A20(pBuckets);
}
__forceinline void Table_140EB9A20::Rehash(unsigned int nNew)
{
    Table_140EB9A20 tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_140EB9A20* p = (Node_140EB9A20*)pBuckets[i].pShared; p; p = (Node_140EB9A20*)p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Ref_140EB9A20<Link_140EB9A20>* const pp = tNew.pBuckets;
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
extern const char g_00000001416CF9F0[];   // 0x00000001416CF9F0

extern "C" void _mm_mfence(void);

struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis, SharedLock_1408CD130* pLock);   // 0x00000001408CD130

struct SpinGuard_141014F00
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_141014F00(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)(void*)p); }
    __forceinline ~SpinGuard_141014F00()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
struct Array_140E8AF90;
struct Index_140E8AF90;
struct Delegate_140E8AF90;
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90

// A bound call: an object and the function to call with it.
struct Delegate_141014F00
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_141014F00
{
    Delegate_141014F00* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline void Add(void* pObject, void (*pfnCall)())
    {
        Delegate_141014F00 t = { pObject, pfnCall };
        SpinGuard_141014F00 tGuard(&nLock);
        int nIndex;
        sub_0000000140E8AF90((Array_140E8AF90*)this, (Index_140E8AF90*)&nIndex, (const Delegate_140E8AF90*)&t);
    }
};
struct Event_140F24540;
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178
void sub_0000000141015D80();   // 0x0000000141015D80

struct Lock_141014F00
{
    CRITICAL_SECTION tSection;

    __forceinline Lock_141014F00() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};
struct RegistryBase_141014F00
{
    const void* pVtbl;                      // 0x00

    __forceinline RegistryBase_141014F00() : pVtbl(g_00000001416CF9F0) {}
};
// A registry of named objects with its lock.
struct Registry_141014F00 : RegistryBase_141014F00
{
    Lock_141014F00 tLock;                   // 0x08
    Table_140EB9A20 tTable;                 // 0x30

    Registry_141014F00();
};

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct SystemInfo_140B4EE90
{
    unsigned short wProcessorArchitecture;  // 0x00
    unsigned short wReserved;               // 0x02
    unsigned long dwPageSize;               // 0x04
    void* lpMinimumApplicationAddress;      // 0x08
    void* lpMaximumApplicationAddress;      // 0x10
    unsigned long long dwActiveProcessorMask; // 0x18
    unsigned long dwNumberOfProcessors;     // 0x20
    unsigned long dwProcessorType;          // 0x24
    unsigned long dwAllocationGranularity;  // 0x28
    unsigned short wProcessorLevel;         // 0x2C
    unsigned short wProcessorRevision;      // 0x2E
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo_140B4EE90*);
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, unsigned long long dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned long long dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);

typedef void* (*Realloc_0000000140FBD9C0)(void*, unsigned long long, unsigned long long, int);
typedef void* (*Alloc_140775150)(unsigned long long, unsigned long long, int);
typedef void (*Hook20_140775150)(void*, void*, int, int);
typedef void (*Free_140775150)(void*, int);
typedef void* (*SysAlloc_140775150)(unsigned long long, int);
typedef void (*SysFree_140775150)(void*);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
extern Hook20_140775150 g_0000000141CF8058;   // 0x0000000141CF8058
extern SysAlloc_140775150 g_00000001418A8128;   // 0x00000001418A8128
extern void* g_00000001418A7B48;   // 0x00000001418A7B48
extern SysFree_140775150 gpfn_00000001418A81B8;   // 0x00000001418A81B8
extern volatile long g_0000000141D3AF58;   // 0x0000000141D3AF58
extern volatile long g_0000000141D3AF5C;   // 0x0000000141D3AF5C
extern volatile long g_0000000141D3AF60;   // 0x0000000141D3AF60
extern volatile long g_0000000141D3AF64;   // 0x0000000141D3AF64
extern volatile long g_0000000141D3AF68;   // 0x0000000141D3AF68
extern volatile long g_0000000141D3AF6C;   // 0x0000000141D3AF6C
extern unsigned int g_0000000141E0CD80;   // 0x0000000141E0CD80
extern unsigned int g_0000000141E0AECC;   // 0x0000000141E0AECC

// The memory hooks the game hands to the allocator at start-up.
struct MemoryHooks_140775150
{
    void* pUnknown00;                       // 0x00
    SysAlloc_140775150 pAlloc;              // 0x08
    void* pRealloc;                         // 0x10
    SysFree_140775150 pFree;                // 0x18
    Hook20_140775150 pHook20;               // 0x20
    Alloc_140775150 pAlloc28;               // 0x28
    Realloc_0000000140FBD9C0 pRealloc30;           // 0x30
    Free_140775150 pFree38;                 // 0x38
};

// Installs the memory hooks, resets the allocator's counters, works out the page size (rounded up to a power of two)
// and checks whether a page can be made executable.
// 0x0000000140775150
bool sub_0000000140775150(void* pUnused, const MemoryHooks_140775150* pHooks)
{
    g_0000000141CF8060 = pHooks->pAlloc28;
    g_0000000141CF8050 = pHooks->pRealloc30;
    g_0000000141CF8068 = pHooks->pFree38;
    g_0000000141CF8058 = pHooks->pHook20;
    if (pHooks->pAlloc)
    {
        g_00000001418A8128 = pHooks->pAlloc;
        g_00000001418A7B48 = pHooks->pRealloc;
        gpfn_00000001418A81B8 = pHooks->pFree;
    }
    _InterlockedExchange(&g_0000000141D3AF68, 0);
    _InterlockedExchange(&g_0000000141D3AF64, 0);
    _InterlockedExchange(&g_0000000141D3AF5C, 0);
    _InterlockedExchange(&g_0000000141D3AF6C, 0);
    _InterlockedExchange(&g_0000000141D3AF60, 0);
    _InterlockedExchange(&g_0000000141D3AF58, 0);
    SystemInfo_140B4EE90 tInfo;
    GetSystemInfo(&tInfo);
    unsigned int nSize = tInfo.dwPageSize - 1;
    for (unsigned int nShift = 1; nShift < 32; nShift += nShift)
        nSize |= nSize >> nShift;
    unsigned int nPageSize = nSize + 1;
    g_0000000141E0CD80 = 3;
    g_0000000141E0AECC = nPageSize;
    void* pPage = VirtualAlloc(nullptr, nPageSize, 0x3000, 4);
    if (pPage)
    {
        unsigned long nOldProtect;
        if (VirtualProtect(pPage, g_0000000141E0AECC, 0x10, &nOldProtect))
            g_0000000141E0CD80 |= 4;
        VirtualFree(pPage, 0, 0x8000);
    }
    return true;
}

// 0x0000000141014F00
Registry_141014F00::Registry_141014F00()
{
    tTable.Rehash(0x200);
    (*(Event_141014F00*)&g_0000000141DCC178).Add(this, sub_0000000141015D80);
}
