struct StatList;
struct StatRecord;
struct Unit
{
    int type;                   // 0x00
    unsigned classId;           // 0x04
    char pad08[0x80];
    StatList* stats;            // 0x88
    char pad90[0x12d];
    unsigned char tableIndex;   // 0x1BD
};
struct Record_1400DD5D0 { char data[0x144]; };
struct Record_1400670E0
{
    char pad00[0x87];
    unsigned char nUnk87;       // 0x87
    char pad88[0x74];
    short nLevel;               // 0xFC
};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);         // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);                          // 0x000000014020BB70
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int sub_00000001400F5E80(int nValue, int nMultiplier, int nDivisor);   // 0x00000001400F5E80
static __forceinline int ScaleValue(int nValue, int nMultiplier, int nDivisor) { return sub_00000001400F5E80(nValue, nMultiplier, nDivisor); }
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0

// A stat the scaling applies to, with its multiplier and divisor for each of the two modes.
struct Scale_140251820
{
    int nStat;
    int nMultiplier1;
    int nDivisor1;
    int nMultiplier2;
    int nDivisor2;
};

extern const Scale_140251820 g_0000000141728CE0[];   // 0x0000000141728CE0

static __forceinline int GetRecordStat(StatList* stats, int nStat, Record_1400DD5D0* record)
{
    if (!record)
        return 0;
    return GetTotal(stats, nStat << 16, reinterpret_cast<StatRecord*>(record));
}
static __forceinline int GetListStat(StatList* stats, int nStat, unsigned char nVersion)
{
    if (!stats)
        return 0;
    return GetRecordStat(stats, nStat, sub_00000001400DD5D0(nVersion, nStat));
}
inline int GetStat_140251820(Unit* pUnit, int nStat)
{
    return GetListStat(pUnit->stats, nStat, pUnit->tableIndex);
}

// Scales a monster's life, defense and experience for the mode and raises its level by 25 a mode step.
// 0x0000000140251820
void sub_0000000140251820(Unit* pUnit, int nZero, unsigned char nMode)
{
    if (nZero || !nMode || !pUnit || pUnit->type != 1)
        return;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->tableIndex, pUnit->classId);
    if (!pRecord || pRecord->nUnk87 == 1)
        return;
    for (unsigned int i = 0; i < 3; ++i)
    {
        const Scale_140251820* p = &g_0000000141728CE0[i];
        int nValue = GetStat_140251820(pUnit, p->nStat);
        if (nMode == 1)
            nValue = ScaleValue(nValue, p->nMultiplier1, p->nDivisor1);
        else
            nValue = ScaleValue(nValue, p->nMultiplier2, p->nDivisor2);
        STATLIST_SetUnitStat(pUnit, p->nStat, nValue, 0);
    }
    STATLIST_SetUnitStat(pUnit, 12, pRecord->nLevel + nMode * 25, 0);
}
