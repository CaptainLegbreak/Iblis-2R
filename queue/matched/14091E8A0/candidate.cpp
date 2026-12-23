
#include <cstdint>

#include <intrin.h>

struct RefCount_000000014091E8A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_000000014091E8A0
{
    int n0;
    int nId;    // 0x04
};

// A shared pointer filled in by the lookup.
struct Handle_14091E6E0
{
    Entry_000000014091E8A0* p = nullptr;          // 0x00
    RefCount_000000014091E8A0* pRep = nullptr;    // 0x08

    __forceinline ~Handle_14091E6E0()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                RefCount_000000014091E8A0* pLocal = pRep;
                pLocal->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pLocal->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct Owner_14091E6E0;
void sub_000000014091E6E0(Owner_14091E6E0* pThis, uint64_t nKey, Handle_14091E6E0* pResult);   // 0x000000014091E6E0

// Looks the entry up and returns its id, or -1 when there is none.
// 0x000000014091E8A0
int sub_000000014091E8A0(void* pA, void* pB)
{
    Handle_14091E6E0 tShared;
    sub_000000014091E6E0((Owner_14091E6E0*)pA, (unsigned long long)pB, &tShared);
    return tShared.p ? tShared.p->nId : -1;
}
