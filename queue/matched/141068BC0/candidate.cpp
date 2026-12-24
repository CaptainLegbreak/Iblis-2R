struct Bound_141068BC0
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pA, void* pB);
    char data10[0x28];
    char data38[0x28];
    void* pContext;
};

// 0x0000000141068BC0
void sub_0000000141068BC0(Bound_141068BC0* pThis)
{
    pThis->pfn(pThis->pContext, pThis->data38, pThis->data10);
}
