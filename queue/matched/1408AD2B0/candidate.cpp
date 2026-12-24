
#include <cstdint>

#include <intrin.h>

struct RefCount_00000001408AD2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_00000001408AD2B0
{
    int n0;
    int nId;    // 0x04
};

// A shared pointer filled in by the lookup.
struct Handle_1408AD0F0
{
    Entry_00000001408AD2B0* p = nullptr;          // 0x00
    RefCount_00000001408AD2B0* pRep = nullptr;    // 0x08

    __forceinline ~Handle_1408AD0F0()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                RefCount_00000001408AD2B0* pLocal = pRep;
                pLocal->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pLocal->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct Owner_1408AD0F0;
void sub_00000001408AD0F0(Owner_1408AD0F0* pThis, uint64_t nKey, Handle_1408AD0F0* pResult);   // 0x00000001408AD0F0

// Looks the entry up and returns its id, or -1 when there is none.
// 0x00000001408AD2B0
int sub_00000001408AD2B0(void* pA, void* pB)
{
    Handle_1408AD0F0 tShared;
    sub_00000001408AD0F0((Owner_1408AD0F0*)pA, (unsigned long long)pB, &tShared);
    return tShared.p ? tShared.p->nId : -1;
}
