struct Bound_141095D70
{
    void* vtbl;
    void (*pfn)(void* pContext, int nValue, void* pData);
    char data10[0x30];
    void* pContext;
};

// 0x0000000141095D70
void sub_0000000141095D70(Bound_141095D70* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, *pValue, pThis->data10);
}
