struct Bound_140BF0870
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pData, int nValue);
    char pad10[8];
    char data18[0x30];
    void* pContext;
};

// 0x0000000140BF0870
void sub_0000000140BF0870(Bound_140BF0870* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, pThis->data18, *pValue);
}
