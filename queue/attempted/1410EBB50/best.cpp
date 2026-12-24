// Looks up the shared object and stores a value at 0x28 on it, then drops the reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001410EBB50
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_00000001410EBB50;

struct SharedPtr_00000001410EBB50
{
    Object_00000001410EBB50* pObject;               // 0x00
    RefCount_00000001410EBB50* pRefCount;           // 0x08
};

void sub_00000001410DE620(SharedPtr_00000001410EBB50* pResult);   // 0x00000001410DE620
struct Object_00000001410EBB50
{
    char pad00[0x28];
    int nValue;     // 0x28
};

// 0x00000001410EBB50
void sub_00000001410EBB50(void* pThis, void* pUnused, int nValue)
{
    SharedPtr_00000001410EBB50 tShared;
    sub_00000001410DE620(&tShared);
    Object_00000001410EBB50* pObject = tShared.pObject;
    RefCount_00000001410EBB50* pCount = tShared.pRefCount;
    if (pObject)
        pObject->nValue = nValue;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        RefCount_00000001410EBB50* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}
