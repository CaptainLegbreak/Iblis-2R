struct Record1402A06A0
{
    char pUnused00[0x24];
    int nFirst;
    int nSecond;
};
Record1402A06A0* sub_00000001402A06A0(void* pContext, int nId);   // 0x00000001402A06A0
struct Pair1402F6030
{
    int nUnused00;
    int nUnused04;
    int nFirst;
    int nSecond;
};
struct D2Object1402F6030Strc
{
    Pair1402F6030 pPairs[16];
    int pValues[15];
    int pMarkers[45];
    int nIndex;
    int nId;
};

// For the current slot: clear its value when its marker is unset, then copy the record's two fields into its pair.
// 0x00000001402F6030
int sub_00000001402F6030(void* pContext, D2Object1402F6030Strc* pObject)
{
    if (pObject->pMarkers[pObject->nIndex] == -1)
    {
        pObject->pValues[pObject->nIndex] = -1;
    }
    Record1402A06A0* pRecord = sub_00000001402A06A0(pContext, pObject->nId);
    pObject->pPairs[pObject->nIndex].nFirst = pRecord->nFirst;
    pObject->pPairs[pObject->nIndex].nSecond = pRecord->nSecond;
    return 1;
}
