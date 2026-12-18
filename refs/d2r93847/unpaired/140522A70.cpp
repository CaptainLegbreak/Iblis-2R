// Area iteration interface and skill fields cross-checked with D2MOO (MIT).
struct D2UnitStrc;
struct D2AuraCallbackStrc;
struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x70];
    unsigned int dwAuraFilter;
    unsigned char pad1[0xc];
    int dwAuraLenCalc;
    int dwAuraRangeCalc;
    unsigned char pad2[0x1a];
    short wAuraTargetState;
    unsigned char pad3[0xf4];
    int dwCalc;
};

struct WarSkillUse
{
    int nCharges;
    int nSkillId;
    int nSkillLevel;
    int nAuraLength;
    D2SkillsTxt* pSkillsTxt;
};

using AuraCallback = int (*)(D2AuraCallbackStrc*, D2UnitStrc*);

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*);  // 0x000000014048FE20
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int);  // 0x0000000140097790
int sub_00000001402141A0(unsigned char);  // 0x00000001402141A0
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int);  // 0x00000001403B5160
void SKILLS_IterateAuraTargets(D2GameStrc*, D2UnitStrc*, int, int, int, unsigned int, AuraCallback, void*, int, const char*, int);  // 0x00000001404327D0
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc*, D2UnitStrc*, int*, int*);  // 0x0000000140432B70
bool sub_0000000140432C40(D2GameStrc*, D2UnitStrc*, D2SkillsTxt*, int, int);  // 0x0000000140432C40
void sub_000000014051DE30(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, WarSkillUse*);  // 0x000000014051DE30
int sub_0000000140522C30(D2AuraCallbackStrc*, D2UnitStrc*);  // 0x0000000140522C30

// 0x0000000140522A70
int sub_0000000140522A70(D2GameStrc* pGame, D2UnitStrc* pCaster, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pCaster);
    if (!pTarget)
        return 0;

    D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->wAuraTargetState < 0
        || pSkillsTxt->wAuraTargetState >= sub_00000001402141A0(pGame->nTableSet))
        return 0;

    WarSkillUse use = {
        sub_00000001403B5160(pGame->nTableSet, pCaster, pSkillsTxt->dwCalc, nSkillId, nSkillLevel),
        nSkillId,
        nSkillLevel,
        sub_00000001403B5160(pGame->nTableSet, pCaster, pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel),
        pSkillsTxt,
    };

    sub_000000014051DE30(pGame, pCaster, pTarget, &use);
    --use.nCharges;

    if (!sub_0000000140432C40(pGame, pCaster, pSkillsTxt, nSkillId, nSkillLevel))
    {
        int nX;
        int nY;
        if (!D2GAME_GetXAndYFromTargetUnit(pGame, pCaster, &nX, &nY))
            return 0;

#line 2014 "D2Game\\src\\Skills\\SkillWar.cpp"
        SKILLS_IterateAuraTargets(pGame, pCaster, nX, nY,
            sub_00000001403B5160(pGame->nTableSet, pCaster, pSkillsTxt->dwAuraRangeCalc, nSkillId, nSkillLevel),
            pSkillsTxt->dwAuraFilter, sub_0000000140522C30, &use, 0, __FILE__, __LINE__ - 2);
    }

    return 1;
}

