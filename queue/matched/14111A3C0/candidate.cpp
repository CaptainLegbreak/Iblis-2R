struct Bound_14111A3C0
{
    void* vtbl;
    void (*pfn)(void* pContext, int nValue, void* pData);
    char data10[0x30];
    void* pContext;
};

// 0x000000014111A3C0
void sub_000000014111A3C0(Bound_14111A3C0* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, *pValue, pThis->data10);
}
