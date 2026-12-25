struct Callback_1403E2860
{
    void* pReserved;                        // 0x00
    void (*pfnInvoke)(void* pArg, int nValue, unsigned char bFlag);   // 0x08
    unsigned char bFlag;                    // 0x10
    int nValue;                             // 0x14
};

// 0x00000001403E2860
void sub_00000001403E2860(Callback_1403E2860* pCallback, void** ppArg)
{
    pCallback->pfnInvoke(*ppArg, pCallback->nValue, pCallback->bFlag);
}
