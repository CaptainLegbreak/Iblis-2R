extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;
    long nWeaks;
};

struct Owner
{
    char aPadding[0x258];
    void* pObject;
    RefCount* pRefCount;
};

// 0x00000001412B8A90
void sub_00000001412B8A90(Owner* pOwner)
{
    RefCount* pRefCount = pOwner->pRefCount;
    pOwner->pObject = nullptr;
    pOwner->pRefCount = nullptr;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
    {
        pRefCount->DeleteThis();
    }
}
