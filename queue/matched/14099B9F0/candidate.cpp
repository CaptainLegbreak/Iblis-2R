extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Owner_14099B9F0
{
    char pad00[0x348];
    char tList348[8];   // 0x348
};

struct Owner_99CB80
{
    void sub_000000014099CB80(void*context);   // 0x000000014099CB80
};

struct Handle_14099B9F0
{
    char pad00[0x10];
    void* pObject;                            // 0x10
    RefCount_0000000140847080* pRefCount;     // 0x18
};

// Unregisters the held object from the owner's list, then drops the shared reference.
// 0x000000014099B9F0
void sub_000000014099B9F0(Handle_14099B9F0* pThis, Owner_14099B9F0* pOwner)
{
    if (!pThis->pObject)
        return;
    ((Owner_99CB80*)(pThis->pObject))->sub_000000014099CB80(pOwner->tList348);
    RefCount_0000000140847080* pRefCount = pThis->pRefCount;
    pThis->pObject = nullptr;
    pThis->pRefCount = nullptr;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
