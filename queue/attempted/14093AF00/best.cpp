// Takes and drops a reference to the shared object at +0x2B8; dropping the last one destroys and frees it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    SharedRef_0000000140614050(Shared_0000000140614050* pFrom) : pShared(pFrom)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_0000000140614050()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct Owner_14093AF00
{
    char pad0[0x2B8];
    Shared_0000000140614050* pShared;   // 0x2B8
};

// 0x000000014093AF00
bool sub_000000014093AF00(Owner_14093AF00* pOwner)
{
    SharedRef_0000000140614050 tRef(pOwner->pShared);
    return true;
}
