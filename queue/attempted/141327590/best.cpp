// Drops the shared reference held at 0x18 unless the state at 0x10 reads 1, then rebuilds through 0x1413226E0.
#include <intrin.h>
class RefCount_0000000141327590
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedPtr_0000000141327590
{
    void* pObject;                              // 0x00
    RefCount_0000000141327590* pRefCount;       // 0x08
    SharedPtr_0000000141327590() : pObject(nullptr), pRefCount(nullptr) {}
    SharedPtr_0000000141327590(SharedPtr_0000000141327590&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    ~SharedPtr_0000000141327590()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000141327590* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
    void Reset()
    {
        SharedPtr_0000000141327590 tOld(static_cast<SharedPtr_0000000141327590&&>(*this));
    }
};
// non-original: volatile keeps the state read in a register before the compare.
struct State_0000000141327590
{
    char unk0x00[0x08];
    volatile int nState;                        // 0x08
};
struct Data_0000000141327590
{
    char unk0x00[0x08];
    char aFirst[0x28];                          // 0x08
    char aSecond[0x78];                         // 0x30
    int nA8;                                    // 0xA8
    char unkAC[0x17C - 0xAC];
    int n17C;                                   // 0x17C
};
struct Owner_0000000141327590
{
    char unk0x00[0x08];
    Data_0000000141327590* pData;               // 0x08
    State_0000000141327590* pState;             // 0x10
    SharedPtr_0000000141327590* pShared;        // 0x18
};
void sub_00000001413226E0(void* pTarget, void* pFirst, void* pSecond, int n17C, int nA8, SharedPtr_0000000141327590* pShared);   // 0x00000001413226E0
// 0x0000000141327590
void sub_0000000141327590(Owner_0000000141327590* pOwner, void* pTarget)
{
    if (pOwner->pState && pOwner->pState->nState == 1)
        return;
    pOwner->pShared->Reset();
    sub_00000001413226E0(pTarget, pOwner->pData->aFirst, pOwner->pData->aSecond, pOwner->pData->n17C, pOwner->pData->nA8, pOwner->pShared);
}
