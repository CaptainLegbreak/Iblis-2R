// Drops the object's shared reference (destroying and freeing it on the last), then clears flag 0x10 and the busy byte.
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
struct Object_140F862D0
{
    char unk0x00[0x14];
    unsigned short nFlags;   // 0x14
    char unk0x16[0x12C - 0x16];
    bool bBusy;   // 0x12C
    char unk0x12D[0x258 - 0x12D];
    Shared_0000000140614050* pShared;   // 0x258
};

// 0x0000000140F862D0
void sub_0000000140F862D0(Object_140F862D0* pThis)
{
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared)
    {
        pThis->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    pThis->nFlags &= ~0x10;
    pThis->bBusy = false;
}
