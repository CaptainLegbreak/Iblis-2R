// 0x000000014045B530  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo32_TigerFury and MISSMODE_SrvDo07_GuidedArrow_BoneSpirit (1.14d 0x005B03E0,
// 0x005AE780; the latter inlined here as in the original). D2R's missile params carry the cast id (+0x68).
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile;                               // +0x3A
    char _unk0x3C[0x20];
    int dwParam0;                                    // +0x5C
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    int nLoops;
    unsigned char pad0048[0x20];
    int nCastId;
    unsigned char pad006c[0x2c];
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
void sub_0000000140491B50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491B50
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

static __forceinline int MISSMODE_SrvDo07_GuidedArrow_BoneSpirit(D2GameStrc* pGame, D2UnitStrc* pMissile)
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

        int nParam = pMissilesTxtRecord->dwParam0;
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

// 0x000000014045B530
int MISSMODE_SrvDo32_TigerFury(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2949 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile < 0)
    {
        return 2;
    }

    if (sub_0000000140381810(sub_000000014034AE80(pMissile)))
    {
        D2MissileStrc missileParams = {};
        missileParams.dwFlags = 1;
        missileParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
        missileParams.pOrigin = pMissile;
        missileParams.nSkill = sub_00000001403BC450(pMissile);
        missileParams.nSkillLevel = sub_00000001403BB470(pMissile);
        missileParams.nCastId = GetUnitCastId(pMissile);
        missileParams.nMissile = pMissilesTxtRecord->wSubMissile;
        sub_00000001405371A0(pGame, &missileParams);
    }

    return MISSMODE_SrvDo07_GuidedArrow_BoneSpirit(pGame, pMissile);
}
