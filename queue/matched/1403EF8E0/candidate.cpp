struct sub_00000001403EF8E0_Context
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

int sub_00000001403EF800(void* p00, void* p08, void* p10, int* pKind, void* p18);   // 0x00000001403EF800

// 0x00000001403EF8E0
int sub_00000001403EF8E0(void* pOwner, int* pKind, sub_00000001403EF8E0_Context* pContext)
{
    if (pContext && pContext->p18 && pKind && *pKind == 1
        && sub_00000001403EF800(pContext->p00, pContext->p08, pContext->p10, pKind, pContext->p18))
        return 1;
    return 0;
}
