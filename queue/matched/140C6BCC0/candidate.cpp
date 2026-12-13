struct Bound_140C6BCC0
{
    void* vtbl;
    void (*pfn)(void* pContext, void* pData, int nValue);
    char pad10[8];
    char data18[0x30];
    void* pContext;
};

// 0x0000000140C6BCC0
void sub_0000000140C6BCC0(Bound_140C6BCC0* pThis, const int* pValue)
{
    pThis->pfn(pThis->pContext, pThis->data18, *pValue);
}
