// 0x000000014057A7C0  Source/D2Game/Skills/SkillMonst.cpp
// Server skill do function 111 (Iblis-Codex SKILLS_SrvDo111_FetishAura): every friendly fetish and fetish shaman
// class around the target position gets the skill's state. Adapted from Iblis-Codex; D2R walks the unit search
// result as a pointer range.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x1B8];
    int dwParam[8];                                  // +0x1B8
};

struct D2UnitFindDataStrc
{
    D2UnitStrc** pUnitsArray;                        // +0x00
    unsigned long long nIndex;                       // +0x08

    D2UnitStrc** begin() { return pUnitsArray; }
    D2UnitStrc** end() { return pUnitsArray + nIndex; }
};

int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitFindDataStrc* sub_0000000140434FD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSize, int nX, int nY);   // 0x0000000140434FD0
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048E460
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
int sub_0000000140559B90(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140559B90
void sub_00000001404341E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nStatId, int nState, void* pCallback);   // 0x00000001404341E0
void sub_00000001404358B0(D2GameStrc* pGame, D2UnitFindDataStrc* pUnitFindData);   // 0x00000001404358B0

// 0x000000014057A7C0
int SKILLS_SrvDo111_FetishAura(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    const int nSize = pSkillsTxtRecord->dwParam[3] + 2 * nSkillLevel;
    D2UnitFindDataStrc* pUnitFindData = sub_0000000140434FD0(pGame, pUnit, nSize, nX, nY);
    for (D2UnitStrc* pFoundUnit : *pUnitFindData)
    {
        if (!sub_000000014048E460(pGame, pUnit, pFoundUnit))
        {
#line 2751 "D2Game\\src\\Skills\\SkillMonst.cpp"
            switch (static_cast<unsigned int>(UNITS_GetUnitClassId(pFoundUnit, __FILE__, __LINE__)))
            {
            case 141:
            case 142:
            case 143:
            case 144:
            case 145:
            case 396:
            case 397:
            case 398:
            case 399:
            case 400:
                if (sub_0000000140559B90(pGame, pUnit, pFoundUnit))
                {
                    sub_00000001404341E0(pUnit, pFoundUnit, nSkillId, nSkillLevel, 68, 25, nullptr);
                }
                break;
            }
        }
    }

    sub_00000001404358B0(pGame, pUnitFindData);
    return 1;
}
