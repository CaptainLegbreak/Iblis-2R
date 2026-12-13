extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" char _InterlockedCompareExchange8(char volatile* pDestination, char nExchange, char nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange8)

struct Shared_0000000140847EF0
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
    char volatile bStarted;                 // 0xC8
};

void sub_0000000140950B20(Shared_0000000140847EF0* pShared);   // 0x0000000140950B20
void sub_0000000140950CC0(Shared_0000000140847EF0* pShared);   // 0x0000000140950CC0
// iblis: differs called here with the shared object in rcx (as 0x140847F70 does); the other units only forward to it with no arguments
struct Ref_0000000140847EF0
{
    Ref_0000000140847EF0(Shared_0000000140847EF0* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_0000000140847EF0(const Ref_0000000140847EF0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    ~Ref_0000000140847EF0()
    {
        if (pShared)
            sub_0000000140950CC0(pShared);
    }
    Shared_0000000140847EF0* pShared;
};

struct Owner_0000000140847EF0
{
    void* pVtbl;
    Shared_0000000140847EF0* pShared;                   // 0x08
};

static inline bool StartOnce_0000000140847EF0(Ref_0000000140847EF0 tRef)
{
    if (_InterlockedCompareExchange8(&tRef.pShared->bStarted, 1, 0) == 0)
    {
        sub_0000000140950B20(tRef.pShared);
        return true;
    }
    return false;
}

// Starts the owner's shared job the first time it is asked; returns whether this call started it.
// 0x0000000140847EF0
bool sub_0000000140847EF0(Owner_0000000140847EF0* pOwner)
{
    Ref_0000000140847EF0 tRef(pOwner->pShared);
    return StartOnce_0000000140847EF0(tRef);
}
