// 0x0000000140522E70 Source/D2Game/Skills/SkillWar.cpp
// Classic skill-record naming follows D2MOO (MIT); offsets are specific to this build.
struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad000[0x24];
    unsigned char nFlags24;
    unsigned char pad025[0x43];
    short wSrvMissileA;
    unsigned char pad06A[0x136];
    unsigned int dwCalc1A0;
    unsigned int dwCalc1A4;
};

struct D2WarlockProjectileTargets
{
    unsigned long long nNextSlot;
    D2UnitStrc* aUnits[64];
};

extern "C" void* memset(void*, int, unsigned long long);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int);                                              // 0x0000000140097790
int sub_00000001401B89A0(unsigned char);                                                                       // 0x00000001401B89A0
int sub_000000014033B290(D2UnitStrc*, int*);                                                                    // 0x000000014033B290
int sub_000000014033F160(int);                                                                                // 0x000000014033F160
void UNITS_SetUnitFlag40(D2UnitStrc*, int);                                                                    // 0x000000014034E790
int sub_00000001403B5160(unsigned char, D2UnitStrc*, unsigned int, int, int);                                  // 0x00000001403B5160
int sub_00000001403B7490(D2UnitStrc*);                                                                         // 0x00000001403B7490
bool sub_00000001405230A0(D2GameStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int, int, int);                    // 0x00000001405230A0
bool sub_0000000140523370(D2GameStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int, int, int, int, bool, bool, bool, D2WarlockProjectileTargets*);   // 0x0000000140523370
extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

// 0x0000000140522E70
int sub_0000000140522E70(D2GameStrc* pGame, D2UnitStrc* pCaster, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* const pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkill)
        return 0;

    UNITS_SetUnitFlag40(pCaster, 1);
    const int nCalc0 = sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->dwCalc1A0, nSkillId, nSkillLevel);
    if (nCalc0 <= 0)
        return 0;

    const int nCalc1 = sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->dwCalc1A4, nSkillId, nSkillLevel);
    if (pSkill->wSrvMissileA > -1)
    {
        if (pSkill->wSrvMissileA < sub_00000001401B89A0(pGame->nDataSet))
        {
            const int nProjectile = pSkill->wSrvMissileA;
            const bool bFlag2 = (pSkill->nFlags24 & gdwBitMasks[1]) != 0;
            const bool bFlag1 = (pSkill->nFlags24 & gdwBitMasks[0]) != 0;
            D2WarlockProjectileTargets tTargets;
            memset(tTargets.aUnits, 0, sizeof(tTargets.aUnits));
            tTargets.nNextSlot = 1;
            return sub_0000000140523370(pGame, pCaster, pSkill, nSkillId, nSkillLevel, nCalc0,
                nCalc1, nProjectile, bFlag2, true, bFlag1, &tTargets);
        }
    }

    if (sub_00000001403B7490(pCaster))
    {
        const int nAlternate = sub_000000014033B290(pCaster, &nSkillLevel);
        const bool bFlag1 = sub_000000014033F160(nAlternate) != 0;
        D2WarlockProjectileTargets tTargets;
        memset(tTargets.aUnits, 0, sizeof(tTargets.aUnits));
        tTargets.nNextSlot = 1;
        return sub_0000000140523370(pGame, pCaster, pSkill, nSkillId, nSkillLevel, nCalc0,
            nCalc1, nAlternate, false, true, bFlag1, &tTargets);
    }

    return sub_00000001405230A0(pGame, pCaster, pSkill, nSkillId, nSkillLevel, nCalc0, nCalc1);
}
