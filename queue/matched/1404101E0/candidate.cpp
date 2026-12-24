struct D2GameStrc;
struct StatList;
struct StatRecord;

struct Unit_14040FD30
{
    int dwType;          // 0x00
    char pad4[0xD8 - 0x4];
    D2GameStrc* pGame;   // 0xD8
};

struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int BaseStat(StatList*, int, StatRecord*); // 0x14020BB00
void sub_000000014032E850(Unit_14040FD30* pUnit, int n2, int n3);   // 0x000000014032E850
void sub_00000001403EAD50(D2GameStrc* pGame, Unit_14040FD30* pUnit);   // 0x00000001403EAD50

// 0x00000001404101E0
void sub_00000001404101E0(unsigned char nVersion, Unit_14040FD30* pUnit, int nValue, StatList* pStats)
{
    sub_00000001402554A0((D2UnitStrc*)pUnit, nValue, 0);
    if (pUnit && pUnit->dwType == 1 && pStats)
    {
        StatRecord* pRecord = sub_00000001400DD5D0(nVersion, 0x54);
        if (pRecord)
        {
            int nResult = BaseStat(pStats, 0x54 << 16, pRecord);
            if (nResult == 1)
            {
                sub_000000014032E850(pUnit, 0, nResult);
                sub_00000001403EAD50(pUnit->pGame, pUnit);
            }
        }
    }
}
