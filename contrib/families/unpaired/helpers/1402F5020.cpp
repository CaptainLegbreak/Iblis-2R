struct D2StatListExStrc;
struct D2ItemStatCostTxt;
struct D2UnitStrc
{
    char pad00[0x88];
    D2StatListExStrc* pStatListEx;          // +0x88
    char pad90[0x1BD - 0x90];
    unsigned char nDataSet;                 // +0x1BD
};
D2ItemStatCostTxt* ITEMS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int STATLIST_GetTotalStat(D2StatListExStrc* pStatList, int nLayer_StatId, D2ItemStatCostTxt* pItemStatCostTxtRecord);   // 0x0000000140250F10
// 93847: 0x00000001402F5020 (no function here; every other marker is this build's)
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;
    D2ItemStatCostTxt* pItemStatCostTxtRecord = ITEMS_GetItemStatCostTxtRecord(pUnit->nDataSet, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return STATLIST_GetTotalStat(pStatListEx, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}
