struct sub_00000001417955A0_Self
{
    void* pVTable;                                   // +0x00
    void* pOwner;                                    // +0x08
    char tData10[0x28];                              // +0x10
    char tData38[0x28];                              // +0x38
    void* pValue;                                    // +0x60
    char tData68[0x8];                               // +0x68
};

void* sub_000000014179A270(void* pOwner, void* pData10, void* pData38, void* pValue, void* pData68);   // 0x000000014179A270

// 0x00000001417955A0
void* sub_00000001417955A0(sub_00000001417955A0_Self* pSelf)
{
    return sub_000000014179A270(pSelf->pOwner, pSelf->tData10, pSelf->tData38, pSelf->pValue, pSelf->tData68);
}
