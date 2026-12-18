// 0x00000001404608E0  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit40_CatapultSpikeBall (1.14d 0x005AC250). D2R passes the missile's cast id
// to the missiles-around-target helper (0x14056D4C0).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wHitSubMissile[1];                         // +0x46
    char _unk0x48[0x28];
    int n70;                                         // +0x70
    int n74;                                         // +0x74
};

struct D2SkillsTxt
{
    char _unk0x000[0x19C];
    int nNextHitDelayCalc;                           // +0x19C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_000000014056D4C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSubMissiles, int nAuraRange, int nSkillId, int nSkillLevel, int nCastId);   // 0x000000014056D4C0

// 0x00000001404608E0
int sub_00000001404608E0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5346 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile[0] < 0)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    const int nLevel = sub_00000001403BB470(pMissile);
    int nCalc = pMissilesTxtRecord->n70 + (nLevel - 1) * pMissilesTxtRecord->n74;
    if (nCalc <= 0)
    {
        const int nSkillId = sub_00000001403BC450(pMissile);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxtRecord)
        {
            return 1;
        }

        nCalc = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->nNextHitDelayCalc, nSkillId, nLevel);
        if (nCalc < 1)
        {
            nCalc = 1;
        }
    }

    const int nCastId = GetUnitCastId(pMissile);
    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSubMissile = pMissilesTxtRecord->wHitSubMissile[0];
    D2UnitStrc* pTarget = SUNIT_GetOwner(pGame, pMissile);
    sub_000000014056D4C0(pGame, pMissile, pTarget, nSubMissile, nCalc, nCalc / 4, nSkillId, nLevel, nCastId);
    return 1;
}
