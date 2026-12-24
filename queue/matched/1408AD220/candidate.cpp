
#include <intrin.h>

struct RefCount_00000001408AD220
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_00000001408AD220
{
    int n0;
    int nId;    // 0x04
};

// A shared pointer filled in by the lookup.
struct Shared_00000001408AD220
{
    Entry_00000001408AD220* p = nullptr;          // 0x00
    RefCount_00000001408AD220* pRep = nullptr;    // 0x08

    __forceinline ~Shared_00000001408AD220()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                RefCount_00000001408AD220* pLocal = pRep;
                pLocal->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pLocal->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

void sub_00000001408ACF80(void* pA, void* pB, Shared_00000001408AD220* pOut);   // 0x00000001408ACF80

// Looks the entry up and returns its id, or -1 when there is none.
// 0x00000001408AD220
int sub_00000001408AD220(void* pA, void* pB)
{
    Shared_00000001408AD220 tShared;
    sub_00000001408ACF80(pA, pB, &tShared);
    return tShared.p ? tShared.p->nId : -1;
}
