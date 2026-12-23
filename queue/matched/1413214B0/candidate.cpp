// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_1413214B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_1413214B0
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_1413214B0
{
    CVar_1413214B0* pObject;        // 0x00
    RefCount_1413214B0* pRep;       // 0x08

    Shared_1413214B0(CVar_1413214B0* pNew, RefCount_1413214B0* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_1413214B0(const Shared_1413214B0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_1413214B0* pCount = pRep)
        {
            _ReadWriteBarrier();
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
    Shared_1413214B0(Shared_1413214B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_1413214B0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1413214B0* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_1413214B0& tOther)
    {
        CVar_1413214B0* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_1413214B0* volatile*)&tOther.pObject = pOld;
        RefCount_1413214B0* pOldRep = *(RefCount_1413214B0* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;

    }
    __forceinline void Assign(const Shared_1413214B0& tOther) { Shared_1413214B0(tOther).Swap(*this); }
};
// The value travels as a small class, which the compiler leaves in the caller's slot instead of copying it below the cookie.
struct W
{
    long long v; W(long long a) : v(a) {} long long Get() const { return v; }
};
struct Key_141325980
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_1413214B0
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_1413214B0 tVar;            // 0x10
};
struct Value_141325980;
struct Flags_141325980;
struct Block_141325980
{
    Block_141325980(const Key_141325980& tName, const Key_141325980& tHelp, const Value_141325980& n, const Flags_141325980& nFlags);   // 0x0000000141325980
};
struct Registry_141324320
{
    void sub_0000000141324320(const Key_141325980& tName, const Key_141325980& tHelp, long long value, int nFlags, Shared_1413214B0& tOut);   // 0x0000000141324320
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
extern void* g_00000001417F7A68[];   // 0x00000001417F7A68

// The variable's registration, run once a registry exists.
struct Pending_1413214B0
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_1413214B0 tVar;          // 0x08
    Shared_1413214B0* pOut;         // 0x18

    __forceinline Pending_1413214B0(Shared_1413214B0&& tFrom, Shared_1413214B0* pTo) : tVar(static_cast<Shared_1413214B0&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_00000001417F7A68;
    }
};
struct Entry_140069B10
{
    char aData[0x28];

    __forceinline Entry_140069B10(const Shared_1413214B0& tVar, Shared_1413214B0& tOut)
    {
        Pending_1413214B0* pPending = (Pending_1413214B0*)aData;
        pPending->Pending_1413214B0::Pending_1413214B0(Shared_1413214B0(tVar), &tOut);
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
struct Registries_1413214B0
{
    Vector_140069B10 aPending;      // 0x00
    Registry_141324320*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_141324320*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_00000001413214B0(const Key_141325980& tName, const Key_141325980& tHelp, W value, int nFlags, Shared_1413214B0& tOut);
};

// 0x00000001413214B0
void Registries_1413214B0::sub_00000001413214B0(const Key_141325980& tName, const Key_141325980& tHelp, W value, int nFlags, Shared_1413214B0& tOut)
{
    const unsigned long long nHave = nCount;
    const long long nCopy = value.v;
    if (nHave)
        _ReadWriteBarrier();
    if (nHave != 0)
    {
        _ReadWriteBarrier();
        Back()->sub_0000000141324320(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_1413214B0* pBlock = !pMemory ? nullptr : (Block_1413214B0*)((RefCount_1413214B0*)new (pMemory) Block_141325980(*(const Key_141325980*)(&tName), *(const Key_141325980*)(&tHelp), *(const Value_141325980*)((const long long*)&value), *(const Flags_141325980*)(&nFlags)));
    Shared_1413214B0 tNew(&pBlock->tVar, (RefCount_1413214B0*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
