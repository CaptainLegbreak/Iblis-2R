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

struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount* pRep;                         // 0x08
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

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
        sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&o));
        return *this;
    }
};

struct TablesHead_14024EDE0
{
    TablesHead_14024EDE0();   // 0x000000014024EDE0
    char _pad[0x10];
};
// The data tables; value-initialised, so zeroed before its head is constructed.
struct DataTables_1400AB780
{
    TablesHead_14024EDE0 tHead;             // 0x00
    char _pad10[0x26F0 - 0x10];
};

// The counts with the tables in place.
struct DataTablesBlock : RefCount   // vtable 0x0000000141725F50
{
    __forceinline DataTablesBlock() : tTables() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    int GetDeleter() override;    // 0x0000000140087430
    void Destroy() override;      // 0x000000014024D920
    void DeleteThis() override;   // 0x0000000140087400

    DataTables_1400AB780 tTables;   // 0x10
};

__forceinline SharedRef<DataTables_1400AB780> MakeTables()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(DataTablesBlock), 16);
    DataTablesBlock* const pBlock = !pMemory ? nullptr : new (pMemory) DataTablesBlock;
    return SharedRef<DataTables_1400AB780>(&pBlock->tTables, pBlock);
}

extern SharedRef<DataTables_1400AB780> g_0000000141E14C50;   // 0x0000000141E14C50
extern SharedRef<DataTables_1400AB780> g_0000000141E14C60;   // 0x0000000141E14C60
extern SharedRef<DataTables_1400AB780> g_0000000141E14C70;   // 0x0000000141E14C70
// iblis: differs the shared reference itself: its object pointer is the DataTables_1400AB780* other units read, its counts are at +8

// 0x000000014024AD30
void sub_000000014024AD30()
{
    g_0000000141E14C50 = MakeTables();
    g_0000000141E14C60 = g_0000000141E14C50;
    g_0000000141E14C70 = MakeTables();
}
