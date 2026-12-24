// Makes the two shared data-table sets: the first, a second reference to it, and a separate one.
#include "D2R/Allocator.h"
#include <cstring>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

// The reference counts of a shared object.
class __declspec(novtable) RefCount
{
public:
    RefCount() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount* pRep;                         // 0x08
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

template <class T> struct SharedRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef(T* p, RefCount* c) : pObject(p), pRefCount(c) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    __forceinline ~SharedRef()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef& operator=(const SharedRef& o)
    {
        SharedRef t(o);
        Swap(t);
        return *this;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&o));
        return *this;
    }
};

struct TablesHead_140209A70
{
    TablesHead_140209A70();   // 0x0000000140209A70
    char _pad[0x10];
};
// The data tables; value-initialised, so zeroed before its head is constructed.
struct DataTables_14009AA00
{
    TablesHead_140209A70 tHead;             // 0x00
    char _pad10[0x26F0 - 0x10];
};

// The counts with the tables in place.
struct DataTablesBlock : RefCount   // vtable 0x0000000141639C80
{
    __forceinline DataTablesBlock() : tTables() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001402085D0
    void DeleteThis() override;   // 0x00000001400785D0

    DataTables_14009AA00 tTables;   // 0x10
};

__forceinline SharedRef<DataTables_14009AA00> MakeTables()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(DataTablesBlock), 16);
    DataTablesBlock* const pBlock = !pMemory ? nullptr : new (pMemory) DataTablesBlock;
    return SharedRef<DataTables_14009AA00>(&pBlock->tTables, pBlock);
}

extern SharedRef<DataTables_14009AA00> g_0000000141D259D0;   // 0x0000000141D259D0
extern SharedRef<DataTables_14009AA00> g_0000000141D259E0;   // 0x0000000141D259E0
extern SharedRef<DataTables_14009AA00> g_0000000141D259F0;   // 0x0000000141D259F0
// iblis: differs the shared reference itself: its object pointer is the DataTables_14009AA00* other units read, its counts are at +8

// 0x00000001402059E0
void sub_00000001402059E0()
{
    g_0000000141D259D0 = MakeTables();
    g_0000000141D259E0 = g_0000000141D259D0;
    g_0000000141D259F0 = MakeTables();
}
