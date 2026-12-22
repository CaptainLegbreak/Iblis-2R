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
struct Record_140078690
{
    char pad00[0x44];
    unsigned char nManaPerEnergy;   // 0x44
};
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);         // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);                          // 0x0000000140250F10
Record_140078690* sub_0000000140078690(unsigned char, int);         // 0x0000000140078690
void sub_00000001402544F0(Unit* pUnit, int nStat, int nValue);   // 0x00000001402544F0
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

inline int GetStat_1403AC110(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    auto record = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!record)
        return 0;
    return GetTotal(stats, nStat << 16, reinterpret_cast<StatRecord*>(record));
}

// Spends nPoints stat points on energy: moves them from the unspent points, adds the class's mana for each (in 1/256
// units) to max mana and, when adding, to mana, then caps mana at max mana.
// 0x00000001403AC110
void sub_00000001403AC110(Unit* pUnit, int nPoints)
{
    if (!nPoints)
        return;
    int nClass;
    unsigned char nVersion;
    if (!pUnit)
    {
        nVersion = 0;
        nClass = -1;
    }
    else
    {
        nVersion = pUnit->tableIndex;
        nClass = pUnit->classId;
    }
    Record_140078690* pRecord = sub_0000000140078690(nVersion, nClass);
    if (!pRecord)
        return;
    sub_00000001402544F0(pUnit, 4, -nPoints);
    sub_00000001402544F0(pUnit, 1, nPoints);
    if (nPoints > 0)
        sub_00000001402544F0(pUnit, 8, pRecord->nManaPerEnergy * nPoints << 6);
    sub_00000001402544F0(pUnit, 9, pRecord->nManaPerEnergy * nPoints << 6);
    int nMaxMana = GetStat_1403AC110(pUnit, 9);
    int nMana = GetStat_1403AC110(pUnit, 8);
    if (nMana > nMaxMana)
        sub_0000000140254410(pUnit, 8, nMaxMana, 0);
}
