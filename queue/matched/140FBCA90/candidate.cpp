// Drops the object's shared reference at +0x178 (destroying and freeing it on the last release), then clears
// flag 0x10 and the byte at +0x12C.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140FBCA90
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Owner_140FBCA90
{
    char unk0x000[0x14];
    unsigned short nFlags;                  // 0x14
    char unk0x016[0x12C - 0x16];
    unsigned char bActive;                  // 0x12C
    char unk0x12D[0x178 - 0x12D];
    Shared_140FBCA90* pShared;              // 0x178
};

// 0x0000000140FBCA90
void sub_0000000140FBCA90(Owner_140FBCA90* pOwner)
{
    Shared_140FBCA90* pShared = pOwner->pShared;
    if (pShared)
    {
        pOwner->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    pOwner->nFlags &= ~0x10;
    pOwner->bActive = 0;
}
