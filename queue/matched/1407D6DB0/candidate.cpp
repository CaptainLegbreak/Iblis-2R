extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" char _InterlockedCompareExchange8(char volatile* pDestination, char nExchange, char nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange8)

struct Object_1408DF230
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
    char volatile bStarted;                 // 0xC8
};

void sub_00000001408DF230(Object_1408DF230* pObject);   // 0x00000001408DF230
void Release(Object_1408DF230* pShared);   // 0x00000001408DF3D0
// iblis: differs called here with the shared object in rcx (as 0x1407D6E30 does); the other units only forward to it with no arguments
struct Ref_00000001407D6DB0
{
    Ref_00000001407D6DB0(Object_1408DF230* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_00000001407D6DB0(const Ref_00000001407D6DB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    ~Ref_00000001407D6DB0()
    {
        if (pShared)
            Release(pShared);
    }
    Object_1408DF230* pShared;
};

struct Owner_00000001407D6DB0
{
    void* pVtbl;
    Object_1408DF230* pShared;                   // 0x08
};

static inline bool StartOnce_00000001407D6DB0(Ref_00000001407D6DB0 tRef)
{
    if (_InterlockedCompareExchange8(&tRef.pShared->bStarted, 1, 0) == 0)
    {
        sub_00000001408DF230(tRef.pShared);
        return true;
    }
    return false;
}

// Starts the owner's shared job the first time it is asked; returns whether this call started it.
// 0x00000001407D6DB0
bool sub_00000001407D6DB0(Owner_00000001407D6DB0* pOwner)
{
    Ref_00000001407D6DB0 tRef(pOwner->pShared);
    return StartOnce_00000001407D6DB0(tRef);
}
