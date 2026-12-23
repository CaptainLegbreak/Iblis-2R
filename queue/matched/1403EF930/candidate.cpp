struct sub_00000001403EF930_Context
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x0000000140255080
int sub_00000001403EF800(void* p00, void* p08, void* p10, int* pKind, void* p18);   // 0x00000001403EF800

// 0x00000001403EF930
int sub_00000001403EF930(void* pOwner, int* pKind, sub_00000001403EF930_Context* pContext)
{
    if (pContext && pContext->p18 && pKind)
    {
        switch (*pKind)
        {
        case 1:
            if (STATLIST_GetUnitAlignment((Unit*)pKind) != 2)
                return 0;
        case 0:
            if (sub_00000001403EF800(pContext->p00, pContext->p08, pContext->p10, pKind, pContext->p18))
                return 1;
            break;
        }
    }
    return 0;
}
