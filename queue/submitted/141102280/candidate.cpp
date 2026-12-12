struct Bound_141102280
{
    void* vtbl;
    void (*pfn)(void* pContext, bool bFlag, int nValue);
    int nValue;
    char pad14[4];
    void* pContext;
};

// 0x0000000141102280
void sub_0000000141102280(Bound_141102280* pThis, const bool* pFlag)
{
    pThis->pfn(pThis->pContext, *pFlag, pThis->nValue);
}
