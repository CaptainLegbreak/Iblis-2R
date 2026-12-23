typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct sub_140BABC10_Funcs
{
    void* pUnk0[9];
    void (*pfnClose)(void* pHandle);    // 0x48
};
extern sub_140BABC10_Funcs* g_0000000141DEB0E8;   // 0x0000000141DEB0E8
// iblis: differs this caller uses the slot at 0x48; the other units declare only the slots they call

struct State_140BA1FB0
{
    void* pBuffer;          // 0x00
    unsigned long long nSize;   // 0x08
    void* pHandle;          // 0x10
    void* pFirst;           // 0x18
    void* pSecond;          // 0x20
};

// Frees the buffer, closes and frees the handle, and frees the two other blocks, clearing each pointer.
// 0x0000000140BA1FB0
void sub_0000000140BA1FB0(State_140BA1FB0* pState)
{
    gpfn_0000000141997548(pState->pBuffer);
    pState->pBuffer = 0;
    pState->nSize = 0;
    if (pState->pHandle)
    {
        g_0000000141DEB0E8->pfnClose(pState->pHandle);
        gpfn_0000000141997548(pState->pHandle);
        pState->pHandle = 0;
    }
    gpfn_0000000141997548(pState->pFirst);
    pState->pFirst = 0;
    gpfn_0000000141997548(pState->pSecond);
    pState->pSecond = 0;
}
