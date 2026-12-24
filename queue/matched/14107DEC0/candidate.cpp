struct Bound_14107DEC0
{
    void* vtbl;
    void (*pfn)(void* pContext, bool bFlag, int nValue);
    int nValue;
    char pad14[4];
    void* pContext;
};

// 0x000000014107DEC0
void sub_000000014107DEC0(Bound_14107DEC0* pThis, const bool* pFlag)
{
    pThis->pfn(pThis->pContext, *pFlag, pThis->nValue);
}
