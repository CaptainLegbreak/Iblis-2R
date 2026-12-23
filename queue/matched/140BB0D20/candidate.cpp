typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct sub_140BABC10_Funcs
{
    void* pUnk0[4];
    void (*pfnRelease)(void* pHandle);  // 0x20
    void* pUnk28[4];
    void (*pfnClose)(void* pHandle);    // 0x48
};
extern sub_140BABC10_Funcs* g_0000000141DEB0E8;   // 0x0000000141DEB0E8
// iblis: differs this caller uses the slots at 0x20 and 0x48; the other units declare only the slots they call

struct Tables_140BB0D20
{
    void* pFirst;                   // 0x00
    void* unk08;
    void* pThird;                   // 0x10
    void* unk18;
    void* pSecond;                  // 0x20
};

struct State_140BB0D20
{
    void* unk00;
    void* pResource;                // 0x08
    void* pHandle;                  // 0x10
    char unk18[0x48 - 0x18];
    Tables_140BB0D20* pTables;      // 0x48
    unsigned long long nSize;       // 0x50
    void* pBuffer;                  // 0x58
    void* pIndex;                   // 0x60
    void* unk68;
    void* pExtra;                   // 0x70
};

// Closes and frees the handle and the resource, frees the tables' three blocks and the other buffers, clearing each
// pointer as it goes.
// 0x0000000140BB0D20
void sub_0000000140BB0D20(State_140BB0D20* pState)
{
    if (pState->pHandle)
    {
        g_0000000141DEB0E8->pfnClose(pState->pHandle);
        gpfn_0000000141997548(pState->pHandle);
        pState->pHandle = 0;
    }
    if (pState->pResource)
    {
        g_0000000141DEB0E8->pfnRelease(pState->pResource);
        gpfn_0000000141997548(pState->pResource);
        pState->pResource = 0;
    }
    Tables_140BB0D20* pTables = pState->pTables;
    if (pTables)
    {
        gpfn_0000000141997548(pTables->pFirst);
        pTables->pFirst = 0;
        gpfn_0000000141997548(pTables->pSecond);
        pTables->pSecond = 0;
        gpfn_0000000141997548(pTables->pThird);
        pTables->pThird = 0;
    }
    pState->pTables = 0;
    gpfn_0000000141997548(pState->pIndex);
    pState->pIndex = 0;
    gpfn_0000000141997548(pState->pBuffer);
    pState->pBuffer = 0;
    pState->nSize = 0;
    gpfn_0000000141997548(pState->pExtra);
    pState->pExtra = 0;
}
