struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141715240[];   // 0x0000000141715240

struct Value_1412FF300
{
    const void* pVtbl;
    void* pOwner;                  // 0x08
    unsigned long long aData[5];   // 0x10
    int nKind;                     // 0x38
};

// 0x00000001412FF300
Value_1412FF300* sub_00000001412FF300(const Value_1412FF300* pFrom, Value_1412FF300* pTo)
{
    pTo->pVtbl = g_000000014162B7F8;
    pTo->pOwner = pFrom->pOwner;
    pTo->aData[0] = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pTo->aData, (Storage_14006E5A0*)pFrom->aData);
    pTo->nKind = pFrom->nKind;
    pTo->pVtbl = g_0000000141715240;
    return pTo;
}
