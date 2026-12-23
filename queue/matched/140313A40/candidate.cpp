struct StatList;
struct StatRecord;
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
void STATLIST_SetUnitStat(Unit*, int, int, unsigned short); // 0x0000000140254410

// The unit's stat with its bonuses (0 without a stat list or record).
static __forceinline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}

// The unit's base stat (0 without a stat list or record).
static __forceinline int GetBaseStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    return BaseStat(pStats, nStat << 16, pRecord);
}

// A "gf" packet: a 16-bit mask of the first 16 stats, then the value of each stat whose bit is set.
#pragma pack(push, 1)
struct Packet_140313A40
{
    unsigned short wType;                   // 0x00
    unsigned char aMask[2];                 // 0x02
    unsigned char nPad;                     // 0x04
    int aValues[16];                        // 0x05
};
#pragma pack(pop)

struct Context_140313A40
{
    unsigned char pad000[0x102];
    unsigned char nLevel;                   // 0x102
    unsigned char nLevelRange;              // 0x103
};

// Reads a stats packet into the unit: the first 16 stats from the mask, stamina refilled to its maximum, then checks
// the unit's level against the expected level and range. Returns 4 for a bad packet or a level out of range, else 0;
// the bytes read go to pSize. pSize is restrict: link-time code generation knew it is the caller's own local.
// 0x0000000140313A40
int sub_0000000140313A40(Context_140313A40* pContext, Unit* pUnit, const Packet_140313A40* pPacket, void* pUnused1, void* pUnused2, int* __restrict pSize)
{
    *pSize = 0;
    if (pPacket->wType != 0x6667)
        return 4;
    int nRead = 0;
    const int* pValue = pPacket->aValues;
    for (int nStat = 0; nStat < 16; ++nStat)
    {
        int nValue;
        if (pPacket->aMask[(unsigned int)nStat >> 3] & (1 << (nStat & 7)))
        {
            nValue = *pValue;
            ++nRead;
            ++pValue;
        }
        else
            nValue = 0;
        STATLIST_SetUnitStat(pUnit, nStat, nValue, 0);
    }
    int nSize = nRead * 4 + 5;
    STATLIST_SetUnitStat(pUnit, 10, GetStat(pUnit, 11), 0);
    *pSize = nSize;
    if (pContext->nLevelRange != 0xFF && pContext->nLevel != 0xFF)
    {
        int nDiff = GetBaseStat(pUnit, 12) - pContext->nLevel;
        if ((nDiff < 0 ? -nDiff : nDiff) > pContext->nLevelRange)
            return 4;
    }
    return 0;
}
