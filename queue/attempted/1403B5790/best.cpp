#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x16C];
    int nSkillUseCounter;                   // 0x16C
};

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0xD8 - 0x04];
    D2GameStrc* pGame;                      // 0xD8
    char _unk0xE0[0x100 - 0xE0];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x12C - 0x108];
    int dwOwnerGUID;                        // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x24];
    unsigned char nFlags[4];                // 0x24
    char _unk0x28[0x4C - 0x28];
    short wSrvDoFunc;                       // 0x4C
};

struct D2DataTablesStrc
{
    char _unk0x00[0x11F0];
    int nSkillsTxtRecordCount;              // 0x11F0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
typedef int (*SKILLDOFUNCTION)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);

extern SKILLDOFUNCTION g_000000014164C710[];   // 0x000000014164C710
void sub_000000014028FEF0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove);   // 0x000000014028FEF0
void sub_000000014028F7C0(D2UnitStrc* pUnit, bool bRefresh);   // 0x000000014028F7C0
void sub_00000001403640F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403640F0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        {
            return pSkill;
        }
    }
    return nullptr;
}

inline int GAME_GetNextCastId(D2GameStrc* pGame)
{
    int nCastId = -1;
    if (pGame)
    {
        nCastId = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
        pGame->nSkillUseCounter = nCastId;
    }
    return nCastId;
}

inline void SKILLS_RunDoFunction(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, SKILLDOFUNCTION pfDo)
{
    const int nCastId = pUnit->dwOwnerGUID;
    pUnit->dwOwnerGUID = GAME_GetNextCastId(pUnit->pGame);
    pfDo(pUnit->pGame, pUnit, nSkillId, nSkillLevel);
    pUnit->dwOwnerGUID = nCastId;
}

// Gives a unit a skill at a level; a skill marked for it runs its server function at once.
// After Iblis-Codex's D2GAME_SetSkills.
// 0x00000001403B5790
void D2GAME_SetSkills(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    if (nSkillId >= 0 && nSkillId < DATATBLS_GetDataTables(nDataSet)->nSkillsTxtRecordCount)
    {
        sub_000000014028FEF0(pUnit, nSkillId, nSkillLevel, bRemove);
        sub_000000014028F7C0(pUnit, true);
        D2_ASSERT(pUnit);
        if (pUnit->dwUnitType == 0)
        {
            sub_00000001403640F0(pUnit->pGame, pUnit);
        }

        Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nDataSet, nSkillId);
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
        if (pSkill && pSkillsTxtRecord && (pSkillsTxtRecord->nFlags[0] & 0x10))
        {
            const short nFunction = pSkillsTxtRecord->wSrvDoFunc;
            if (nFunction >= 0 && nFunction < 91)
            {
                SKILLDOFUNCTION pfDo = g_000000014164C710[nFunction];
                if (pfDo)
                {
                    SKILLS_RunDoFunction(pUnit->pGame, pUnit, nSkillId, pSkill->nSkillLevel, pfDo);
                }
            }
        }
    }
}
