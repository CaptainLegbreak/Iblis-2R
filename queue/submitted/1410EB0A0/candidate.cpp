struct D2Callback1410EB0A0Strc
{
    void* p0;                           // 0x00
    void (*pfn)(void* pContext, int n1, int n2, void* p3);   // 0x08
    int n10;                            // 0x10
    int n14;                            // 0x14
    void* pContext;                     // 0x18
};

// 0x00000001410EB0A0
void sub_00000001410EB0A0(D2Callback1410EB0A0Strc* pCallback, int* pnValue, void* p3)
{
    pCallback->pfn(pCallback->pContext, pCallback->n14, *pnValue, p3);
}
