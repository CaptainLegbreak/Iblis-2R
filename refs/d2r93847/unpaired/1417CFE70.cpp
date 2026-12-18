// D2R-only: calls the stored callback with its context, the two stored values, the record at +0x18 and the
// arguments. Written from the disassembly.

typedef void* (*Unk_1417CFE70_Callback)(void* pContext, int nValue1, int nValue2, void* pRecord, int nArg, void* pArg);

struct Unk_1417CFE70
{
    void* pVtable;                                   // +0x00
    Unk_1417CFE70_Callback pfnCallback;              // +0x08
    char _unk0x10[0x8];
    char tRecord[0x48];                              // +0x18
    int nValue2;                                     // +0x60
    char _unk0x64[0x4];
    int nValue1;                                     // +0x68
    char _unk0x6C[0x4];
    void* pContext;                                  // +0x70
};

// 0x00000001417CFE70
void* sub_00000001417CFE70(Unk_1417CFE70* pThis, const int* pArg, void* pArg2)
{
    return pThis->pfnCallback(pThis->pContext, pThis->nValue1, pThis->nValue2, pThis->tRecord, *pArg, pArg2);
}
