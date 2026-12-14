extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Object_1409536C0
{
    void* pData;                            // 0x00
    SharedRef_0000000140614050 tShared;     // 0x08
};
void sub_00000001409538C0(Object_1409536C0* pThis);   // 0x00000001409538C0

// 0x00000001409536C0
void sub_00000001409536C0(Object_1409536C0* pThis)
{
    sub_00000001409538C0(pThis);
    sub_000000014061D0E0(&pThis->tShared, 0);
    pThis->pData = 0;
    Shared_0000000140614050* pShared = pThis->tShared.pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}
