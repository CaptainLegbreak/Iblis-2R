// 0x000000014045EF10  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit21_BattleCry (1.14d 0x005AB500). D2R's state-list block has 8-byte pointers.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    char _unk0x074[0xC];
    int dwAuraLenCalc;                               // +0x80
    char _unk0x084[0x1E];
    short wAuraTargetState;                          // +0xA2
};

struct StateListParams
{
    D2UnitStrc* pCaster;                             // +0x00
    D2UnitStrc* pTarget;                             // +0x08
    int nSkillId;                                    // +0x10
    int nSkillLevel;                                 // +0x14
    int nDuration;                                   // +0x18
    int nExpireFrame;                                // +0x1C
    int nFlags;                                      // +0x20
    int nState;                                      // +0x24
    void* pCallback;                                 // +0x28
};

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int sub_0000000140432A10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned int nAuraFilter);   // 0x0000000140432A10
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2StatListStrc* sub_0000000140433D20(StateListParams* pParams);   // 0x0000000140433D20
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int);   // 0x0000000140574480

// 0x000000014045EF10
int sub_000000014045EF10(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || !pUnit)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState > sub_00000001402141A0(pGame->nDataSet))
    {
        return 1;
    }

    unsigned int nAuraFilter = pSkillsTxtRecord->dwAuraFilter;
    if (nAuraFilter)
    {
        nAuraFilter = 0xA783;
    }

    if (!sub_0000000140432A10(pOwner, pUnit, nAuraFilter))
    {
        return 1;
    }

    StateListParams curse = {};
    curse.pCaster = pOwner;
    curse.pTarget = pUnit;
    curse.nSkillId = nSkillId;
    curse.nSkillLevel = nLevel;
    curse.nDuration = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nLevel);
    curse.nState = pSkillsTxtRecord->wAuraTargetState;
    curse.pCallback = nullptr;

    D2StatListStrc* pStatList = sub_0000000140433D20(&curse);
    if (pStatList)
    {
        sub_0000000140574480(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nLevel);
    }

    return 0;
}
