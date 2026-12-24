// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include "D2R/Allocator.h"
#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)


extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_14129A320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_14129A320
{
    char _unk0x00[0x188];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14129A320
{
    CVar_14129A320* pObject;        // 0x00
    RefCount_14129A320* pRep;       // 0x08

    Shared_14129A320(CVar_14129A320* pNew, RefCount_14129A320* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_14129A320(const Shared_14129A320& tOther)
    {
        pObject = tOther.pObject;
        _ReadWriteBarrier(); pRep = tOther.pRep; 
        if (RefCount_14129A320* pCount = pRep)
        {
            _ReadWriteBarrier(); long nUses = pCount->nUses;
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
    Shared_14129A320(Shared_14129A320&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_14129A320()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14129A320* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14129A320& tOther)
    {
        CVar_14129A320* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_14129A320* volatile*)&tOther.pObject = pOld;
        RefCount_14129A320* pOldRep = *(RefCount_14129A320* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_14129A320& tOther) { Shared_14129A320(tOther).Swap(*this); }
};
struct Key_1400845E0
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
struct VarOf_14129A320
{
    char _unk0x00[0x188];

    VarOf_14129A320(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long nValue, int nFlags);   // 0x000000014129FD70
};
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
// The reference counts, set by the base's constructor; the derived class's table goes in after them.
struct BlockBase_14129A320
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C

    BlockBase_14129A320() : nUses(1), nWeaks(1) { pVtbl = (void* const*)g_0000000141709BC8; }
};
struct Block_14129A320 : BlockBase_14129A320
{
    VarOf_14129A320 tVar;                   // 0x10

    Block_14129A320(const Key_1400845E0& tName, const Key_1400845E0& tHelp, const unsigned long long& nValue, const int& nFlags)
        : tVar(tName, tHelp, nValue, nFlags) {}
};
struct Registry_14129C5C0
{
    void sub_000000014129C5C0(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long value, int nFlags, Shared_14129A320& tOut);   // 0x000000014129C5C0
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
extern void* g_000000014170A850[];   // 0x000000014170A850

// The variable's registration, run once a registry exists.
struct Pending_14129A320
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_14129A320 tVar;          // 0x08
    Shared_14129A320* pOut;         // 0x18

    __forceinline Pending_14129A320(Shared_14129A320&& tFrom, Shared_14129A320* pTo) : tVar(static_cast<Shared_14129A320&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_000000014170A850;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_14129A320& tVar, Shared_14129A320& tOut)
    {
        Pending_14129A320* pPending = (Pending_14129A320*)aData;
        pPending->Pending_14129A320::Pending_14129A320(Shared_14129A320(tVar), &tOut);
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
struct Registries_14129A320
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129C5C0*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129C5C0*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_000000014129A320(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long value, int nFlags, Shared_14129A320& tOut);
};

// 0x000000014129A320
// The original's only caller passes 0, which link-time code generation built in.
void Registries_14129A320::sub_000000014129A320(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long /*value*/, int nFlags, Shared_14129A320& tOut)
{
    if (!Empty())
    {
        Back()->sub_000000014129C5C0(tName, tHelp, 0, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_14129A320* pBlock = !pMemory ? nullptr : new (pMemory) Block_14129A320(tName, tHelp, 0, nFlags); 
    Shared_14129A320 tNew((CVar_14129A320*)&pBlock->tVar, (RefCount_14129A320*)pBlock); 
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
