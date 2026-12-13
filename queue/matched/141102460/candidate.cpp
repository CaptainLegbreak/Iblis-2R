struct Bound_141102460
{
    void* vtbl;
    void (*pfn)(void* pContext, bool bFlag, void* pArg);
    char pad10;
    bool bFlag;
    char pad12[6];
    void* pContext;
};

// 0x0000000141102460
void sub_0000000141102460(Bound_141102460* pThis, void* pArg)
{
    pThis->pfn(pThis->pContext, pThis->bFlag, pArg);
}
