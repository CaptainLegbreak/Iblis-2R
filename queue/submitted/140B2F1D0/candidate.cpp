struct sub_0000000140B2F1D0_Callback
{
    void* pVTable;
    __int64 (*pfnCall)(void* pContext, void* pFirst, void* pSecond, void* pThird, bool bFlag, void* pExtra, int nExtra);
    void* pContext;
};

// 0x0000000140B2F1D0
__int64 sub_0000000140B2F1D0(sub_0000000140B2F1D0_Callback* pCallback, void* pFirst, void* pSecond, void* pThird)
{
    return pCallback->pfnCall(pCallback->pContext, pFirst, pSecond, pThird, true, 0, 0);
}
