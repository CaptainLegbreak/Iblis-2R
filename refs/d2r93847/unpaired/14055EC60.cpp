// 0x000000014055EC60  Source/D2Game/Skills/SkillNec.cpp
// Gives a unit a stat list with the caster's stat 349 as fire, lightning, cold and poison resistance (stats 39,
// 41, 43, 45); each of the first three only while the unit has no positive stat 142, 144 or 148. D2RCore's
// ApplyBindDemonBoundStats calls it.

struct D2UnitStrc;
struct D2StatListStrc;

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first, as the other verified callers declare it (0x14051DE30)

// 0x000000014055EC60
void sub_000000014055EC60(D2UnitStrc* pCaster, D2UnitStrc* pUnit)
{
    const int nResist = STATLIST_UnitGetStatValue(pCaster, 349, 0);
    if (!nResist)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
#line 1098 "D2Game\\src\\Skills\\SkillNec.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pUnit);
    D2StatListStrc* pStatList = STATLIST_AllocStatList(0, 0, nUnitType, nUnitId);
    if (!pStatList)
    {
        return;
    }

    STATLIST_MergeStatLists(pUnit, pStatList, 1);
    if (STATLIST_UnitGetStatValue(pUnit, 142, 0) <= 0)
    {
        STATLIST_SetStatIfListIsValid(nDataSet, pStatList, 39, nResist, 0);
    }

    if (STATLIST_UnitGetStatValue(pUnit, 144, 0) <= 0)
    {
        STATLIST_SetStatIfListIsValid(nDataSet, pStatList, 41, nResist, 0);
    }

    if (STATLIST_UnitGetStatValue(pUnit, 148, 0) <= 0)
    {
        STATLIST_SetStatIfListIsValid(nDataSet, pStatList, 43, nResist, 0);
    }

    STATLIST_SetStatIfListIsValid(nDataSet, pStatList, 45, nResist, 0);
}
