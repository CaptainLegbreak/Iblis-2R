struct Builder_0000000140980D60
{
    char pUnused00[0x58];
    bool bSkipFirst;
};
int sub_0000000140981140(Builder_0000000140980D60* pContext, int nX, int nY);   // 0x0000000140981140
int sub_0000000140980D60(Builder_0000000140980D60* pBuilder, int x, int y);   // 0x0000000140980D60
struct Points1409839A0
{
    int nX1;
    int nY1;
    int nX2;
    int nY2;
};
struct D2Object1409839A0Strc
{
    char pUnused00[0x30];
    int* pResult;
    Builder_0000000140980D60* pContext;
};

static inline void StoreResult1409839A0(D2Object1409839A0Strc* pObject, int nResult)
{
    int* pStored = pObject->pResult;
    if (*pStored == 0)
    {
        *pStored = nResult;
    }
}

// Tries the first point (unless skipped), then the second; the first non-zero result is kept if none is stored yet.
// 0x00000001409839A0
void sub_00000001409839A0(D2Object1409839A0Strc* pObject, Points1409839A0* pPoints)
{
    Builder_0000000140980D60* pContext = pObject->pContext;
    if (!pContext->bSkipFirst)
    {
        int nResult = sub_0000000140981140(pContext, pPoints->nX1, pPoints->nY1);
        if (nResult)
        {
            StoreResult1409839A0(pObject, nResult);
            return;
        }
    }
    int nResult = sub_0000000140980D60(pContext, pPoints->nX2, pPoints->nY2);
    if (nResult)
    {
        StoreResult1409839A0(pObject, nResult);
    }
}
