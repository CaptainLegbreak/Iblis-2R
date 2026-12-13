// Looks up the shared object and stores a value at 0x28 on it, then drops the reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000141170000
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_0000000141170000;

struct SharedPtr_0000000141170000
{
    Object_0000000141170000* pObject;               // 0x00
    RefCount_0000000141170000* pRefCount;           // 0x08
};

void sub_0000000141162AA0(SharedPtr_0000000141170000* pResult);   // 0x0000000141162AA0
struct Object_0000000141170000
{
    char pad00[0x28];
    int nValue;     // 0x28
};

// 0x0000000141170000
void sub_0000000141170000(void* pThis, void* pUnused, int nValue)
{
    SharedPtr_0000000141170000 tShared;
    sub_0000000141162AA0(&tShared);
    Object_0000000141170000* pObject = tShared.pObject;
    RefCount_0000000141170000* pCount = tShared.pRefCount;
    if (pObject)
        pObject->nValue = nValue;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        RefCount_0000000141170000* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}
