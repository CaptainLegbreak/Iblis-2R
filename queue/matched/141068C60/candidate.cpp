struct Bound_141068C60
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pA, void* pB, void* pData);
    char data10[0x70];
    void* pContext;
};

// 0x0000000141068C60
void sub_0000000141068C60(Bound_141068C60* pThis, void* pA, void* pB)
{
    pThis->pfn(pThis->pContext, pA, pB, pThis->data10);
}
