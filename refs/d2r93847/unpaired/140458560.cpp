// iblis: std:c++17
// 0x0000000140458560  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo07_GuidedArrow_BoneSpirit (1.14d 0x005AE780). D2R reads the path through an
// accessor and its path compute takes 1 as its last argument.
struct D2UnitStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int nSubMissileFrame[1];                         // +0x5C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
void sub_0000000140491B50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491B50
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140458560
int sub_0000000140458560(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 1580 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || sub_000000014034C2C0(pOwner) || sub_00000001402F0750(UNITS_GetRoom(pMissile)))
    {
        return 2;
    }

    if (sub_00000001403BC0A0(pMissile) & 1)
    {
        sub_0000000140491B50(pGame, pMissile);

        D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
        D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pMissile);
        if (pTarget && (sub_000000014034C2C0(pTarget) || !sub_000000014048E460(pGame, pOwner, pTarget)))
        {
            pTarget = nullptr;
        }

        int nParam = pMissilesTxtRecord->nSubMissileFrame[0];
        if (nParam <= 0)
        {
            nParam = 5;
        }

        if (pTarget && !(MISSILE_GetFramesLeft(pMissile) % nParam))
        {
            const int nDistance = DRLG_UnitEdgeDistance(pMissile, pTarget);
            if (nDistance > 3 && nDistance < 25)
            {
                sub_0000000140340E70(pPath, pMissile, 0, 1);
            }
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
