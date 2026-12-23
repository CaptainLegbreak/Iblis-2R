// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include "D2R/Allocator.h"
#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)


extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_1413208D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_1413208D0
{
    char _unk0x00[0x188];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_1413208D0
{
    CVar_1413208D0* pObject;        // 0x00
    RefCount_1413208D0* pRep;       // 0x08

    Shared_1413208D0(CVar_1413208D0* pNew, RefCount_1413208D0* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_1413208D0(const Shared_1413208D0& tOther)
    {
        pObject = tOther.pObject;
        _ReadWriteBarrier(); pRep = tOther.pRep; 
        if (RefCount_1413208D0* pCount = pRep)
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
    Shared_1413208D0(Shared_1413208D0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_1413208D0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1413208D0* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_1413208D0& tOther)
    {
        CVar_1413208D0* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_1413208D0* volatile*)&tOther.pObject = pOld;
        RefCount_1413208D0* pOldRep = *(RefCount_1413208D0* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_1413208D0& tOther) { Shared_1413208D0(tOther).Swap(*this); }
};
struct Key_140095180
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
struct VarOf_1413208D0
{
    char _unk0x00[0x188];

    VarOf_1413208D0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long nValue, int nFlags);   // 0x0000000141326320
};
extern void* g_00000001417F7198[];   // 0x00000001417F7198
// The reference counts, set by the base's constructor; the derived class's table goes in after them.
struct BlockBase_1413208D0
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C

    BlockBase_1413208D0() : nUses(1), nWeaks(1) { pVtbl = (void* const*)g_00000001417F7198; }
};
struct Block_1413208D0 : BlockBase_1413208D0
{
    VarOf_1413208D0 tVar;                   // 0x10

    Block_1413208D0(const Key_140095180& tName, const Key_140095180& tHelp, const unsigned long long& nValue, const int& nFlags)
        : tVar(tName, tHelp, nValue, nFlags) {}
};
struct Registry_141322B70
{
    void sub_0000000141322B70(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long value, int nFlags, Shared_1413208D0& tOut);   // 0x0000000141322B70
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
extern void* g_00000001417F7828[];   // 0x00000001417F7828

// The variable's registration, run once a registry exists.
struct Pending_1413208D0
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_1413208D0 tVar;          // 0x08
    Shared_1413208D0* pOut;         // 0x18

    __forceinline Pending_1413208D0(Shared_1413208D0&& tFrom, Shared_1413208D0* pTo) : tVar(static_cast<Shared_1413208D0&&>(tFrom)), pOut(pTo)
    {
        tSlot.pVtbl = g_00000001417F7828;
    }
};
struct Entry_140069B10
{
    char aData[0x28];

    __forceinline Entry_140069B10(const Shared_1413208D0& tVar, Shared_1413208D0& tOut)
    {
        Pending_1413208D0* pPending = (Pending_1413208D0*)aData;
        pPending->Pending_1413208D0::Pending_1413208D0(Shared_1413208D0(tVar), &tOut);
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
struct Registries_1413208D0
{
    Vector_140069B10 aPending;      // 0x00
    Registry_141322B70*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_141322B70*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_00000001413208D0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long value, int nFlags, Shared_1413208D0& tOut);
};

// 0x00000001413208D0
// The original's only caller passes 0, which link-time code generation built in.
void Registries_1413208D0::sub_00000001413208D0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long /*value*/, int nFlags, Shared_1413208D0& tOut)
{
    if (!Empty())
    {
        Back()->sub_0000000141322B70(tName, tHelp, 0, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_1413208D0* pBlock = !pMemory ? nullptr : new (pMemory) Block_1413208D0(tName, tHelp, 0, nFlags); 
    Shared_1413208D0 tNew((CVar_1413208D0*)&pBlock->tVar, (RefCount_1413208D0*)pBlock); 
    tOut.Assign(tNew);
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
