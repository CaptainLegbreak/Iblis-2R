// Drops the shared reference held at 0x18 unless the state at 0x10 reads 1, then rebuilds through 0x141323020.
#include <intrin.h>
class RefCount_00000001413272D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};
struct SharedPtr_00000001413272D0
{
    void* pObject;                              // 0x00
    RefCount_00000001413272D0* pRefCount;       // 0x08
    SharedPtr_00000001413272D0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedPtr_00000001413272D0(SharedPtr_00000001413272D0&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    ~SharedPtr_00000001413272D0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001413272D0* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
    void Reset()
    {
        SharedPtr_00000001413272D0 tOld(static_cast<SharedPtr_00000001413272D0&&>(*this));
    }
};
// non-original: volatile keeps the state read in a register before the compare.
struct State_00000001413272D0
{
    char unk0x00[0x08];
    volatile int nState;                        // 0x08
};
struct Data_00000001413272D0
{
    char unk0x00[0x08];
    char aFirst[0x28];                          // 0x08
    char aSecond[0x78];                         // 0x30
    int nA8;                                    // 0xA8
    char unkAC[0x17C - 0xAC];
    int n17C;                                   // 0x17C
};
struct Owner_00000001413272D0
{
    char unk0x00[0x08];
    Data_00000001413272D0* pData;               // 0x08
    State_00000001413272D0* pState;             // 0x10
    SharedPtr_00000001413272D0* pShared;        // 0x18
};
void sub_0000000141323020(void* pTarget, void* pFirst, void* pSecond, int n17C, int nA8, SharedPtr_00000001413272D0* pShared);   // 0x0000000141323020
// 0x00000001413272D0
void sub_00000001413272D0(Owner_00000001413272D0* pOwner, void* pTarget)
{
    if (pOwner->pState && pOwner->pState->nState == 1)
        return;
    pOwner->pShared->Reset();
    sub_0000000141323020(pTarget, pOwner->pData->aFirst, pOwner->pData->aSecond, pOwner->pData->n17C, pOwner->pData->nA8, pOwner->pShared);
}
