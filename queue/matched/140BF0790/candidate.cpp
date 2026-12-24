struct Bound_140BF0790
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pData, int nValue);
    char pad10[8];
    char data18[0x28];
    void* pContext;
};

// 0x0000000140BF0790
void sub_0000000140BF0790(Bound_140BF0790* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, pThis->data18, *pValue);
}
