struct D2GameStrc;
struct StatList;
struct StatRecord;

struct Unit_14045B500
{
    int dwType;          // 0x00
    char pad4[0xD8 - 0x4];
    D2GameStrc* pGame;   // 0xD8
};

struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int BaseStat(StatList*, int, StatRecord*); // 0x140250EA0
void sub_0000000140379F40(Unit_14045B500* pUnit, int n2, int n3);   // 0x0000000140379F40
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0

// 0x000000014045B980
void sub_000000014045B980(unsigned char nVersion, Unit_14045B500* pUnit, int nValue, StatList* pStats)
{
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nValue, 0);
    if (pUnit && pUnit->dwType == 1 && pStats)
    {
        StatRecord* pRecord = sub_00000001400F94C0(nVersion, 0x54);
        if (pRecord)
        {
            int nResult = BaseStat(pStats, 0x54 << 16, pRecord);
            if (nResult == 1)
            {
                sub_0000000140379F40(pUnit, 0, nResult);
                sub_00000001404369E0(pUnit->pGame, pUnit);
            }
        }
    }
}
