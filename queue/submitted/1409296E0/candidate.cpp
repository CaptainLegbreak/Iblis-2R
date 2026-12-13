// Drops one reference to a shared object: the last one destroys it and frees it through the installed free hook, or the default free.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001409296E0)(void* pMemory, int nFlags);
extern Free_00000001409296E0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001409296E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// 0x00000001409296E0
void sub_00000001409296E0(void* pThis, Shared_00000001409296E0** ppShared)
{
    Shared_00000001409296E0* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}
