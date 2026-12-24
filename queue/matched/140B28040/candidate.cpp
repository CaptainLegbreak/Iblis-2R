typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct sub_140B31CA0_Funcs
{
    void* pUnk0[9];
    void (*pfnClose)(void* pHandle);    // 0x48
};
extern sub_140B31CA0_Funcs* g_0000000141CFBEB8;   // 0x0000000141CFBEB8

struct State_140B28040
{
    void* pBuffer;          // 0x00
    unsigned long long nSize;   // 0x08
    void* pHandle;          // 0x10
    void* pFirst;           // 0x18
    void* pSecond;          // 0x20
};

// Frees the buffer, closes and frees the handle, and frees the two other blocks, clearing each pointer.
// 0x0000000140B28040
void sub_0000000140B28040(State_140B28040* pState)
{
    gpfn_00000001418A86E8(pState->pBuffer);
    pState->pBuffer = 0;
    pState->nSize = 0;
    if (pState->pHandle)
    {
        g_0000000141CFBEB8->pfnClose(pState->pHandle);
        gpfn_00000001418A86E8(pState->pHandle);
        pState->pHandle = 0;
    }
    gpfn_00000001418A86E8(pState->pFirst);
    pState->pFirst = 0;
    gpfn_00000001418A86E8(pState->pSecond);
    pState->pSecond = 0;
}
