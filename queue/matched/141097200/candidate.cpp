struct Bound_141097200
{
    void* vtbl;
    void (*pfn)(void* pContext, int nValue, void* pData);
    char data10[0x28];
    void* pContext;
};

// 0x0000000141097200
void sub_0000000141097200(Bound_141097200* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, *pValue, pThis->data10);
}
