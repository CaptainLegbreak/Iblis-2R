// Move constructor of a pair of references: takes over the first one, and copies the second one, which is dropped
// when its object has already expired.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

#include <new>

namespace
{
// Internal linkage so the compiler knows which registers the call leaves alone, as the linker did.
struct RefCount_1405BEB00
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    bool AddRefNotZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct WeakRef_1405BEB00
{
    void* pObject;                  // 0x00
    RefCount_1405BEB00* pRep;       // 0x08

    WeakRef_1405BEB00(WeakRef_1405BEB00&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct SharedRef_1405BEB00
{
    void* pObject;                  // 0x00
    RefCount_1405BEB00* pRep;       // 0x08

    SharedRef_1405BEB00(const SharedRef_1405BEB00& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddRefNotZero())
            pObject = nullptr;
    }
};

struct Handle_1405BEB00
{
    WeakRef_1405BEB00 tWeak;        // 0x00
    SharedRef_1405BEB00 tShared;    // 0x10
    int nValue;                     // 0x20

    // 0x00000001405BEB00
    __declspec(noinline) Handle_1405BEB00(Handle_1405BEB00&& tOther)
        : tWeak((WeakRef_1405BEB00&&)tOther.tWeak), tShared(tOther.tShared), nValue(tOther.nValue)
    {
    }
};

}

extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_0000000141739918[];   // 0x0000000141739918

struct Callable_1405D0A50
{
    void** pVtbl;                           // 0x00
    Handle_1405BEB00 tPayload;              // 0x08
};

// Moves the stored callable into pWhere: the base table while its handle moves, then its own table.
// 0x00000001405D0A50
Callable_1405D0A50* sub_00000001405D0A50(Callable_1405D0A50* pThis, Callable_1405D0A50* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_0000000141717B20);
    new (&pWhere->tPayload) Handle_1405BEB00((Handle_1405BEB00&&)pThis->tPayload);
    pWhere->pVtbl = (void**)g_0000000141739918;
    return pWhere;
}
