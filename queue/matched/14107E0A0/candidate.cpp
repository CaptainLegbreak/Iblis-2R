struct Bound_14107E0A0
{
    void* vtbl;
    void (*pfn)(void* pContext, bool bFlag, void* pArg);
    char pad10;
    bool bFlag;
    char pad12[6];
    void* pContext;
};

// 0x000000014107E0A0
void sub_000000014107E0A0(Bound_14107E0A0* pThis, void* pArg)
{
    pThis->pfn(pThis->pContext, pThis->bFlag, pArg);
}
