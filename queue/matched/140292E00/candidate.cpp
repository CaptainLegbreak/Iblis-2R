#include <algorithm>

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
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);         // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);                          // 0x0000000140250F10

inline int GetStat_140292E00(Unit* pUnit, int nStat)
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

// A unit's rating in 1/256 units: for a player strength plus dexterity less 20, for anything else three times its
// level; at least 1, then divided by 4 (bQuarter) or 3.
// 0x0000000140292E00
int sub_0000000140292E00(void* pUnused, Unit* pUnit, void* pUnused2, int bQuarter)
{
    int nValue;
    if (pUnit && pUnit->type == 0)
        nValue = GetStat_140292E00(pUnit, 0) - 20 + GetStat_140292E00(pUnit, 2);
    else
        nValue = 3 * GetStat_140292E00(pUnit, 12);
    nValue = std::max(nValue, 1);
    if (bQuarter)
        nValue /= 4;
    else
        nValue /= 3;
    return nValue << 8;
}
