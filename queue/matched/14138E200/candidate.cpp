struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418022C0[];   // 0x00000001418022C0

struct Value_14138E200
{
    const void* pVtbl;
    void* pOwner;                  // 0x08
    unsigned long long aData[5];   // 0x10
    int nKind;                     // 0x38
};

// 0x000000014138E200
Value_14138E200* sub_000000014138E200(const Value_14138E200* pFrom, Value_14138E200* pTo)
{
    pTo->pVtbl = g_0000000141717548;
    pTo->pOwner = pFrom->pOwner;
    pTo->aData[0] = 1;
    sub_00000001400781C0((Storage_1400781C0*)pTo->aData, (Storage_1400781C0*)pFrom->aData);
    pTo->nKind = pFrom->nKind;
    pTo->pVtbl = g_00000001418022C0;
    return pTo;
}
