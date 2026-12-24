// 0x0000000140674EE0  drop the expired listeners and the given one from an owner's weak listener list
#include <intrin.h>
struct RefCount_140674EE0
{
    virtual void unk0x00();
    virtual void unk0x08();
    virtual void Destroy();      // +0x10
    virtual void DeleteThis();   // +0x18
    long volatile nUses;         // +0x08
    long volatile nWeaks;        // +0x0C
};
struct Listener_140674EE0;
struct WeakEntry_140674EE0
{
    Listener_140674EE0* pObj;
    RefCount_140674EE0* pRep;
};
struct WeakArray_140674EE0
{
    WeakEntry_140674EE0* pData;
    unsigned long long nSize;
};
struct Owner_140674EE0
{
    char pad[0x130];
    WeakArray_140674EE0 tListeners;  // +0x130
};
WeakEntry_140674EE0* sub_00000001406783B0(WeakArray_140674EE0* pArray, WeakEntry_140674EE0* pEntry); // 0x00000001406783B0

struct Locked_140674EE0
{
    Listener_140674EE0* pObj;
    RefCount_140674EE0* pRep;
    explicit Locked_140674EE0(const WeakEntry_140674EE0& tWeak) : pObj(nullptr), pRep(tWeak.pRep)
    {
        if (pRep)
        {
            for (;;)
            {
                long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(const_cast<long*>(&pRep->nUses)));
                if (nCount == 0)
                {
                    pRep = nullptr;
                    return;
                }
                if (_InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount) == nCount)
                    break;
            }
            pObj = tWeak.pObj;
        }
    }
    ~Locked_140674EE0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

// 0x0000000140674EE0
void sub_0000000140674EE0(Owner_140674EE0* pOwner, Listener_140674EE0* pListener)
{
    WeakArray_140674EE0* pArray = &pOwner->tListeners;
    for (WeakEntry_140674EE0* pEntry = pArray->pData; pEntry != pArray->pData + pArray->nSize;)
    {
        Locked_140674EE0 tLocked(*pEntry);
        if (tLocked.pObj && tLocked.pObj != pListener)
            ++pEntry;
        else
            pEntry = sub_00000001406783B0(pArray, pEntry);
    }
}
