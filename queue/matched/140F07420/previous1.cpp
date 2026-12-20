// Drops the held reference; the last owner destroys the object and frees it through the free hook if one is set.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F07420
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

// 0x0000000140F07420
void sub_0000000140F07420(Shared_0000000140F07420** ppShared)
{
    Shared_0000000140F07420* pShared = *ppShared;
    if (!pShared)
    {
        return;
    }
    *ppShared = 0;
    if (_InterlockedExchangeAdd(&pShared->nRefs, -1) != 1)
    {
        return;
    }
    pShared->Destroy(0);
    if (g_0000000141DE7278)
    {
        g_0000000141DE7278(pShared, 0);
        return;
    }
    sub_00000001407E3030(pShared, 0);
}
