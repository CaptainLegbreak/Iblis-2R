// iblis: std:c++17
// finds the object for a key, making and listing it the first time, and asks it
#include <new>
struct DeadText { char* pData; long long nCapacity; char aRoom[16]; __forceinline DeadText() : pData(aRoom), nCapacity(-1) {} __forceinline ~DeadText() { if (nCapacity >= 0) *reinterpret_cast<volatile char*>(pData) = 0; } };
struct DeadDtor { int n; __forceinline DeadDtor() : n(0) {} __forceinline ~DeadDtor() { if (n) *reinterpret_cast<volatile char*>(1) = 0; } };
static __forceinline int DeadZero(int n) { return n * 0; }
static __forceinline int DeadLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct IMemory_141371FD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_141371FD0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_141371FD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_141371FD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_141371FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_141371FD0
{
    void* pObject;                          // 0x00
    Count_141371FD0* pCount;                        // 0x08

    __forceinline Shared_141371FD0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_141371FD0(void* p, Count_141371FD0* n) : pObject(p), pCount(n) {}
    __forceinline Shared_141371FD0(Shared_141371FD0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline Shared_141371FD0& operator=(Shared_141371FD0&& t)
    {
        Shared_141371FD0 tNew(static_cast<Shared_141371FD0&&>(t));
        *static_cast<void* volatile*>(&pObject) = tNew.pObject;
        Count_141371FD0* const b = *static_cast<Count_141371FD0* volatile*>(&pCount);
        pCount = tNew.pCount;
        tNew.pCount = b;
        return *this;
    }
    __forceinline ~Shared_141371FD0()
    {
        Count_141371FD0* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            long nLeft = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1);
            nLeft -= 1;
            if (!nLeft)
                p->DeleteThis();
        }
    }
};
typedef void* Entry_141371FD0;

struct Vector_141371FD0
{
    Entry_141371FD0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_141371FD0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_141371FD0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_141371FD0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_141371FD0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_141371FD0* p, Entry_141371FD0* pEnd, Entry_141371FD0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            if (DeadLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            const unsigned long long nNew = nCapacity + (nCapacity + (nCapacity >> 1) >= nWanted ? nCapacity >> 1 : nWanted - nCapacity);
            nCapacity = nNew;
            Entry_141371FD0* const pNew = static_cast<Entry_141371FD0*>(Allocate(nNew * sizeof(Entry_141371FD0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_141371FD0& tValue);
};

__forceinline void Vector_141371FD0::PushBack(const Entry_141371FD0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_141371FD0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct DefaultAllocator
{
    const void* const* pVtbl;               // 0x00
};
struct PoolTable_141371FD0
{
    void* pSlot0;                           // 0x00
    void* (*pAllocate)(DefaultAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
extern DefaultAllocator* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the same global, seen through the types this unit names
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
// iblis: differs the same global, seen through the types this unit names
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
// iblis: differs the same global, seen through the types this unit names
extern const char g_00000001417320F0[];   // 0x00000001417320F0
// iblis: differs the same global, seen through the types this unit names
extern const void* const g_00000001417FF340[];   // 0x00000001417FF340
struct Hash_141371FD0
{
    unsigned long long nLeast;              // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    float fLoad;                            // 0x18

    __forceinline Hash_141371FD0() : nLeast(8), n10(0), fLoad(1.0f) { n08 = 0; }
};
struct Object_141371FD0
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    Hash_141371FD0 t30;                             // 0x30
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    Hash_141371FD0 t68;                             // 0x68

    __forceinline Object_141371FD0(int) : pVtbl(g_00000001417FF340), p08(nullptr), n10(0), b14(false), p18(nullptr), p20(nullptr), p28(nullptr), p50(nullptr), p58(nullptr), p60(nullptr) {}
};
struct Counts_141371FD0
{
    const void* const* pVtbl;               // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline Counts_141371FD0() : nUses(1), nWeaks(1) {}
};
struct Block_141371FD0 : Counts_141371FD0
{
    Object_141371FD0 tObject;                       // 0x10

    __forceinline Block_141371FD0() : tObject((pVtbl = (const void* const*)g_00000001417320F0, 0)) {}
};
static __forceinline DefaultAllocator* Pool()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = (const void* const*)g_0000000141788AB8;
        g_pAllocator = &g_DefaultAllocator;
    }
    return g_pAllocator;
}
__forceinline void* operator new(size_t nSize, DefaultAllocator* pPool) noexcept
{
    void* (*const pAllocate)(DefaultAllocator*, unsigned long long, unsigned long long) = reinterpret_cast<const PoolTable_141371FD0*>(pPool->pVtbl)->pAllocate;
    return pAllocate(pPool, nSize, 16);
}
static __forceinline Shared_141371FD0 Make()
{
    Block_141371FD0* const p = new (Pool()) Block_141371FD0;
    return Shared_141371FD0(&p->tObject, reinterpret_cast<Count_141371FD0*>(p));
}
struct Owner_141371FD0
{
    Vector_141371FD0 tInOrder;                            // 0x00
    void* aByKey;                           // 0x18

    void* Get(void* pKey, void* pArgument);
};
__declspec(noalias) Shared_141371FD0* sub_0000000140D5EF60(void* pTable, void** ppKey);   // 0x0000000140D5EF60
// iblis: differs the same function, seen through the types this unit names
void* sub_000000014136ECF0(void* pObject, void* pArgument);   // 0x000000014136ECF0

// 0x0000000141371FD0
void* Owner_141371FD0::Get(void* pKey, void* pArgument)
{
    Shared_141371FD0* const pSlot = sub_0000000140D5EF60(&aByKey, &pKey);
    if (!pSlot->pObject)
    {
        *pSlot = Make();
        void* const pObject = pSlot->pObject;
        tInOrder.PushBack(pObject);
    }
    return sub_000000014136ECF0(pSlot->pObject, pArgument);
}
