// iblis: std:c++17
#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

// A shared object's reference counts.
struct __declspec(novtable) RefCount_140076980
{
    RefCount_140076980() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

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
            Destroy();
            if (ReleaseWeak() == 0)
                DeleteThis();
        }
    }
    long ReleaseWeak()
    {
        long n = _InterlockedExchangeAdd(&nWeaks, -1);
        --n;
        return n;
    }

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct D2UnitStrc;
// One of the two objects that answer a question for a player.
struct __declspec(novtable) Checker_140278F70
{
    virtual void* Slot0(unsigned int nFlags) = 0;
    virtual bool Check(D2UnitStrc* pUnit) = 0;
};
struct Checker_140076980 : Checker_140278F70   // vtable 0x000000014162BF70
{
    Checker_140076980() {}
    void* Slot0(unsigned int nFlags) override;   // 0x000000014005F110
    bool Check(D2UnitStrc* pUnit) override;   // 0x0000000140076AF0
};
struct Block_140076980 : RefCount_140076980   // vtable 0x000000014162C020
{
    Block_140076980() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400786B0
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Checker_140076980 tObject;              // 0x10
};

struct SharedChecker_140076980
{
    Checker_140278F70* pObject;             // 0x00
    RefCount_140076980* pRep;               // 0x08

    SharedChecker_140076980(Checker_140278F70* p, RefCount_140076980* r) : pObject(p), pRep(r) {}
    SharedChecker_140076980(const SharedChecker_140076980& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
    SharedChecker_140076980(SharedChecker_140076980&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    ~SharedChecker_140076980()
    {
        RefCount_140076980* const p = pRep;
        if (p)
            p->Release();
    }
    void Swap(SharedChecker_140076980& t)
    {
        Checker_140278F70* const p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140076980* const r = pRep;
        pRep = t.pRep;
        t.pRep = r;
    }
    SharedChecker_140076980& operator=(const SharedChecker_140076980& t)
    {
        SharedChecker_140076980(t).Swap(*this);
        return *this;
    }
};
extern SharedChecker_140076980 g_0000000141D261A8;   // 0x0000000141D261A8
// iblis: differs the pointer to the object is the first member of this shared reference, which this unit sets as a whole

inline SharedChecker_140076980 MakeChecker()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_140076980), 16);
    Block_140076980* const pBlock = !pMemory ? nullptr : new (pMemory) Block_140076980;
    return SharedChecker_140076980(&pBlock->tObject, pBlock);
}

// Makes the other of the two checkers and keeps it as the shared one.
// 0x0000000140076980
void sub_0000000140076980()
{
    const SharedChecker_140076980 tNew = MakeChecker();
    g_0000000141D261A8 = SharedChecker_140076980(tNew);
}
