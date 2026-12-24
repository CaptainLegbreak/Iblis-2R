// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_141299DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_141299DE0
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_141299DE0
{
    CVar_141299DE0* pObject;        // 0x00
    RefCount_141299DE0* pRep;       // 0x08

    Shared_141299DE0(CVar_141299DE0* pNew, RefCount_141299DE0* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_141299DE0(const Shared_141299DE0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_141299DE0* pCount = pRep)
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
    Shared_141299DE0(Shared_141299DE0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_141299DE0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_141299DE0* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_141299DE0& tOther)
    {
        CVar_141299DE0* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_141299DE0* volatile*)&tOther.pObject = pOld;
        RefCount_141299DE0* pOldRep = *(RefCount_141299DE0* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_141299DE0& tOther) { Shared_141299DE0(tOther).Swap(*this); }
};
struct Key_14129EA60
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_141299DE0
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_141299DE0 tVar;            // 0x10
};
struct Flags_14129EA60;
struct Block_14129EA60
{
    Block_14129EA60(const Key_14129EA60& tName, const Key_14129EA60& tHelp, const unsigned char& n, const Flags_14129EA60& nFlags);   // 0x000000014129EA60
};
struct Registry_14129BCA0
{
    void sub_000000014129BCA0(const Key_14129EA60& tName, const Key_14129EA60& tHelp, bool nValue, int nFlags, Shared_141299DE0& tOut);   // 0x000000014129BCA0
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
extern void* g_000000014170A778[];   // 0x000000014170A778

// The variable's registration, run once a registry exists.
struct Pending_141299DE0
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_141299DE0 tVar;          // 0x08
    Shared_141299DE0* pOut;         // 0x18

    __forceinline Pending_141299DE0(Shared_141299DE0&& tFrom, Shared_141299DE0* pTo) : tVar(static_cast<Shared_141299DE0&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_000000014170A778;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_141299DE0& tVar, Shared_141299DE0& tOut)
    {
        Pending_141299DE0* pPending = (Pending_141299DE0*)aData;
        pPending->Pending_141299DE0::Pending_141299DE0(Shared_141299DE0(tVar), &tOut);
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
struct Registries_141299DE0
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129BCA0*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129BCA0*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_0000000141299DE0(const Key_14129EA60& tName, const Key_14129EA60& tHelp, bool nValue, int nFlags, Shared_141299DE0& tOut);
};

// 0x0000000141299DE0
void Registries_141299DE0::sub_0000000141299DE0(const Key_14129EA60& tName, const Key_14129EA60& tHelp, bool nValue, int nFlags, Shared_141299DE0& tOut)
{
    const bool nCopy = nValue;
    if (!Empty())
    {
        Back()->sub_000000014129BCA0(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_141299DE0* pBlock = !pMemory ? nullptr : (Block_141299DE0*)((RefCount_141299DE0*)new (pMemory) Block_14129EA60(*(const Key_14129EA60*)(&tName), *(const Key_14129EA60*)(&tHelp), *(const unsigned char*)(&nValue), *(const Flags_14129EA60*)(&nFlags)));
    Shared_141299DE0 tNew(&pBlock->tVar, (RefCount_141299DE0*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
