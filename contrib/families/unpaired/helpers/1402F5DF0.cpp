// 0x00000001402F5DF0  D2Common Stats
// From Iblis-Codex's STATLIST_GetBaseStatValue (Source/D2Common/Stats/StatsEx.cpp), which 1.14d's
// STATLIST_GetStatValue forwarded to and D2R inlined; D2R passes the data-table set first. D2RLoader overwrote the
// first 10 bytes (the register saves) with a jump to D2RCore's ReadWideListStat.
struct D2StatListStrc;
struct D2ItemStatCostTxt;

#define STAT_MAKE(nStatId, nLayer) (((nStatId) << 16) + (nLayer))

D2ItemStatCostTxt* ITEMS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int STATLIST_GetBaseStat(D2StatListStrc* pStatList, int nLayer_StatId, D2ItemStatCostTxt* pItemStatCostTxtRecord);   // 0x0000000140250EA0

int STATLIST_GetBaseStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    if (!pStatList)
    {
        return 0;
    }

    D2ItemStatCostTxt* pItemStatCostTxtRecord = ITEMS_GetItemStatCostTxtRecord(nDataFlag, nStatId);
    if (!pItemStatCostTxtRecord)
    {
        return 0;
    }

    return STATLIST_GetBaseStat(pStatList, STAT_MAKE(nStatId, nLayer), pItemStatCostTxtRecord);
}

// 93847: 0x00000001402F5DF0 (no function here; every other marker is this build's)
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    return STATLIST_GetBaseStatValue(nDataFlag, pStatList, nStatId, nLayer);
}
