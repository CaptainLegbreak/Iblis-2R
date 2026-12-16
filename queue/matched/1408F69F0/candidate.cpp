extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" char _InterlockedCompareExchange8(char volatile* pDestination, char nExchange, char nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange8)

struct Shared_000000014063F490
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
    char volatile bStarted;                 // 0xC8
};

void sub_0000000140642980(Shared_000000014063F490* pShared);   // 0x0000000140916C50
void sub_0000000140642DF0(Shared_000000014063F490* pShared);   // 0x0000000140917800
// iblis: differs its body reads the shared object from rcx (mov r14, rcx), so it takes it as a parameter; the other units only forward to it with no arguments
struct Ref_000000014063F490
{
    Ref_000000014063F490(Shared_000000014063F490* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_000000014063F490(const Ref_000000014063F490& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    ~Ref_000000014063F490()
    {
        if (pShared)
            sub_0000000140642DF0(pShared);
    }
    Shared_000000014063F490* pShared;
};

struct Owner_000000014063F490
{
    void* pVtbl;
    Shared_000000014063F490* pShared;                   // 0x08
};

static inline bool StartOnce_000000014063F490(Ref_000000014063F490 tRef)
{
    if (_InterlockedCompareExchange8(&tRef.pShared->bStarted, 1, 0) == 0)
    {
        sub_0000000140642980(tRef.pShared);
        return true;
    }
    return false;
}

// Starts the owner's shared job the first time it is asked; returns whether this call started it.
// 0x00000001408F69F0
bool sub_00000001408F69F0(Owner_000000014063F490* pOwner)
{
    Ref_000000014063F490 tRef(pOwner->pShared);
    return StartOnce_000000014063F490(tRef);
}
