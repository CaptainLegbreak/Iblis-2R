// Move constructor of a pair of references: takes over the first one, and copies the second one, which is dropped
// when its object has already expired.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

#include <new>

namespace
{
// Internal linkage so the compiler knows which registers the call leaves alone, as the linker did.
struct RefCount_140550060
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

struct WeakRef_140550060
{
    void* pObject;                  // 0x00
    RefCount_140550060* pRep;       // 0x08

    WeakRef_140550060(WeakRef_140550060&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct SharedRef_140550060
{
    void* pObject;                  // 0x00
    RefCount_140550060* pRep;       // 0x08

    SharedRef_140550060(const SharedRef_140550060& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddRefNotZero())
            pObject = nullptr;
    }
};

struct Handle_140550060
{
    WeakRef_140550060 tWeak;        // 0x00
    SharedRef_140550060 tShared;    // 0x10
    int nValue;                     // 0x20

    // 0x0000000140550060
    __declspec(noinline) Handle_140550060(Handle_140550060&& tOther)
        : tWeak((WeakRef_140550060&&)tOther.tWeak), tShared(tOther.tShared), nValue(tOther.nValue)
    {
    }
};

}

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_000000014164CDE0[];   // 0x000000014164CDE0

struct Callable_140561EA0
{
    void** pVtbl;                           // 0x00
    Handle_140550060 tPayload;              // 0x08
};

// Moves the stored callable into pWhere: the base table while its handle moves, then its own table.
// 0x0000000140561EA0
Callable_140561EA0* sub_0000000140561EA0(Callable_140561EA0* pThis, Callable_140561EA0* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tPayload) Handle_140550060((Handle_140550060&&)pThis->tPayload);
    pWhere->pVtbl = (void**)g_000000014164CDE0;
    return pWhere;
}
