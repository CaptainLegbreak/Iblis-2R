// 0x00000001405546B0  Source/D2Game/Skills/SkillSor.cpp
// Server skill do function 20 (Iblis-Codex SKILLS_SrvDo020_StaticField): every unit in the aura range loses a
// percentage of its life, down to the difficulty's static field floor. Adapted from Iblis-Codex; D2R takes the
// difficulty from the unit's level settings and lets 0x140432C40 handle the skill first.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty = 0;                   // +0x00
    unsigned char nDataSet = 0;                      // +0x01
    int nField04 = 0;                                // +0x04
    unsigned char nField08 = 0;                      // +0x08
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    unsigned int dwAuraFilter;                       // +0x70
    char _unk0x74[0x10];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x108];
    int dwCalc[2];                                   // +0x190
    char _unk0x198[0xEC];
    unsigned char nEType;                            // +0x284
};

struct D2DifficultyLevelsTxt
{
    char _unk0x00[0x68];
    int dwStaticFieldMin;                            // +0x68
};

struct D2StaticFieldCallbackArgStrc
{
    int nMinDamage;                                  // +0x00
    int nDamagePct;                                  // +0x04
    int nStaticFieldMin;                             // +0x08
    int nElementalLength;                            // +0x0C
    int nElementalType;                              // +0x10
};

struct D2AuraCallbackStrc;
using AuraCallback = int (*)(D2AuraCallbackStrc*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitLevelSettingsStrc sub_000000014048FF40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FF40
D2DifficultyLevelsTxt* sub_0000000140300830(unsigned char nDataSet, unsigned char nDifficulty);   // 0x0000000140300830
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bUnknown);   // 0x0000000140337DA0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140432C40
void SKILLS_IterateAuraTargets(D2GameStrc*, D2UnitStrc*, int, int, int, unsigned int, AuraCallback, void*, int, const char*, int);   // 0x00000001404327D0
// iblis: differs the context is whatever the caller's callback takes; here a D2StaticFieldCallbackArgStrc, not a Warlock damage payload
int sub_00000001405556A0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x00000001405556A0

// 0x00000001405546B0
int SKILLS_SrvDo020_StaticField(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const D2UnitLevelSettingsStrc tSettings = sub_000000014048FF40(pGame, pUnit);
    D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = sub_0000000140300830(pGame->nDataSet, tSettings.nDifficulty);
    if (!pDifficultyLevelsTxtRecord)
    {
        return 0;
    }

    D2StaticFieldCallbackArgStrc staticField;
    staticField.nMinDamage = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    staticField.nDamagePct = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    staticField.nStaticFieldMin = 0;
    if (tSettings.nDataSet != 1)
    {
        staticField.nStaticFieldMin = pDifficultyLevelsTxtRecord->dwStaticFieldMin;
    }

    staticField.nElementalLength = sub_0000000140337DA0(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1);
    staticField.nElementalType = pSkillsTxtRecord->nEType;

    if (!sub_0000000140432C40(pGame, pUnit, pSkillsTxtRecord, nSkillId, nSkillLevel))
    {
        const int nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
        SKILLS_IterateAuraTargets(pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, sub_00000001405556A0, &staticField, 0, "D2Game\\src\\Skills\\SkillSor.cpp", 596);
    }

    return 1;
}
