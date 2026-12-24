struct sub_0000000140397360_Context
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x000000014020F240
int sub_0000000140397230(void* p00, void* p08, void* p10, int* pKind, void* p18);   // 0x0000000140397230

// 0x0000000140397360
int sub_0000000140397360(void* pOwner, int* pKind, sub_0000000140397360_Context* pContext)
{
    if (pContext && pContext->p18 && pKind)
    {
        switch (*pKind)
        {
        case 1:
            if (STATLIST_GetUnitAlignment((Unit*)pKind) != 2)
                return 0;
        case 0:
            if (sub_0000000140397230(pContext->p00, pContext->p08, pContext->p10, pKind, pContext->p18))
                return 1;
            break;
        }
    }
    return 0;
}
