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
struct Object_14116FF30
{
    char _unk0x00[0x28];
    int nValue;                                     // 0x28
};

// Drops one use of the shared object, destroying it (and its count block) on the last ones.
inline void Release_14116FF30(SharedPtr_00000001411702B0& tShared)
{
    if (tShared.pRefCount && _InterlockedExchangeAdd(&tShared.pRefCount->nUses, -1) == 1)
    {
        RefCount_00000001411702B0* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}

// The shared object's value, or 1012 when there is none.
// 0x000000014116FF30
int sub_000000014116FF30()
{
    SharedPtr_00000001411702B0 tShared;
    sub_0000000141162AA0(&tShared);
    if (tShared.pObject)
    {
        int nValue = ((Object_14116FF30*)tShared.pObject)->nValue;
        Release_14116FF30(tShared);
        return nValue;
    }
    Release_14116FF30(tShared);
    return 0x3F4;
}
