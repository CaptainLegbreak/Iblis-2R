// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_141320B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_141320B00
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_141320B00
{
    CVar_141320B00* pObject;        // 0x00
    RefCount_141320B00* pRep;       // 0x08

    Shared_141320B00(CVar_141320B00* pNew, RefCount_141320B00* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_141320B00(const Shared_141320B00& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_141320B00* pCount = pRep)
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
    Shared_141320B00(Shared_141320B00&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_141320B00()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_141320B00* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_141320B00& tOther)
    {
        CVar_141320B00* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_141320B00* volatile*)&tOther.pObject = pOld;
        RefCount_141320B00* pOldRep = *(RefCount_141320B00* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_141320B00& tOther) { Shared_141320B00(tOther).Swap(*this); }
};
struct Key_1413253D0
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_141320B00
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_141320B00 tVar;            // 0x10
};
struct Flags_1413253D0;
struct Block_1413253D0
{
    Block_1413253D0(const Key_1413253D0& tName, const Key_1413253D0& tHelp, const int& n, const Flags_1413253D0& nFlags);   // 0x00000001413253D0
};
struct Registry_141323020
{
    void sub_0000000141323020(const Key_1413253D0& tName, const Key_1413253D0& tHelp, unsigned int nValue, int nFlags, Shared_141320B00& tOut);   // 0x0000000141323020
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
extern void* g_00000001417F7A98[];   // 0x00000001417F7A98

// The variable's registration, run once a registry exists.
struct Pending_141320B00
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_141320B00 tVar;          // 0x08
    Shared_141320B00* pOut;         // 0x18

    __forceinline Pending_141320B00(Shared_141320B00&& tFrom, Shared_141320B00* pTo) : tVar(static_cast<Shared_141320B00&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_00000001417F7A98;
    }
};
struct Entry_140069B10
{
    char aData[0x28];

    __forceinline Entry_140069B10(const Shared_141320B00& tVar, Shared_141320B00& tOut)
    {
        Pending_141320B00* pPending = (Pending_141320B00*)aData;
        pPending->Pending_141320B00::Pending_141320B00(Shared_141320B00(tVar), &tOut);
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
struct Registries_141320B00
{
    Vector_140069B10 aPending;      // 0x00
    Registry_141323020*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_141323020*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_0000000141320B00(const Key_1413253D0& tName, const Key_1413253D0& tHelp, unsigned int nValue, int nFlags, Shared_141320B00& tOut);
};

// 0x0000000141320B00
void Registries_141320B00::sub_0000000141320B00(const Key_1413253D0& tName, const Key_1413253D0& tHelp, unsigned int nValue, int nFlags, Shared_141320B00& tOut)
{
    const unsigned int nCopy = nValue;
    if (!Empty())
    {
        Back()->sub_0000000141323020(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_141320B00* pBlock = !pMemory ? nullptr : (Block_141320B00*)((RefCount_141320B00*)new (pMemory) Block_1413253D0(*(const Key_1413253D0*)(&tName), *(const Key_1413253D0*)(&tHelp), *(const int*)(&nValue), *(const Flags_1413253D0*)(&nFlags)));
    Shared_141320B00 tNew(&pBlock->tVar, (RefCount_141320B00*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
