struct sub_0000000141794DA0_Self
{
    void* pVTable;                                   // +0x00
    void* pOwner;                                    // +0x08
    char tData10[0x28];                              // +0x10
    char tData38[0x28];                              // +0x38
    void* pValue;                                    // +0x60
    char tData68[0x8];                               // +0x68
};

void* sub_0000000141799B20(void* pOwner, void* pData10, void* pData38, void* pValue, void* pData68);   // 0x0000000141799B20

// 0x0000000141794DA0
void* sub_0000000141794DA0(sub_0000000141794DA0_Self* pSelf)
{
    return sub_0000000141799B20(pSelf->pOwner, pSelf->tData10, pSelf->tData38, pSelf->pValue, pSelf->tData68);
}
