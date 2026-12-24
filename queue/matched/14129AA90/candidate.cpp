// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_14129AA90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_14129AA90
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14129AA90
{
    CVar_14129AA90* pObject;        // 0x00
    RefCount_14129AA90* pRep;       // 0x08

    Shared_14129AA90(CVar_14129AA90* pNew, RefCount_14129AA90* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_14129AA90(const Shared_14129AA90& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_14129AA90* pCount = pRep)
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
    Shared_14129AA90(Shared_14129AA90&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_14129AA90()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14129AA90* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14129AA90& tOther)
    {
        CVar_14129AA90* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_14129AA90* volatile*)&tOther.pObject = pOld;
        RefCount_14129AA90* pOldRep = *(RefCount_14129AA90* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_14129AA90& tOther) { Shared_14129AA90(tOther).Swap(*this); }
};
struct Key_14129F1F0
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_14129AA90
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_14129AA90 tVar;            // 0x10
};
struct Flags_14129F1F0;
struct Block_14129F1F0
{
    Block_14129F1F0(const Key_14129F1F0& tName, const Key_14129F1F0& tHelp, const unsigned char& n, const Flags_14129F1F0& nFlags);   // 0x000000014129F1F0
};
struct Registry_14129D390
{
    void sub_000000014129D390(const Key_14129F1F0& tName, const Key_14129F1F0& tHelp, bool nValue, int nFlags, Shared_14129AA90& tOut);   // 0x000000014129D390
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
extern void* g_000000014170A540[];   // 0x000000014170A540

// The variable's registration, run once a registry exists.
struct Pending_14129AA90
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_14129AA90 tVar;          // 0x08
    Shared_14129AA90* pOut;         // 0x18

    __forceinline Pending_14129AA90(Shared_14129AA90&& tFrom, Shared_14129AA90* pTo) : tVar(static_cast<Shared_14129AA90&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_000000014170A540;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_14129AA90& tVar, Shared_14129AA90& tOut)
    {
        Pending_14129AA90* pPending = (Pending_14129AA90*)aData;
        pPending->Pending_14129AA90::Pending_14129AA90(Shared_14129AA90(tVar), &tOut);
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
struct Registries_14129AA90
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129D390*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129D390*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_000000014129AA90(const Key_14129F1F0& tName, const Key_14129F1F0& tHelp, bool nValue, int nFlags, Shared_14129AA90& tOut);
};

// 0x000000014129AA90
void Registries_14129AA90::sub_000000014129AA90(const Key_14129F1F0& tName, const Key_14129F1F0& tHelp, bool nValue, int nFlags, Shared_14129AA90& tOut)
{
    const bool nCopy = nValue;
    if (!Empty())
    {
        Back()->sub_000000014129D390(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_14129AA90* pBlock = !pMemory ? nullptr : (Block_14129AA90*)((RefCount_14129AA90*)new (pMemory) Block_14129F1F0(*(const Key_14129F1F0*)(&tName), *(const Key_14129F1F0*)(&tHelp), *(const unsigned char*)(&nValue), *(const Flags_14129F1F0*)(&nFlags)));
    Shared_14129AA90 tNew(&pBlock->tVar, (RefCount_14129AA90*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
