struct Bound_14111B8B0
{
    void* vtbl;
    void (*pfn)(void* pContext, int nValue, void* pData);
    char data10[0x28];
    void* pContext;
};

// 0x000000014111B8B0
void sub_000000014111B8B0(Bound_14111B8B0* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, *pValue, pThis->data10);
}
