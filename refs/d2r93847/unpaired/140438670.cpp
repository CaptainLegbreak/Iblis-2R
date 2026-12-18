// Adapted from Iblis-Codex SKILLS_TryIncreaseSkillLevel (Source/D2Game/SKILLS/Skills.cpp) and D2MOO.
// D2R takes the data set from the caller and adds a skill-start hook through a function table
// around a cast-id swap (two calls D2RLoader redirected to D2RCore).
struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc;

struct D2SkillStrc
{
    char _unk0x00[0x40];
    int nLevel;                                      // +0x40
};

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
    char _unk0x02[0x22];
    unsigned char nFlags24;                          // +0x24
    char _unk0x25[0x27];
    short wSrvStFunc;                                // +0x4C
    char _unk0x4E[0x1C2];
    int dwSkPoints;                                  // +0x210
};

typedef void (*SkillHookFn)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0
extern SkillHookFn g_000000014238E710[91]; // 0x000000014238E710

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the -1 owner is materialised as mov r8d, 0xFFFFFFFF, which only an unsigned parameter reproduces
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the third argument is set as a 32-bit value (lea r8d, [rbx + 1])
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0
D2SkillStrc* SKILLS_AddSkill(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014033A010
// iblis: differs the add-skill result is the new skill (tested and read at +0x40)
void sub_000000014033F830(D2UnitStrc* pUnit, unsigned char bRefresh);   // 0x000000014033F830
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
void sub_00000001405005A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001405005A0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_00000001404387C0_Unknown(D2GameStrc* pGame);
void sub_00000001404387D6_Unknown(D2UnitStrc* pUnit, int nCastId);
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047F330(D2ClientStrc* pClient, D2UnitStrc* pPlayer, unsigned short nSkillId, unsigned char nArg1, int nArg2);   // 0x000000014047F330
// iblis: differs the level is passed as a byte (movzx r9d, bl)
int sub_0000000140337720(unsigned char nDataSet, int nSkillId);   // 0x0000000140337720
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_0000000140337890(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x0000000140337890

// 0x0000000140438670
int SKILLS_TryIncreaseSkillLevel(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nRequiredSkillPoints = 1;
    if (pSkillsTxtRecord->dwSkPoints != -1)
    {
        int nSkillLevel = 0;
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
        if (pSkill)
        {
            nSkillLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSkill, 1, 0);
        }

        nRequiredSkillPoints = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwSkPoints, nSkillId, nSkillLevel);
    }

    if (STATLIST_GetUnitBaseStat(pUnit, 5, 0) < nRequiredSkillPoints)
    {
        return 0;
    }

    sub_00000001402F34F0(pUnit, 5, -nRequiredSkillPoints, 0);

    D2SkillStrc* pSkill = SKILLS_AddSkill(pUnit, nSkillId);
    sub_000000014033F830(pUnit, 1);

    if (UNITS_GetUnitType(pUnit) == 0)
    {
        sub_00000001405005A0(SUNIT_GetGameFromUnit(pUnit), pUnit);
    }

    const D2SkillsTxt* pRecord = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId);
    if (pSkill)
    {
        if (pRecord && (pRecord->nFlags24 & gdwBitMasks[4]))
        {
            const short nFunc = pRecord->wSrvStFunc;
            if ((unsigned short)nFunc <= 90 && g_000000014238E710[nFunc])
            {
                const int nNewCastId = sub_00000001404387C0_Unknown(SUNIT_GetGameFromUnit(pUnit));
                const int nOldCastId = GetUnitCastId(pUnit);
                sub_00000001404387D6_Unknown(pUnit, nNewCastId);
                const SkillHookFn pfnHook = g_000000014238E710[nFunc];
                const int nSkillLevel = pSkill->nLevel;
                D2GameStrc* pGame = SUNIT_GetGameFromUnit(pUnit);
                pfnHook(pGame, pUnit, nSkillId, nSkillLevel);
                sub_00000001404387D6_Unknown(pUnit, nOldCastId);
            }
        }

        const int nLevel = sub_000000014033D1E0_GetSkillLevel(pUnit, pSkill, 0, 0);
        sub_000000014047F330(SUNIT_GetClientFromPlayer(pUnit), pUnit, (unsigned short)nSkillId, nLevel, 0);

        const int nPassiveState = sub_0000000140337720(nDataSet, nSkillId);
        if (nPassiveState)
        {
            STATES_ToggleState(pUnit, nPassiveState, 1);
        }

        sub_0000000140337890(pUnit, nSkillId, 0);
        return 1;
    }

    sub_00000001402F34F0(pUnit, 5, nRequiredSkillPoints, 0);
    return 0;
}
