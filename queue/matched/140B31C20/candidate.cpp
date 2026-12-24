// 0x0000000140B31C20  closes one of a context's two channels when it is open and the platform's close (table slot
// +0x40) succeeds: clears its open flag and count and resets its two handlers to the defaults.

struct Table140B8C3A0
{
    void* apUnused[8];                  // +0x00
    int (*pfnClose)(void* pPlatform);   // +0x40
};
extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

void sub_0000000140B06E70();   // 0x0000000140B06E70
void sub_0000000140B06C80();   // 0x0000000140B06C80

struct Channel_140B31C20
{
    int nCount;          // 0x00
    char pad04[0x0C];
    bool bOpen;          // 0x10
    char pad11[0x07];
};

struct Context_140B31C20
{
    char pad000[0x218];
    void (*apfnFirst[2])();             // 0x218
    void (*apfnSecond[2])();            // 0x228
    char pad238[0x278 - 0x238];
    Channel_140B31C20 aChannels[2];     // 0x278
};

// 0x0000000140B31C20
void sub_0000000140B31C20(void* pPlatform, Context_140B31C20* pContext, int nChannel)
{
    bool* pOpen = &pContext->aChannels[nChannel].bOpen;
    if (*pOpen && !g_00000001418A9348->pfnClose(pPlatform))
    {
        *pOpen = false;
        pContext->aChannels[nChannel].nCount = 0;
        pContext->apfnFirst[nChannel] = sub_0000000140B06E70;
        pContext->apfnSecond[nChannel] = sub_0000000140B06C80;
    }
}
