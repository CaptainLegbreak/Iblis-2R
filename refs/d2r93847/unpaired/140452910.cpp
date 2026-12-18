// 0x0000000140452910  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit53_RabiesContagion (1.14d 0x005ACA50). D2R passes the data set to the
// elemental-length helper (0x140337DA0) and the missile's cast id to the contagion helper (0x140574780).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bUnk);   // 0x0000000140337DA0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140574780(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget, int nFrame, int nSkillId, int nSkillLevel, int nCastId);   // 0x0000000140574780

// 0x0000000140452910
int sub_0000000140452910(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || !pUnit)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    const int nFrame = sub_00000001403BC0A0(pMissile) - pGame->dwGameFrame;
    if (nFrame < 10 || nFrame > sub_0000000140337DA0(pGame->nDataSet, pOwner, nSkillId, nLevel, 1))
    {
        return 1;
    }

    sub_0000000140574780(pGame, pOwner, pUnit, nFrame, nSkillId, nLevel, GetUnitCastId(pMissile));
    return 2;
}
