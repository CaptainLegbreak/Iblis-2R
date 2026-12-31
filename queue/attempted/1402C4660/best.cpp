// iblis: std:c++17
#include <intrin.h>
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_000000014162C020[];   // 0x000000014162C020
extern const char g_0000000141645138[];   // 0x0000000141645138

inline long Drop(volatile long* pn) { return _InterlockedExchangeAdd(pn, -1) - 1; }

struct RefCount;
inline long nLeftWeak(RefCount* p);

struct RefCount
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    RefCount() : nUses(1), nWeaks(1) {}

    bool TryAddRef()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            (*reinterpret_cast<void (***)(RefCount*)>(this))[2](this);
            if (nLeftWeak(this) == 0)
                (*reinterpret_cast<void (***)(RefCount*)>(this))[3](this);
        }
    }
};
struct Value
{
    const void* pVtbl;
    Value() : pVtbl(g_0000000141645138) {} 
};
inline long nLeftWeak(RefCount* p) { long n = _InterlockedExchangeAdd(&p->nWeaks, -1); --n; return n; }

struct RefCountValueBase : RefCount
{
    RefCountValueBase() { pVtbl = g_000000014162C020; }
};
struct RefCountValue : RefCountValueBase
{
    union { Value tValue; };                // 0x10

    RefCountValue() { new (&tValue) Value; }
    ~RefCountValue() {}
};

struct Shared
{
    Value* pObject;                         // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared(Value* pNewObject, RefCount* pNewCounts) : pObject(pNewObject), pCounts(pNewCounts) {}
    explicit Shared(RefCount* pNewCounts) : pObject(&static_cast<RefCountValue*>(pNewCounts)->tValue), pCounts(pNewCounts) {}
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->TryAddRef())
            pObject = nullptr;
    }
    Shared(Shared&& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        t.pObject = nullptr;
        t.pCounts = nullptr;
    }
    ~Shared()
    {
        RefCount* const p = pCounts;
        if (p)
            p->Release();
    }
    void Swap(Shared& t)
    {
        Value* const pOldObject = pObject;
        pObject = t.pObject;
        t.pObject = pOldObject;
        RefCount* const pOldCounts = pCounts;
        pCounts = t.pCounts;
        t.pCounts = pOldCounts;
    }
    Shared& operator=(const Shared& t)
    {
        Shared(t).Swap(*this);
        return *this;
    }
};

extern Shared g_0000000141D26198;   // 0x0000000141D26198

inline Shared MakeShared()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(RefCountValue), 16);
    RefCountValue* pNew = static_cast<RefCountValue*>(pMemory);
    if (pMemory)
        new (pMemory) RefCountValue;
    return Shared(&pNew->tValue, pNew);

}

// 0x00000001402C4660
void sub_00000001402C4660()
{
    const Shared tNew = MakeShared();
    g_0000000141D26198 = Shared(tNew);

}
