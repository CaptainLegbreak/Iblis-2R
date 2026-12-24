struct sub_00000001403973E0_Context
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

int sub_0000000140397230(void* p00, void* p08, void* p10, int* pKind, void* p18);   // 0x0000000140397230

// 0x00000001403973E0
int sub_00000001403973E0(void* pOwner, int* pKind, sub_00000001403973E0_Context* pContext)
{
    if (pContext && pContext->p18 && pKind)
    {
        switch (*pKind)
        {
        case 0:
        case 1:
            if (sub_0000000140397230(pContext->p00, pContext->p08, pContext->p10, pKind, pContext->p18))
                return 1;
            break;
        }
    }
    return 0;
}
