// 0x00000001404533C0  Source/D2Game/Missiles/MissMode.cpp
// iblis: std:c++17
// Server missile hit function 23 (missiles.txt pSrvHitFunc), used by D2R's apocalypse: with a skill and level on
// the missile and an owner, the missile targets what it hit and 0x140435490 runs the record's +0x70 entry.

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0x70];
    int n70;                                         // +0x70
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034E0C0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_0000000140435490(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam, int nSkillId, int nSkillLevel, int nCastId);   // 0x0000000140435490

// 0x00000001404533C0
int sub_00000001404533C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
#line 5948 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSkillLevel = sub_00000001403BB470(pMissile);
    if (nSkillId <= 0 || nSkillLevel <= 0 || !SUNIT_GetOwner(pGame, pMissile))
    {
        return 1;
    }

    if (pTarget)
    {
        UNITS_SetTargetUnit(pMissile, pTarget);
    }

    sub_0000000140435490(pGame, pMissile, pMissilesTxtRecord->n70, nSkillId, nSkillLevel, GetUnitCastId(pMissile));
    return 1;
}
