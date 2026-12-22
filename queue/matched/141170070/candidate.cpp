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
struct Object_14116B0D0;
int sub_000000014116B0D0(Object_14116B0D0* pObject, void* pArgument, unsigned short nValue);   // 0x000000014116B0D0

// Drops one use of the shared object, destroying it (and its count block) on the last ones.
inline void Release_141170070(SharedPtr_00000001411702B0& tShared)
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

// Passes the request to the shared object; 0x3F4 when there is none.
// 0x0000000141170070
int sub_0000000141170070(void* pUnused1, void* pUnused2, void* pArgument, unsigned short nValue)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {
        SharedPtr_00000001411702B0 tShared;
        sub_0000000141162AA0(&tShared);
        if (tShared.pObject)
        {
            int nResult = sub_000000014116B0D0((Object_14116B0D0*)tShared.pObject, pArgument, nValue);
            Release_141170070(tShared);
            return nResult;
        }
        Release_141170070(tShared);
        return 0x3F4;
    }();
}
