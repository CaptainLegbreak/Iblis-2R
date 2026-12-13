extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001411702B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001411702B0
{
    void* pObject;                                  // 0x00
    RefCount_00000001411702B0* pRefCount;           // 0x08
};

void sub_0000000141162AA0(SharedPtr_00000001411702B0* pResult);   // 0x0000000141162AA0
void sub_000000014116B500(void* pObject);   // 0x000000014116B500

// 0x00000001411702B0
void sub_00000001411702B0()
{
    SharedPtr_00000001411702B0 tShared;
    sub_0000000141162AA0(&tShared);
    if (tShared.pObject)
        sub_000000014116B500(tShared.pObject);
    if (tShared.pRefCount && _InterlockedExchangeAdd(&tShared.pRefCount->nUses, -1) == 1)
    {
        RefCount_00000001411702B0* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}
