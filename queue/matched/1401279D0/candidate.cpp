struct sub_00000001401279D0_Context
{
    void* p00;
    void* p08;
    void* p10;
};

int sub_0000000140255080(int* pKind);   // 0x0000000140255080
int sub_0000000140127890(void* p00, void* p08, int* pKind, void* p10);   // 0x0000000140127890

// 0x00000001401279D0
int sub_00000001401279D0(void* pOwner, int* pKind, sub_00000001401279D0_Context* pContext)
{
    if (!pKind)
        return 0;
    if (*pKind == 1)
    {
        if (sub_0000000140255080(pKind) == 2)
            return 1;
        return 0;
    }
    if (*pKind != 0)
        return 0;
    if (!sub_0000000140127890(pContext->p00, pContext->p08, pKind, pContext->p10))
        return 0;
    return 1;
}
