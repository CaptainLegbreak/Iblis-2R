#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2SkillStrc
{
    void* pSkillsTxt;                       // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2UnitStrc
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x84];
    int auraRange;                            // 0x84
};

struct SkillRange_1400D9480
{
    char _unk0x00[0x08];
    float fRange;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    bool bEnabled;                          // 0x10
    char _unk0x11[0x14 - 0x11];
    int nMaxLevel;                          // 0x14
    char _unk0x18[0x78 - 0x18];
};

struct PlayerSkill_1400D9480
{
    int nSkillId;                           // 0x00
    int nOwnerGUID;                         // 0x04
    char _unk0x08[0xB8 - 0x08];
};

struct Input_1400D9480
{
    char _unk0x00[0xD4C];
    PlayerSkill_1400D9480 aPlayers[12];     // 0xD4C
    char _unk0x15EC[0x1610 - 0x15EC];
    SkillRange_1400D9480* pRanges;          // 0x1610
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_00000001400744E0(void* pHandle);   // 0x00000001400744E0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
D2SkillStrc* sub_000000014028FAC0(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014028FAC0
// iblis: differs the same object, seen through the types this unit names
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
    {
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

// How far the skill a player has chosen reaches: the table's range, or for skill 0x84 what its level gives.
// 0x00000001400D9480
float sub_00000001400D9480(Input_1400D9480* pInput, D2UnitStrc* pUnit, bool bFullLevel)
{
    const unsigned int nPlayer = sub_00000001400744E0(pUnit);
    float fRange = pInput->pRanges[pInput->aPlayers[nPlayer].nSkillId].fRange;
    if (pInput->pRanges[pInput->aPlayers[nPlayer].nSkillId].bEnabled)
    {
        Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(!pUnit ? (unsigned char)0 : pUnit->nDataSet, pInput->aPlayers[nPlayer].nSkillId);
        if (pSkillsTxtRecord)
        {
            D2SkillStrc* pSkill = sub_000000014028FAC0(pUnit, pInput->aPlayers[nPlayer].nSkillId, pInput->aPlayers[nPlayer].nOwnerGUID);
            int nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
            if (!bFullLevel)
            {
                const int nMaxLevel = pInput->pRanges[pInput->aPlayers[nPlayer].nSkillId].nMaxLevel;
                if (nMaxLevel >= 0)
                {
                    nSkillLevel = nSkillLevel > nMaxLevel ? nMaxLevel : nSkillLevel;
                }
            }

            if (pInput->aPlayers[nPlayer].nSkillId == 0x84)
            {
                fRange = static_cast<float>(sub_00000001402C1610(!pUnit ? (unsigned char)0 : pUnit->nDataSet, pUnit, pSkillsTxtRecord->auraRange, 0x84, nSkillLevel));
            }
        }
    }
    return fRange;
}
