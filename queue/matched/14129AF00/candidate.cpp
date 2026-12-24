// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include <new>

#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_14129AF00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_14129AF00
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14129AF00
{
    CVar_14129AF00* pObject;        // 0x00
    RefCount_14129AF00* pRep;       // 0x08

    Shared_14129AF00(CVar_14129AF00* pNew, RefCount_14129AF00* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_14129AF00(const Shared_14129AF00& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (RefCount_14129AF00* pCount = pRep)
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
    Shared_14129AF00(Shared_14129AF00&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_14129AF00()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14129AF00* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14129AF00& tOther)
    {
        CVar_14129AF00* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_14129AF00* volatile*)&tOther.pObject = pOld;
        RefCount_14129AF00* pOldRep = *(RefCount_14129AF00* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;

    }
    __forceinline void Assign(const Shared_14129AF00& tOther) { Shared_14129AF00(tOther).Swap(*this); }
};
// The value travels as a small class, which the compiler leaves in the caller's slot instead of copying it below the cookie.
struct W
{
    long long v; W(long long a) : v(a) {} long long Get() const { return v; }
};
struct Key_14129F3D0
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// The reference counts with the variable behind them.
struct Block_14129AF00
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    CVar_14129AF00 tVar;            // 0x10
};
struct Value_14129F3D0;
struct Flags_14129F3D0;
struct Block_14129F3D0
{
    Block_14129F3D0(const Key_14129F3D0& tName, const Key_14129F3D0& tHelp, const Value_14129F3D0& n, const Flags_14129F3D0& nFlags);   // 0x000000014129F3D0
};
struct Registry_14129DD70
{
    void sub_000000014129DD70(const Key_14129F3D0& tName, const Key_14129F3D0& tHelp, long long value, int nFlags, Shared_14129AF00& tOut);   // 0x000000014129DD70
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
extern void* g_000000014170A7F0[];   // 0x000000014170A7F0

// The variable's registration, run once a registry exists.
struct Pending_14129AF00
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_14129AF00 tVar;          // 0x08
    Shared_14129AF00* pOut;         // 0x18

    __forceinline Pending_14129AF00(Shared_14129AF00&& tFrom, Shared_14129AF00* pTo) : tVar(static_cast<Shared_14129AF00&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_000000014170A7F0;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_14129AF00& tVar, Shared_14129AF00& tOut)
    {
        Pending_14129AF00* pPending = (Pending_14129AF00*)aData;
        pPending->Pending_14129AF00::Pending_14129AF00(Shared_14129AF00(tVar), &tOut);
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
struct Registries_14129AF00
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129DD70*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129DD70*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_000000014129AF00(const Key_14129F3D0& tName, const Key_14129F3D0& tHelp, W value, int nFlags, Shared_14129AF00& tOut);
};

// 0x000000014129AF00
void Registries_14129AF00::sub_000000014129AF00(const Key_14129F3D0& tName, const Key_14129F3D0& tHelp, W value, int nFlags, Shared_14129AF00& tOut)
{
    const unsigned long long nHave = nCount;
    const long long nCopy = value.v;
    if (nHave)
        _ReadWriteBarrier();
    if (nHave != 0)
    {
        _ReadWriteBarrier();
        Back()->sub_000000014129DD70(tName, tHelp, nCopy, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_14129AF00* pBlock = !pMemory ? nullptr : (Block_14129AF00*)((RefCount_14129AF00*)new (pMemory) Block_14129F3D0(*(const Key_14129F3D0*)(&tName), *(const Key_14129F3D0*)(&tHelp), *(const Value_14129F3D0*)((const long long*)&value), *(const Flags_14129F3D0*)(&nFlags)));
    Shared_14129AF00 tNew(&pBlock->tVar, (RefCount_14129AF00*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
