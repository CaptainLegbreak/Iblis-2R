typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct sub_140B31CA0_Funcs
{
    void* pUnk0[4];
    void (*pfnRelease)(void* pHandle);  // 0x20
    void* pUnk28[4];
    void (*pfnClose)(void* pHandle);    // 0x48
};
extern sub_140B31CA0_Funcs* g_0000000141CFBEB8;   // 0x0000000141CFBEB8

struct Tables_140B36DB0
{
    void* pFirst;                   // 0x00
    void* unk08;
    void* pThird;                   // 0x10
    void* unk18;
    void* pSecond;                  // 0x20
};

struct State_140B36DB0
{
    void* unk00;
    void* pResource;                // 0x08
    void* pHandle;                  // 0x10
    char unk18[0x48 - 0x18];
    Tables_140B36DB0* pTables;      // 0x48
    unsigned long long nSize;       // 0x50
    void* pBuffer;                  // 0x58
    void* pIndex;                   // 0x60
    void* unk68;
    void* pExtra;                   // 0x70
};

// Closes and frees the handle and the resource, frees the tables' three blocks and the other buffers, clearing each
// pointer as it goes.
// 0x0000000140B36DB0
void sub_0000000140B36DB0(State_140B36DB0* pState)
{
    if (pState->pHandle)
    {
        g_0000000141CFBEB8->pfnClose(pState->pHandle);
        gpfn_00000001418A86E8(pState->pHandle);
        pState->pHandle = 0;
    }
    if (pState->pResource)
    {
        g_0000000141CFBEB8->pfnRelease(pState->pResource);
        gpfn_00000001418A86E8(pState->pResource);
        pState->pResource = 0;
    }
    Tables_140B36DB0* pTables = pState->pTables;
    if (pTables)
    {
        gpfn_00000001418A86E8(pTables->pFirst);
        pTables->pFirst = 0;
        gpfn_00000001418A86E8(pTables->pSecond);
        pTables->pSecond = 0;
        gpfn_00000001418A86E8(pTables->pThird);
        pTables->pThird = 0;
    }
    pState->pTables = 0;
    gpfn_00000001418A86E8(pState->pIndex);
    pState->pIndex = 0;
    gpfn_00000001418A86E8(pState->pBuffer);
    pState->pBuffer = 0;
    pState->nSize = 0;
    gpfn_00000001418A86E8(pState->pExtra);
    pState->pExtra = 0;
}
