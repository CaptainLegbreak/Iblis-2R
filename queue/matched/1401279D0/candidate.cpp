struct sub_00000001401279D0_Context
{
    void* p00;
    void* p08;
    void* p10;
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x0000000140255080
struct Viewer_140127890;
struct D2UnitStrc;
struct Filter_140127890;
int sub_0000000140127890(Viewer_140127890* pViewer, D2UnitStrc* pContext, Unit* pUnit, Filter_140127890* pFilter);   // 0x0000000140127890

// 0x00000001401279D0
int sub_00000001401279D0(void* pOwner, int* pKind, sub_00000001401279D0_Context* pContext)
{
    if (!pKind)
        return 0;
    if (*pKind == 1)
    {
        if (STATLIST_GetUnitAlignment((Unit*)pKind) == 2)
            return 1;
        return 0;
    }
    if (*pKind != 0)
        return 0;
    if (!sub_0000000140127890((Viewer_140127890*)pContext->p00, (D2UnitStrc*)pContext->p08, (Unit*)pKind, (Filter_140127890*)pContext->p10))
        return 0;
    return 1;
}
