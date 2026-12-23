// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

typedef void* (*AllocHook_140F3C030)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
// The two hooks are defined here, as the link saw them: only the function below sets them, so no store through a pointer can.
static AllocHook_140F3C030 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
static Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F3DD50(void* p)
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
            Free_140F3DD50(this);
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

// Holds a counted object.
template <class T>
struct Ref_140F3DD50
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F3DD50() : pShared(nullptr) {}
    __forceinline Ref_140F3DD50(T* p) : pShared(p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F3DD50(const Ref_140F3DD50& t) : pShared(t.pShared)
    {
        T* const p = pShared;
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140F3DD50()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(const Ref_140F3DD50& t)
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
struct Text_140F3DD50 : Shared_0000000140614050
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
struct Name_140F3DD50
{
    Ref_140F3DD50<Text_140F3DD50> tText;

    __forceinline const char* Data() const { const Text_140F3DD50* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Text_140F3DD50* p = tText.pShared; if (p) return p->Length(); return 0; }
};
struct Value_140F3DD50
{
    Ref_140F3DD50<Shared_0000000140614050> tObject;   // 0x00
    unsigned int n8;                        // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140F3DD50 : Shared_0000000140614050
{
    Link_140F3DD50* pPrevious;              // 0x10
    Link_140F3DD50* pNext;                  // 0x18

    __forceinline Link_140F3DD50() : pPrevious(nullptr), pNext(nullptr) {}
};
struct Node_7EF8F0;
void sub_00000001407EF8F0(Node_7EF8F0* p);   // 0x00000001407EF8F0
struct __declspec(novtable) NodeBase_140F3DD50 : Link_140F3DD50
{
    __forceinline NodeBase_140F3DD50() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_140F3DD50 : NodeBase_140F3DD50
{
    Name_140F3DD50 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140F3DD50 tValue;                 // 0x30

    __forceinline Node_140F3DD50(const Name_140F3DD50& tKeyIn, unsigned int nHashIn, const Value_140F3DD50& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140F3DD50(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Table_140F3DD50
{
    unsigned int nBuckets;                  // 0x00
    Ref_140F3DD50<Link_140F3DD50>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __declspec(noinline) Value_140F3DD50* Insert(const Name_140F3DD50& tKey, const Value_140F3DD50& tValue);
    __forceinline Table_140F3DD50() : nBuckets(0), pBuckets(nullptr), nFirst(0), nCount(0) {}
    __forceinline explicit Table_140F3DD50(unsigned int nNew);
    __forceinline ~Table_140F3DD50();
    __forceinline void Rehash(unsigned int nNew);
};

__forceinline unsigned int HashOf_140F3DD50(const char* pText, unsigned int nLength) { return sub_00000001407E73C0(pText, nLength, nLength); }

__forceinline void Set_140F3DD50(Link_140F3DD50** ppLink, Link_140F3DD50* p) { sub_000000014061D0E0((SharedRef_0000000140614050*)ppLink, p); }
// Puts pNode behind tAfter.
__forceinline void InsertAfter_140F3DD50(Link_140F3DD50* pNode, Ref_140F3DD50<Link_140F3DD50> tAfter)
{
    sub_00000001407EF8F0((Node_7EF8F0*)pNode);
    Set_140F3DD50(&pNode->pNext, tAfter.pShared->pNext);
    if (pNode->pNext)
        Set_140F3DD50(&pNode->pNext->pPrevious, pNode);
    ((Ref_140F3DD50<Link_140F3DD50>&)pNode->pPrevious).Assign(tAfter);
    Set_140F3DD50(&pNode->pPrevious->pNext, pNode);
}

// Adds a value under a name; null when there is no memory for it.
// 0x0000000140F3DD50
Value_140F3DD50* Table_140F3DD50::Insert(const Name_140F3DD50& tKey, const Value_140F3DD50& tValue)
{
    const unsigned int nHash = HashOf_140F3DD50(tKey.Data(), tKey.Length());
    void* const pMemory = Allocate_140F3DD50(sizeof(Node_140F3DD50), 0x10);
    const Ref_140F3DD50<Node_140F3DD50> tNode(pMemory ? new (pMemory) Node_140F3DD50(tKey, nHash, tValue) : nullptr);
    if (!tNode.pShared)
        return nullptr;
    const unsigned int nBucket = (nBuckets - 1) & nHash;
    if (nBucket < nFirst)
        nFirst = nBucket;
    if (pBuckets[nBucket].pShared)
        InsertAfter_140F3DD50(tNode.pShared, pBuckets[nBucket].pShared);
    pBuckets[nBucket].Assign((Ref_140F3DD50<Link_140F3DD50>&)tNode);
    ++nCount;
    return &tNode.pShared->tValue;
}

struct Item_1407FC010;
void sub_00000001407FC070(Item_1407FC010* p);   // 0x00000001407FC070
// Empties a table, whose first bucket in use becomes the end.
// 0x00000001407FD730
static __declspec(noinline) void sub_00000001407FD730(Table_140F3DD50* pTable)
{
    pTable->nCount = 0;
    pTable->nFirst = pTable->nBuckets;
    for (unsigned int i = 0; i < pTable->nBuckets; ++i)
    {
        if (pTable->pBuckets[i].pShared)
            sub_00000001407FC070((Item_1407FC010*)pTable->pBuckets[i].pShared);
        pTable->pBuckets[i].Assign(nullptr);
    }
}

__forceinline Table_140F3DD50::Table_140F3DD50(unsigned int nNew) : pBuckets(nullptr), nFirst(0), nCount(0), nBuckets(nNew)
{
    pBuckets = (Ref_140F3DD50<Link_140F3DD50>*)Allocate_140F3DD50(nBuckets * sizeof(void*), 8);
    if (pBuckets)
    {
        memset(pBuckets, 0, nNew * sizeof(void*));
        nFirst = nBuckets;
    }
    else
        nBuckets = 0;
}
__forceinline Table_140F3DD50::~Table_140F3DD50()
{
    sub_00000001407FD730(this);
    if (pBuckets)
        Free_140F3DD50(pBuckets);
}
__forceinline void Table_140F3DD50::Rehash(unsigned int nNew)
{
    Table_140F3DD50 tNew(nNew);
    if (nBuckets)
    {
        for (unsigned int i = 0; i < nBuckets; ++i)
        {
            for (Node_140F3DD50* p = (Node_140F3DD50*)pBuckets[i].pShared; p; p = (Node_140F3DD50*)p->pPrevious)
                tNew.Insert(p->tKey, p->tValue);
        }
    }
    const unsigned int n = tNew.nBuckets;
    Ref_140F3DD50<Link_140F3DD50>* const pp = tNew.pBuckets;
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
extern const char g_00000001417B7CB8[];   // 0x00000001417B7CB8

extern "C" void _mm_mfence(void);

struct Guard_14093E9A0;
struct SharedLock_14093E9A0;
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis, SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0

struct SpinGuard_140FA86A0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140FA86A0(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)(void*)p); }
    __forceinline ~SpinGuard_140FA86A0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
struct Array_140F0F2C0;
struct Index_140F0F2C0;
struct Delegate_140F0F2C0;
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate);   // 0x0000000140F0F2C0

// A bound call: an object and the function to call with it.
struct Delegate_140FA86A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140FA86A0
{
    Delegate_140FA86A0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline void Add(void* pObject, void (*pfnCall)())
    {
        Delegate_140FA86A0 t = { pObject, pfnCall };
        SpinGuard_140FA86A0 tGuard(&nLock);
        int nIndex;
        sub_0000000140F0F2C0((Array_140F0F2C0*)this, (Index_140F0F2C0*)&nIndex, (const Delegate_140F0F2C0*)&t);
    }
};
extern char g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs the event itself; the units that declare it char only pass its address
void sub_0000000140FA9DC0();   // 0x0000000140FA9DC0

struct Lock_140FA86A0
{
    CRITICAL_SECTION tSection;

    __forceinline Lock_140FA86A0() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};
struct RegistryBase_140FA86A0
{
    const void* pVtbl;                      // 0x00

    __forceinline RegistryBase_140FA86A0() : pVtbl(g_00000001417B7CB8) {}
};
// A registry of named objects with its lock.
struct Registry_140FA86A0 : RegistryBase_140FA86A0
{
    Lock_140FA86A0 tLock;                   // 0x08
    Table_140F3DD50 tTable;                 // 0x30

    Registry_140FA86A0();
};

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct SystemInfo_140BC9230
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
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo_140BC9230*);
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, unsigned long long dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned long long dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);

typedef void* (*Realloc_0000000141041C90)(void*, unsigned long long, unsigned long long, int);
typedef void* (*Alloc_1407E6270)(unsigned long long, unsigned long long, int);
typedef void (*Hook20_1407E6270)(void*, void*, int, int);
typedef void (*Free_1407E6270)(void*, int);
typedef void* (*SysAlloc_1407E6270)(unsigned long long, int);
typedef void (*SysFree_1407E6270)(void*);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
extern Hook20_1407E6270 g_0000000141DE7270;   // 0x0000000141DE7270
extern SysAlloc_1407E6270 g_0000000141997268;   // 0x0000000141997268
extern void* g_0000000141996908;   // 0x0000000141996908
extern SysFree_1407E6270 gpfn_00000001419972F8;   // 0x00000001419972F8
extern volatile long g_0000000141E2A208;   // 0x0000000141E2A208
extern volatile long g_0000000141E2A20C;   // 0x0000000141E2A20C
extern volatile long g_0000000141E2A210;   // 0x0000000141E2A210
extern volatile long g_0000000141E2A214;   // 0x0000000141E2A214
extern volatile long g_0000000141E2A218;   // 0x0000000141E2A218
extern volatile long g_0000000141E2A21C;   // 0x0000000141E2A21C
extern unsigned int g_0000000141EFBFF0;   // 0x0000000141EFBFF0
// iblis: differs a set of flag bits, so unsigned
extern unsigned int g_0000000141EFA13C;   // 0x0000000141EFA13C
// iblis: differs the page size, passed on as an unsigned size (an int would be sign-extended)

// The memory hooks the game hands to the allocator at start-up.
struct MemoryHooks_1407E6270
{
    void* pUnknown00;                       // 0x00
    SysAlloc_1407E6270 pAlloc;              // 0x08
    void* pRealloc;                         // 0x10
    SysFree_1407E6270 pFree;                // 0x18
    Hook20_1407E6270 pHook20;               // 0x20
    Alloc_1407E6270 pAlloc28;               // 0x28
    Realloc_0000000141041C90 pRealloc30;           // 0x30
    Free_1407E6270 pFree38;                 // 0x38
};

// Installs the memory hooks, resets the allocator's counters, works out the page size (rounded up to a power of two)
// and checks whether a page can be made executable.
// 0x00000001407E6270
bool sub_00000001407E6270(void* pUnused, const MemoryHooks_1407E6270* pHooks)
{
    g_0000000141DE7268 = pHooks->pAlloc28;
    g_0000000141DE7260 = pHooks->pRealloc30;
    g_0000000141DE7278 = pHooks->pFree38;
    g_0000000141DE7270 = pHooks->pHook20;
    if (pHooks->pAlloc)
    {
        g_0000000141997268 = pHooks->pAlloc;
        g_0000000141996908 = pHooks->pRealloc;
        gpfn_00000001419972F8 = pHooks->pFree;
    }
    _InterlockedExchange(&g_0000000141E2A218, 0);
    _InterlockedExchange(&g_0000000141E2A214, 0);
    _InterlockedExchange(&g_0000000141E2A20C, 0);
    _InterlockedExchange(&g_0000000141E2A21C, 0);
    _InterlockedExchange(&g_0000000141E2A210, 0);
    _InterlockedExchange(&g_0000000141E2A208, 0);
    SystemInfo_140BC9230 tInfo;
    GetSystemInfo(&tInfo);
    unsigned int nSize = tInfo.dwPageSize - 1;
    for (unsigned int nShift = 1; nShift < 32; nShift += nShift)
        nSize |= nSize >> nShift;
    unsigned int nPageSize = nSize + 1;
    g_0000000141EFBFF0 = 3;
    g_0000000141EFA13C = nPageSize;
    void* pPage = VirtualAlloc(nullptr, nPageSize, 0x3000, 4);
    if (pPage)
    {
        unsigned long nOldProtect;
        if (VirtualProtect(pPage, g_0000000141EFA13C, 0x10, &nOldProtect))
            g_0000000141EFBFF0 |= 4;
        VirtualFree(pPage, 0, 0x8000);
    }
    return true;
}

// 0x0000000140FA86A0
Registry_140FA86A0::Registry_140FA86A0()
{
    tTable.Rehash(0x200);
    (*(Event_140FA86A0*)&g_0000000141EBB618).Add(this, sub_0000000140FA9DC0);
}
