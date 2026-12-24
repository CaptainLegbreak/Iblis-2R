struct sub_0000000140106C50_Context
{
    void* p00;
    void* p08;
    void* p10;
};

struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x000000014020F240
struct Viewer_140106B10;
struct D2UnitStrc;
struct Filter_140106B10;
int sub_0000000140106B10(Viewer_140106B10* pViewer, D2UnitStrc* pContext, Unit* pUnit, Filter_140106B10* pFilter);   // 0x0000000140106B10

// 0x0000000140106C50
int sub_0000000140106C50(void* pOwner, int* pKind, sub_0000000140106C50_Context* pContext)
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
    if (!sub_0000000140106B10((Viewer_140106B10*)pContext->p00, (D2UnitStrc*)pContext->p08, (Unit*)pKind, (Filter_140106B10*)pContext->p10))
        return 0;
    return 1;
}
