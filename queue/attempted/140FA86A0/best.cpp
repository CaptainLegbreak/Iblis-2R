#include <string.h>
#include <intrin.h>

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

typedef void* (*AllocHook_140FA86A0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140FA86A0 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407FD730(void* pThis);   // 0x00000001407FD730

extern const char g_00000001417B7CB8[];   // 0x00000001417B7CB8

struct Node_140FA86A0
{
    char pad00[0x10];
    Node_140FA86A0* pNext;                  // 0x10
    char pad18[0x08];
    unsigned long long nKey;                // 0x20
    char pad28[0x08];
    unsigned long long nValue;              // 0x30
};

template <class T> __forceinline void Sw(T& a, T& b) { T t = a; a = b; b = t; }
struct Raw { unsigned int a; void* b; unsigned int c; unsigned int d; __forceinline Raw(const Raw& t) : a(t.a), b(t.b), c(t.c), d(t.d) {} __forceinline void Set(const Raw& t) { a = t.a; b = t.b; c = t.c; d = t.d; } Raw& operator=(const Raw&) = default; };
// A chained hash table: bucket heads in one block.
struct Table_140FA86A0
{
    unsigned int nBuckets;                  // 0x00
    Node_140FA86A0** ppBuckets;             // 0x08
    unsigned int nCapacity;                 // 0x10
    unsigned int nCount;                    // 0x14

    Table_140FA86A0() : nBuckets(0), ppBuckets(nullptr), nCapacity(0), nCount(0) {}
    __forceinline explicit Table_140FA86A0(unsigned int nNew)
    {
        nBuckets = nNew;
        ppBuckets = nullptr;
        nCapacity = 0;
        nCount = 0;
        void* pMemory = Alloc(nNew);
        ppBuckets = (Node_140FA86A0**)pMemory;
        if (pMemory)
        {
            memset(pMemory, 0, nNew * sizeof(Node_140FA86A0*));
            nCapacity = nNew;
        }
        else
            nBuckets = 0;
    }
    static __forceinline void* Alloc(unsigned int nNew)
    {
        if (g_0000000141DE7268)
            return g_0000000141DE7268(nNew * sizeof(Node_140FA86A0*), 8, 0);
        return sub_00000001407E2F70(nNew * sizeof(Node_140FA86A0*), 8, 0);
    }
    ~Table_140FA86A0()
    {
        sub_00000001407FD730(this);
        if (ppBuckets)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(ppBuckets, 0);
            else
                sub_00000001407E3030(ppBuckets, 0);
        }
    }

    void Insert(const unsigned long long* pKey, const unsigned long long* pValue);   // 0x0000000140F3DD50

    __forceinline void Swap(Table_140FA86A0& t)
    {
        Raw a((Raw&)t); ((Raw&)t).Set((Raw&)*this); ((Raw&)*this).Set(a);
    }

    __forceinline void Rehash(unsigned int nNew)
    {
        Table_140FA86A0 tNew(nNew);
        if (nBuckets) { unsigned int i = 0; do { for (Node_140FA86A0* p = ppBuckets[i]; p; p = p->pNext) tNew.Insert(&p->nKey, &p->nValue); ++i; } while (i < nBuckets); }
        Swap(tNew);
    }
    __forceinline void Move(Table_140FA86A0& tNew) const { for (unsigned int i = 0; i < nBuckets; ++i) { for (Node_140FA86A0* p = ppBuckets[i]; p; p = p->pNext) tNew.Insert(&p->nKey, &p->nValue); } }
};

struct Lock_140FA86A0
{
    CRITICAL_SECTION tSection;

    Lock_140FA86A0() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};

struct sub_0000000140F14C40_Guard;
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0

struct SpinGuard_140FA86A0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140FA86A0(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<sub_0000000140F14C40_Guard*>(this), (void*)p); }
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
extern Event_140FA86A0 g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs the event itself; the units that declare it char only pass its address
void sub_0000000140FA9DC0();   // 0x0000000140FA9DC0

struct RegistryBase_140FA86A0
{
    const void* pVtbl;                      // 0x00

    RegistryBase_140FA86A0() : pVtbl(g_00000001417B7CB8) {}
};

struct Registry_140FA86A0 : RegistryBase_140FA86A0
{
    Lock_140FA86A0 tLock;                   // 0x08
    Table_140FA86A0 tTable;                 // 0x30

    Registry_140FA86A0();
};

// 0x0000000140FA86A0
Registry_140FA86A0::Registry_140FA86A0()
{
    tTable.Rehash(0x200);
    g_0000000141EBB618.Add(this, sub_0000000140FA9DC0);
}
