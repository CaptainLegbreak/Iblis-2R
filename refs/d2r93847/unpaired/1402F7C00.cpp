// 0x00000001402F7C00  D2Common\src\Stats\Stats.cpp
// From D2MOO's STATLIST_SetStatIfListIsValid (MIT). D2R passes a fifth, 16-bit argument through to STATLIST_SetStatValue.
// D2RLoader overwrote the first 10 bytes with a jump to D2RCore's SetWideListStat; this source restores them.
struct D2StatListStrc;

void STATLIST_SetStatValue(D2StatListStrc* pStatList, int nStatId, int nValue, int nLayer, unsigned short nExtra);   // 0x00000001402F3030

// 0x00000001402F7C00
void STATLIST_SetStatIfListIsValid(D2StatListStrc* pStatList, int nStatId, int nValue, int nLayer, unsigned short nExtra)
{
    if (pStatList)
    {
        STATLIST_SetStatValue(pStatList, nStatId, nValue, nLayer, nExtra);
    }
}
