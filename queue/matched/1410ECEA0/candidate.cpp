struct Bound_1410ECEA0
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pA, void* pB);
    char data10[0x28];
    char data38[0x28];
    void* pContext;
};

// 0x00000001410ECEA0
void sub_00000001410ECEA0(Bound_1410ECEA0* pThis)
{
    pThis->pfn(pThis->pContext, pThis->data38, pThis->data10);
}
