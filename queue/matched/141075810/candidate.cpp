struct Bound_141075810
{
    void* vtbl;
    void* (*pfn)(void* pContext, void* pA, void* pB);
    void* unused10;
    void* pContext;
};

// 0x0000000141075810
void* sub_0000000141075810(Bound_141075810* pThis, void* pUnused, void* pA, void* pB)
{
    return pThis->pfn(pThis->pContext, pA, pB);
}
