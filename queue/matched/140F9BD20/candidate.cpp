extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Handle_0000000140FA82B0
{
    Shared_0000000140614050* pShared;
};

void sub_0000000140F9C020(Handle_0000000140FA82B0* pThis);   // 0x0000000140F9C020

// 0x0000000140F9BD20
void sub_0000000140F9BD20(Handle_0000000140FA82B0* pHolder)
{
    sub_0000000140F9C020(pHolder);
    Shared_0000000140614050* pShared = pHolder->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}
