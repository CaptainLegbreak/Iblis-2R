// Adds a skill to a unit, or raises the level of the one it has. From Iblis-Codex's SKILLS_AddSkill (Skills.cpp);
// D2R allocates the skill from the skill pool under its lock and caps the level by the data set's max level.
typedef unsigned long long size_t;

extern "C" void* memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

struct D2UnitStrc;
struct D2PoolLock;
struct D2Pool;

struct D2SkillsTxt
{
    char _unk0x00[0x30];
    char nAnim;                                      // +0x30
    char nMonAnim;                                   // +0x31
    char _unk0x32[0x82];
    short nPassiveState;                             // +0xB4
};

struct D2SkillStrc
{
    const D2SkillsTxt* pSkillsTxt;                   // +0x00
    D2SkillStrc* pNextSkill;                         // +0x08
    int nMode;                                  // +0x10
    char _unk0x14[0x2C];
    int nLevel;                                      // +0x40
    char _unk0x44[0x8];
    int nOwnerGUID;                                  // +0x4C
    char _unk0x50[0x8];
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;                        // +0x00
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
D2SkillStrc* UNITS_GetStartSkill(D2UnitStrc* hUnit);   // 0x000000014034B720
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0
void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void* sub_00000001412302E0(D2Pool* pPool);   // 0x00000001412302E0
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int sub_0000000140214220(unsigned char nDataSet, int nSkillId);   // 0x0000000140214220
void sub_0000000140337890(D2UnitStrc* pUnit, int nSkillId, int nArg);   // 0x0000000140337890

extern D2PoolLock g_0000000142A9AA98;   // 0x0000000142A9AA98
extern D2Pool g_0000000142A9AA00;   // 0x0000000142A9AA00

static __forceinline short SKILLS_GetPassiveState(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    return pSkillsTxtRecord ? pSkillsTxtRecord->nPassiveState : 0;
}

// 0x000000014033A010
D2SkillStrc* SKILLS_AddSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit)
    {
        return nullptr;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId);
    if (!pSkillsTxtRecord)
    {
        return nullptr;
    }

    const short nPassiveState = SKILLS_GetPassiveState(pUnit, nSkillId);
    if (nPassiveState > 0)
    {
        STATES_ToggleState(pUnit, nPassiveState, 1);
    }

    D2SkillStrc* pSkill = UNITS_GetStartSkill(pUnit);
    while (pSkill && (pSkill->pSkillsTxt != pSkillsTxtRecord || pSkill->nOwnerGUID != -1))
    {
        pSkill = pSkill->pNextSkill;
    }

    if (!pSkill)
    {
        D2SkillListStrc* pSkillList = UNITS_GetSkillList(pUnit);
        if (!pSkillList)
        {
            return nullptr;
        }

        sub_000000014122AD60(&g_0000000142A9AA98);
        pSkill = static_cast<D2SkillStrc*>(sub_00000001412302E0(&g_0000000142A9AA00));
        sub_000000014122AD90(&g_0000000142A9AA98);
        memset(pSkill, 0, sizeof(D2SkillStrc));
        pSkill->pSkillsTxt = pSkillsTxtRecord;

        if (UNITS_GetUnitType(pUnit) == 1)
        {
            pSkill->nMode = pSkillsTxtRecord->nMonAnim;
        }
        else if (UNITS_GetUnitType(pUnit) == 0 && UNITS_GetUnitClassId(pUnit, "D2Common\\src\\Skills\\Skills.cpp", 1111) == 6 && nSkillId == 5)
        {
            pSkill->nMode = 16;
        }
        else
        {
            pSkill->nMode = pSkillsTxtRecord->nAnim;
        }

        pSkill->nLevel = 1;
        pSkill->nOwnerGUID = -1;
        pSkill->pNextSkill = nullptr;

        D2SkillStrc* pPreviousSkill = pSkillList->pFirstSkill;
        if (pPreviousSkill)
        {
            while (pPreviousSkill->pNextSkill)
            {
                pPreviousSkill = pPreviousSkill->pNextSkill;
            }
            pPreviousSkill->pNextSkill = pSkill;
        }
        else
        {
            pSkillList->pFirstSkill = pSkill;
        }

        sub_0000000140337890(pUnit, nSkillId, 0);
        return pSkill;
    }

    if (pSkill->nLevel < sub_0000000140214220(UNITS_GetDataSet(pUnit), nSkillId) || UNITS_GetUnitType(pUnit) == 1)
    {
        ++pSkill->nLevel;
    }

    sub_0000000140337890(pUnit, nSkillId, 0);
    return pSkill;
}
