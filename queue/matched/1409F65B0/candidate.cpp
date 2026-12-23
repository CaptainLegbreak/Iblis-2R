struct Builder_00000001409F3970
{
    char pUnused00[0x58];
    bool bSkipFirst;
};
int sub_00000001409F3D50(Builder_00000001409F3970* pContext, int nX, int nY);   // 0x00000001409F3D50
int sub_00000001409F3970(Builder_00000001409F3970* pBuilder, int x, int y);   // 0x00000001409F3970
struct Points1409F65B0
{
    int nX1;
    int nY1;
    int nX2;
    int nY2;
};
struct D2Object1409F65B0Strc
{
    char pUnused00[0x30];
    int* pResult;
    Builder_00000001409F3970* pContext;
};

static inline void StoreResult1409F65B0(D2Object1409F65B0Strc* pObject, int nResult)
{
    int* pStored = pObject->pResult;
    if (*pStored == 0)
    {
        *pStored = nResult;
    }
}

// Tries the first point (unless skipped), then the second; the first non-zero result is kept if none is stored yet.
// 0x00000001409F65B0
void sub_00000001409F65B0(D2Object1409F65B0Strc* pObject, Points1409F65B0* pPoints)
{
    Builder_00000001409F3970* pContext = pObject->pContext;
    if (!pContext->bSkipFirst)
    {
        int nResult = sub_00000001409F3D50(pContext, pPoints->nX1, pPoints->nY1);
        if (nResult)
        {
            StoreResult1409F65B0(pObject, nResult);
            return;
        }
    }
    int nResult = sub_00000001409F3970(pContext, pPoints->nX2, pPoints->nY2);
    if (nResult)
    {
        StoreResult1409F65B0(pObject, nResult);
    }
}
