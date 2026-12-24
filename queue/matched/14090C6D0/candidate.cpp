extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" char _InterlockedCompareExchange8(char volatile* pDestination, char nExchange, char nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange8)

struct Resource_1408DD670
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
    char volatile bStarted;                 // 0xC8
};

void sub_00000001405D3010(Resource_1408DD670* pThis);   // 0x00000001408DD670
void Release(Resource_1408DD670* pShared);   // 0x00000001408DDF30
// iblis: differs its body reads the shared object from rcx (mov r14, rcx), so it takes it as a parameter; the other units only forward to it with no arguments
struct Ref_00000001405CFB20
{
    Ref_00000001405CFB20(Resource_1408DD670* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_00000001405CFB20(const Ref_00000001405CFB20& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    ~Ref_00000001405CFB20()
    {
        if (pShared)
            Release(pShared);
    }
    Resource_1408DD670* pShared;
};

struct Owner_00000001405CFB20
{
    void* pVtbl;
    Resource_1408DD670* pShared;                   // 0x08
};

static inline bool StartOnce_00000001405CFB20(Ref_00000001405CFB20 tRef)
{
    if (_InterlockedCompareExchange8(&tRef.pShared->bStarted, 1, 0) == 0)
    {
        sub_00000001405D3010(tRef.pShared);
        return true;
    }
    return false;
}

// Starts the owner's shared job the first time it is asked; returns whether this call started it.
// 0x000000014090C6D0
bool sub_000000014090C6D0(Owner_00000001405CFB20* pOwner)
{
    Ref_00000001405CFB20 tRef(pOwner->pShared);
    return StartOnce_00000001405CFB20(tRef);
}
