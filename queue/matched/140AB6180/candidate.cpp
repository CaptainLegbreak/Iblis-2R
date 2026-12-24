struct sub_0000000140AB6180_Callback
{
    void* pVTable;
    __int64 (*pfnCall)(void* pContext, void* pFirst, void* pSecond, void* pThird, bool bFlag, void* pExtra, int nExtra);
    void* pContext;
};

// 0x0000000140AB6180
__int64 sub_0000000140AB6180(sub_0000000140AB6180_Callback* pCallback, void* pFirst, void* pSecond, void* pThird)
{
    return pCallback->pfnCall(pCallback->pContext, pFirst, pSecond, pThird, true, 0, 0);
}
