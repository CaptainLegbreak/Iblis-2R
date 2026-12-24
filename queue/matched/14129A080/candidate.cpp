// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_14129A080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_14129A080
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14129A080
{
    CVar_14129A080* pObject;        // 0x00
    RefCount_14129A080* pRep;       // 0x08

    Shared_14129A080(CVar_14129A080* pNew, RefCount_14129A080* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_14129A080(const Shared_14129A080& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_14129A080* pCount = pRep)
        {
            long nUses = pCount->nUses;
            for (;;)
            {
                if (nUses == 0)
                {
                    pObject = nullptr;
                    break;
                }
                const long nOld = _InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses);
                if (nOld == nUses)
                    break;
                nUses = nOld;
            }
        }
    }
    Shared_14129A080(Shared_14129A080&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_14129A080()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14129A080* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14129A080& tOther)
    {
        CVar_14129A080* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_14129A080* volatile*)&tOther.pObject = pOld;
        RefCount_14129A080* pOldRep = *(RefCount_14129A080* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_14129A080& tOther) { Shared_14129A080(tOther).Swap(*this); }
};
struct Key_14129EC40
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_14129A080
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_14129A080 tVar;            // 0x10
};
struct Flags_14129EC40;
struct Block_14129EC40
{
    Block_14129EC40(const Key_14129EC40& tName, const Key_14129EC40& tHelp, const unsigned int& n, const Flags_14129EC40& nFlags);   // 0x000000014129EC40
};
struct Registry_14129C130
{
    void sub_000000014129C130(const Key_14129EC40& tName, const Key_14129EC40& tHelp, unsigned int nValue, int nFlags, Shared_14129A080& tOut);   // 0x000000014129C130
};

// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    const void* pVtbl;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern void* g_000000014170A390[];   // 0x000000014170A390

// The variable's registration, run once a registry exists.
struct Pending_14129A080
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_14129A080 tVar;          // 0x08
    Shared_14129A080* pOut;         // 0x18

    __forceinline Pending_14129A080(Shared_14129A080&& tFrom, Shared_14129A080* pTo) : tVar(static_cast<Shared_14129A080&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_000000014170A390;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_14129A080& tVar, Shared_14129A080& tOut)
    {
        Pending_14129A080* pPending = (Pending_14129A080*)aData;
        pPending->Pending_14129A080::Pending_14129A080(Shared_14129A080(tVar), &tOut);
    }
    __forceinline ~Entry_1400645C0()
    {
        if (sub_0000000140064930_Object* pHeld = ((Tagged14005F1C0*)aData)->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Vector_1400645C0
{
    Entry_1400645C0* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void PushBack(const Entry_1400645C0& tValue);   // 0x00000001400645C0
};
struct Registries_14129A080
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129C130*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129C130*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_000000014129A080(const Key_14129EC40& tName, const Key_14129EC40& tHelp, unsigned int nValue, int nFlags, Shared_14129A080& tOut);
};

// 0x000000014129A080
void Registries_14129A080::sub_000000014129A080(const Key_14129EC40& tName, const Key_14129EC40& tHelp, unsigned int nValue, int nFlags, Shared_14129A080& tOut)
{
    const unsigned int nCopy = nValue;
    if (!Empty())
    {
        Back()->sub_000000014129C130(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_14129A080* pBlock = !pMemory ? nullptr : (Block_14129A080*)((RefCount_14129A080*)new (pMemory) Block_14129EC40(*(const Key_14129EC40*)(&tName), *(const Key_14129EC40*)(&tHelp), *(const unsigned int*)(&nValue), *(const Flags_14129EC40*)(&nFlags)));
    Shared_14129A080 tNew(&pBlock->tVar, (RefCount_14129A080*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
