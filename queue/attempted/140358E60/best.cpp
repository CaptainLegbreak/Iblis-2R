#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2ClientStrc
{
    char _unk0x00[0x0C];
    unsigned char nClassId;                 // 0x0C
    char _unk0x0D[0x2E8 - 0x0D];
    unsigned char nActNo;                     // 0x2E8
    char _unk0x2E9[0x510 - 0x2E9];
    unsigned int dwFlagsEx;                 // 0x510
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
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

struct D2PlayerDataStrc
{
    char _unk0x00[0xC4];
    int nRightSkillId;                      // 0xC4
    int nLeftSkillId;                       // 0xC8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x100 - 0x18];
    D2SkillListStrc* pSkills;               // 0x100
};

struct Record_14006E750
{
    char _unk0x00[0xB0];
    short wStartSkill;                      // 0xB0
};

void* sub_000000014032B170(int nType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nAllocFlags, int nMode, int nArg9, void* pArg10);   // 0x000000014032B170
void sub_0000000140358020(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient);   // 0x0000000140358020
// iblis: differs the same object, seen through the types this unit names
void SUNITMSG_SendUnitToClient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036C9D0
void sub_000000014035FAB0(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char nAct);   // 0x000000014035FAB0
void sub_00000001402C5C90(D2UnitStrc* pPlayer, D2GameStrc* pGame);   // 0x00000001402C5C90
Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nId);   // 0x000000014006E750
void sub_0000000140368060(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerId);   // 0x0000000140368060
// iblis: differs the original passes the constant 0xFFFFFFFF as an unsigned value here
int sub_00000001403585E0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer);   // 0x00000001403585E0
bool sub_000000014029CAF0(unsigned char nMode, int nKind);   // 0x000000014029CAF0
int sub_00000001403582D0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer);   // 0x00000001403582D0
void sub_000000014031C8F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int bGameEnter);   // 0x000000014031C8F0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void CLIENTS_SetPlayerUnitAlive(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    pClient->dwFlagsEx |= 1;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, const int& nSkillId)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
    {
        return nullptr;
    }
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pSkill->nOwnerGUID == -1)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
            {
                pHighestLevelSkill = pSkill;
            }
        }
    }
    return pHighestLevelSkill;
}

// Creates a new player's unit in the game: its data, start items, start skill and quests.
// After Iblis-Codex's PLRSAVE2_CreateNewbiePlayer.
// 0x0000000140358E60
int PLRSAVE2_CreateNewbiePlayer(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc** ppPlayer)
{
    CLIENTS_SetPlayerUnitAlive(pClient);
    D2UnitStrc* pPlayer = static_cast<D2UnitStrc*>(sub_000000014032B170(0, pClient->nClassId, 0, 0, pGame, nullptr, 0, 0, 0, nullptr));
    sub_0000000140358020(pGame, pPlayer, pClient);
    SUNITMSG_SendUnitToClient(pGame, pPlayer, pClient);

    const unsigned char nAct = pClient->nActNo;
    sub_000000014035FAB0(pGame, pPlayer, nAct);
    sub_00000001402C5C90(pPlayer, pGame);

    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    pPlayerData->nLeftSkillId = 0;
    pPlayerData->nRightSkillId = 0;

    if (nAct == 0 && pPlayer)
    {
        Record_14006E750* pCharStats = sub_000000014006E750(pGame->nDataSet, pPlayer->dwClassId);
        if (pCharStats && pCharStats->wStartSkill && SKILLS_GetHighestLevelSkillFromSkillId(pPlayer, pCharStats->wStartSkill))
        {
            sub_0000000140368060(pPlayer, 0, pCharStats->wStartSkill, 0xFFFFFFFF);
            pPlayerData->nRightSkillId = pCharStats->wStartSkill;
        }
    }

    if (pGame->nDataSet != 1)
    {
        int nError = sub_00000001403585E0(pGame, pClient, pPlayer);
        if (nError)
        {
            return nError;
        }

        if (sub_000000014029CAF0(pGame->nDataSet, 4))
        {
            nError = sub_00000001403582D0(pGame, pClient, pPlayer);
            if (nError)
            {
                return nError;
            }
        }
    }

    sub_000000014031C8F0(pGame, pPlayer, 1);
    *ppPlayer = pPlayer;
    return 0;
}
