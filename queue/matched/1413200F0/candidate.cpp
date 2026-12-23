// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_1413200F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_1413200F0
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_1413200F0
{
    CVar_1413200F0* pObject;        // 0x00
    RefCount_1413200F0* pRep;       // 0x08

    Shared_1413200F0(CVar_1413200F0* pNew, RefCount_1413200F0* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_1413200F0(const Shared_1413200F0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_1413200F0* pCount = pRep)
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
    Shared_1413200F0(Shared_1413200F0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_1413200F0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1413200F0* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_1413200F0& tOther)
    {
        RefCount_1413200F0* pOldRep = pRep;
        CVar_1413200F0* pOld = pObject;
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = pOld;
        tOther.pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_1413200F0& tOther) { Shared_1413200F0(tOther).Swap(*this); }
};
struct Key_141324E30
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_1413200F0
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_1413200F0 tVar;            // 0x10
};
struct Flags_141324E30;
struct Block_141324E30
{
    Block_141324E30(const Key_141324E30& tName, const Key_141324E30& tHelp, const unsigned char& n, const Flags_141324E30& nFlags);   // 0x0000000141324E30
};
struct Registry_141321DC0
{
    void sub_0000000141321DC0(const Key_141324E30& tName, const Key_141324E30& tHelp, bool bValue, int nFlags, Shared_1413200F0& tOut);   // 0x0000000141321DC0
};

// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    const void* pVtbl;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_00000001417F7A20[];   // 0x00000001417F7A20
extern void* g_0000000141EBD590;   // 0x0000000141EBD590
// iblis: differs the variable this function fills is a whole shared pointer, 16 bytes

// The variable's registration, run once a registry exists.
struct Pending_1413200F0
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_1413200F0 tVar;          // 0x08
    Shared_1413200F0* pOut;         // 0x18

    __forceinline Pending_1413200F0(Shared_1413200F0&& tFrom, Shared_1413200F0* pTo) : tVar(static_cast<Shared_1413200F0&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_00000001417F7A20;
    }
};
struct Entry_140069B10
{
    char aData[0x28];

    __forceinline Entry_140069B10(const Shared_1413200F0& tVar, Shared_1413200F0& tOut)
    {
        Pending_1413200F0* pPending = (Pending_1413200F0*)aData;
        pPending->Pending_1413200F0::Pending_1413200F0(Shared_1413200F0(tVar), &tOut);
    }
    __forceinline ~Entry_140069B10()
    {
        if (sub_0000000140069E80_Object* pHeld = ((Tagged14005F1C0*)aData)->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Vector_140069B10
{
    Entry_140069B10* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void PushBack(const Entry_140069B10& tValue);   // 0x0000000140069B10
};
struct Registries_1413200F0
{
    Vector_140069B10 aPending;      // 0x00
    Registry_141321DC0*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_141321DC0*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_00000001413200F0(const Key_141324E30& tName, const Key_141324E30& tHelp, bool bUnused, int nFlags);
};

// The original's only caller passes true and the one variable's pointer, and link-time code generation built both in.
// 0x00000001413200F0
void Registries_1413200F0::sub_00000001413200F0(const Key_141324E30& tName, const Key_141324E30& tHelp, bool /*bUnused*/, int nFlags)
{
    const bool bValue = true;
    Shared_1413200F0& tOut = (*(Shared_1413200F0*)&g_0000000141EBD590);
    if (!Empty())
    {
        Back()->sub_0000000141321DC0(tName, tHelp, true, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_1413200F0* pBlock = !pMemory ? nullptr : (Block_1413200F0*)((RefCount_1413200F0*)new (pMemory) Block_141324E30(*(const Key_141324E30*)(&tName), *(const Key_141324E30*)(&tHelp), *(const unsigned char*)(&bValue), *(const Flags_141324E30*)(&nFlags)));
    Shared_1413200F0 tNew(&pBlock->tVar, (RefCount_1413200F0*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
