struct Bound_1410F9BB0
{
    void* vtbl;
    void* (*pfn)(void* pContext, void* pA, void* pB);
    void* unused10;
    void* pContext;
};

// 0x00000001410F9BB0
void* sub_00000001410F9BB0(Bound_1410F9BB0* pThis, void* pUnused, void* pA, void* pB)
{
    return pThis->pfn(pThis->pContext, pA, pB);
}
