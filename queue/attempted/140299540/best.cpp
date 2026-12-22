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
struct Record_1400F94C0 { char data[0x144]; };
struct Record_14006CAE0
{
    char pad00[0x87];
    unsigned char nUnk87;       // 0x87
    char pad88[0x74];
    short nLevel;               // 0xFC
};
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);         // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);                          // 0x0000000140250F10
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

// A stat the scaling applies to, with its multiplier and divisor for each of the two modes.
struct Scale_140299540
{
    int nStat;
    int nMultiplier1;
    int nDivisor1;
    int nMultiplier2;
    int nDivisor2;
};

extern const Scale_140299540 g_0000000141728CE0[];   // 0x0000000141728CE0

inline int GetStat_140299540(Unit* pUnit, int nStat)
{
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    auto record = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!record)
        return 0;
    return GetTotal(stats, nStat << 16, reinterpret_cast<StatRecord*>(record));
}

// Scales a monster's life, defense and experience for the mode and raises its level by 25 a mode step.
// 0x0000000140299540
void sub_0000000140299540(Unit* pUnit, int nZero, unsigned char nMode)
{
    if (nZero || !nMode || !pUnit || pUnit->type != 1)
        return;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->classId);
    if (!pRecord || pRecord->nUnk87 == 1)
        return;
    for (int i = 0; i < 3; ++i)
    {
        int nValue = GetStat_140299540(pUnit, g_0000000141728CE0[i].nStat);
        if (nMode == 1)
            nValue = sub_0000000140116EB0(nValue, g_0000000141728CE0[i].nMultiplier1, g_0000000141728CE0[i].nDivisor1);
        else
            nValue = sub_0000000140116EB0(nValue, g_0000000141728CE0[i].nMultiplier2, g_0000000141728CE0[i].nDivisor2);
        sub_0000000140254410(pUnit, g_0000000141728CE0[i].nStat, nValue, 0);
    }
    sub_0000000140254410(pUnit, 12, pRecord->nLevel + nMode * 25, 0);
}
