struct Bound_1410ECF40
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pA, void* pB, void* pData);
    char data10[0x70];
    void* pContext;
};

// 0x00000001410ECF40
void sub_00000001410ECF40(Bound_1410ECF40* pThis, void* pA, void* pB)
{
    pThis->pfn(pThis->pContext, pA, pB, pThis->data10);
}
