// 0x00000001406E4B10  drop the expired listeners and the given one from an owner's weak listener list
#include <intrin.h>
struct RefCount_1406E4B10
{
    virtual void unk0x00();
    virtual void unk0x08();
    virtual void Destroy();      // +0x10
    virtual void DeleteThis();   // +0x18
    long volatile nUses;         // +0x08
    long volatile nWeaks;        // +0x0C
};
struct Listener_1406E4B10;
struct WeakEntry_1406E4B10
{
    Listener_1406E4B10* pObj;
    RefCount_1406E4B10* pRep;
};
struct WeakArray_1406E4B10
{
    WeakEntry_1406E4B10* pData;
    unsigned long long nSize;
};
struct Owner_1406E4B10
{
    char pad[0x130];
    WeakArray_1406E4B10 tListeners;  // +0x130
};
WeakEntry_1406E4B10* sub_00000001406E7FE0(WeakArray_1406E4B10* pArray, WeakEntry_1406E4B10* pEntry); // 0x00000001406E7FE0

struct Locked_1406E4B10
{
    Listener_1406E4B10* pObj;
    RefCount_1406E4B10* pRep;
    explicit Locked_1406E4B10(const WeakEntry_1406E4B10& tWeak) : pObj(nullptr), pRep(tWeak.pRep)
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
    ~Locked_1406E4B10()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

// 0x00000001406E4B10
void sub_00000001406E4B10(Owner_1406E4B10* pOwner, Listener_1406E4B10* pListener)
{
    WeakArray_1406E4B10* pArray = &pOwner->tListeners;
    for (WeakEntry_1406E4B10* pEntry = pArray->pData; pEntry != pArray->pData + pArray->nSize;)
    {
        Locked_1406E4B10 tLocked(*pEntry);
        if (tLocked.pObj && tLocked.pObj != pListener)
            ++pEntry;
        else
            pEntry = sub_00000001406E7FE0(pArray, pEntry);
    }
}
