struct D2UnitStrc;

struct D2GameStrc
{
    char pad[0x106];
    unsigned char nDataFlag;
};

// Aura and pet terminology follows D2MOO (MIT); the field offsets here are for D2R.
struct D2SkillsTxt
{
    char pad[0x6e];
    short wAuraStat;
    char pad70[0x10];
    int dwAuraLenCalc;
    char pad84[0x1c];
    short nAuraState;
    char pada2[0x70];
    signed char nPetType;
    char pad113[0x7d];
    int dwFormula;
};

struct AuraParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pPrevious;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    int nExtra0;
    int nExtra1;
};

struct WarlockPetParams
{
    D2UnitStrc* pTarget;
    D2SkillsTxt* pSkill;
    int nValue;
    int nStat;
    AuraParams aura;
};

using PetCallback = int (*)(D2GameStrc*, D2UnitStrc*, WarlockPetParams*);
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char flag, int skill); // 0x0000000140097790
int sub_00000001402141A0(unsigned char flag); // 0x00000001402141A0
int sub_00000001402B4420(unsigned char flag); // 0x00000001402B4420
void STATES_ToggleState(D2UnitStrc* unit, int state, int enabled); // 0x00000001403354C0
int sub_00000001403B5160(unsigned char flag, D2UnitStrc* unit, int formula, int skill, int level); // 0x00000001403B5160
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* game, D2UnitStrc* unit); // 0x000000014048FE20
void sub_00000001404FF990(D2GameStrc* game, D2UnitStrc* caster, PetCallback callback, WarlockPetParams* params, bool mode); // 0x00000001404FF990
void sub_00000001404FFA70(D2GameStrc* game, D2UnitStrc* caster, PetCallback callback, WarlockPetParams* params, int petType, bool mode); // 0x00000001404FFA70
int sub_0000000140522530(D2GameStrc* game, D2UnitStrc* unit, WarlockPetParams* params); // 0x0000000140522530

// 0x0000000140522390
int sub_0000000140522390(D2GameStrc* game, D2UnitStrc* caster, int skill, int level)
{
    D2UnitStrc* target = SKILLS_GetTargetUnit(game, caster);
    if (!target)
        return 0;
    D2SkillsTxt* record = SKILLS_GetSkillsTxtRecord(game->nDataFlag, skill);
    if (!record)
        return 0;

    const int value = sub_00000001403B5160(game->nDataFlag, caster, record->dwFormula, skill, level);
    WarlockPetParams params;
    params.aura = {};
    params.pTarget = target;
    params.pSkill = record;
    params.nValue = value;
    params.nStat = record->wAuraStat;
    params.aura.nState = record->nAuraState;
    if (params.aura.nState >= 0 && params.aura.nState < sub_00000001402141A0(game->nDataFlag))
    {
        params.aura.pCaster = caster;
        params.aura.pPrevious = nullptr;
        params.aura.nSkillId = skill;
        params.aura.nSkillLevel = level;
        params.aura.nDuration = sub_00000001403B5160(game->nDataFlag, caster, record->dwAuraLenCalc, skill, level);
        params.aura.nExpireFrame = -1;
        params.aura.nFlags = 0;
        params.aura.nState = record->nAuraState;
    }

    const int petType = record->nPetType;
    if (petType > 0 && petType < sub_00000001402B4420(game->nDataFlag))
        sub_00000001404FFA70(game, caster, sub_0000000140522530, &params, petType, true);
    else
        sub_00000001404FF990(game, caster, sub_0000000140522530, &params, false);

    STATES_ToggleState(target, 104, 1);
    return 1;
}

