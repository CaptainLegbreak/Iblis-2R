struct sub_0000000140397310_Context
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

int sub_0000000140397230(void* p00, void* p08, void* p10, int* pKind, void* p18);   // 0x0000000140397230

// 0x0000000140397310
int sub_0000000140397310(void* pOwner, int* pKind, sub_0000000140397310_Context* pContext)
{
    if (pContext && pContext->p18 && pKind && *pKind == 1
        && sub_0000000140397230(pContext->p00, pContext->p08, pContext->p10, pKind, pContext->p18))
        return 1;
    return 0;
}
