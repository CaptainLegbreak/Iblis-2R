struct sub_00000001410C5520_Object
{
    char pad0x00[0x10];
    void* pUnk10;                           // 0x10
    char pad0x18[0x38];
    int nKind;                              // 0x50
};

// 0x00000001410C51A0
void sub_00000001410C51A0(sub_00000001410C5520_Object* pThis, void* pArg1, void* pArg2, int nArg4);

// 0x00000001410C5520
bool sub_00000001410C5520(sub_00000001410C5520_Object* pThis, void* pArg1, void* pArg2, void* pUnused, int nArg4)
{
    if (!pThis->pUnk10)
    {
        return false;
    }
    if ((unsigned int)pThis->nKind <= 33 && (0x2500003F0ull & (1ull << pThis->nKind)))
    {
        sub_00000001410C51A0(pThis, pArg1, pArg2, nArg4);
        return true;
    }
    return false;
}
