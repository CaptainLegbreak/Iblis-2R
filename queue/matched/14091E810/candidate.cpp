extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_000000014091E810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_000000014091E810
{
    int n0;
    int nId;    // 0x04
};

// A shared pointer filled in by the lookup.
struct Shared_000000014091E810
{
    Entry_000000014091E810* p = nullptr;          // 0x00
    RefCount_000000014091E810* pRep = nullptr;    // 0x08

    __forceinline ~Shared_000000014091E810()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                RefCount_000000014091E810* pLocal = pRep;
                pLocal->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pLocal->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

void sub_000000014091E570(void* pA, void* pB, Shared_000000014091E810* pOut);   // 0x000000014091E570

// Looks the entry up and returns its id, or -1 when there is none.
// 0x000000014091E810
int sub_000000014091E810(void* pA, void* pB)
{
    Shared_000000014091E810 tShared;
    sub_000000014091E570(pA, pB, &tShared);
    return tShared.p ? tShared.p->nId : -1;
}
