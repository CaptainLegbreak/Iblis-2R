// Converted from Iblis-Codex SKILLS_SrvDo056_Golem (1.14d 0x005C5100, Source/D2Game/SKILLS/SkillNec.cpp) and adapted to the D2R layout.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1D0 - 0x107];
    void* pMonsterRegions[1024];            // 0x1D0
};
struct D2PathStrc
{
    char p00[0x70];
    D2UnitStrc* pTarget;                    // 0x70
};
struct D2MonsterDataStrc
{
    char p00[0x1A];
    unsigned short wFlags1A;                // 0x1A
    char p1C[0x04];
    char p20[0x10];
    unsigned char nFlags30;                 // 0x30
    char p31[0x07];
    struct D2AiControlStrc* pAiControl;     // 0x38
    char p40[0x34];
    int nRegion;                            // 0x74
};
struct D2AiControlStrc
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerGUID;                         // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x04];
    void* pData;                            // 0x010
    char p018[0x20];
    D2PathStrc* pDynamicPath;               // 0x038
    char p040[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    unsigned char nFlags26;                 // 0x026
    unsigned char nFlags27;                 // 0x027
    char p028[0xE8];
    short wSummon;                          // 0x110
    unsigned char nPetType;                 // 0x112
    unsigned char nSumMode;                 // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct D2DataTablesStrc
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0x0F98
    char p0F9C[0x1300 - 0xF9C];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C
};
struct D2MonsterRegionStrc
{
    char p00[0x2D4];
    int nCount2D4;                          // 0x2D4
};
struct Record_14006CAE0
{
    char p00[0x68];
    short wField68;                         // 0x68
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
void sub_000000014045E530(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkill, int nLevel, int nOwnerGUID);   // 0x000000014045E530
struct D2ActiveRoomStrc;
struct D2ClientStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nType, int nId);   // 0x000000014023CB20
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
void sub_0000000140339DC0(D2UnitStrc* pUnit);   // 0x0000000140339DC0
void sub_000000014035CBC0(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014035CBC0
void sub_00000001403757F0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void sub_00000001403D4310(D2UnitStrc* pUnit, D2UnitStrc* pOwner, void* pData, int nFlag);   // 0x00000001403D4310
void sub_00000001403D7330(D2UnitStrc* pUnit);   // 0x00000001403D7330
void sub_00000001403D7400(D2UnitStrc* pUnit);   // 0x00000001403D7400
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
int sub_0000000140255080(D2UnitStrc* pUnit);   // 0x0000000140255080
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nClassId);   // 0x000000014006CAE0
int sub_0000000140284550(D2UnitStrc* pUnit);   // 0x0000000140284550
int sub_0000000140294290(D2UnitStrc* pUnit, int nFlag);   // 0x0000000140294290
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140379B10
bool sub_00000001403B2460(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId);   // 0x00000001403B2460

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline D2UnitStrc* GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (!pUnit->pDynamicPath)
        return nullptr;
    D2UnitStrc* pTarget = pUnit->pDynamicPath->pTarget;
    return pTarget != pUnit ? pTarget : nullptr;
}

__forceinline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return (D2MonsterDataStrc*)pUnit->pData;
}

__forceinline unsigned char* GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (!pData)
        return nullptr;
    return (unsigned char*)pData->p20;
}

__forceinline void FreeMinion(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (!pData)
        return;
    D2AiControlStrc* pAi = pData->pAiControl;
    if (!pAi || !pAi->pGame)
        return;
    D2UnitStrc* pOwner = sub_00000001403772D0(pAi->pGame, pAi->nOwnerType, pAi->nOwnerGUID);
    if (!pOwner || pOwner->dwUnitType != 1)
        return;
    if (pOwner == pUnit)
        sub_0000000140339DC0(pUnit);
    else
        sub_0000000140339C50(pUnit);
}

// 0x000000014045E5B0
int SKILLS_SrvDo056_Golem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;

    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!nSkillId || pSkillsTxt->wSummon < 0 || pSkillsTxt->wSummon >= GetTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        return 0;

    bool bFlag = (pSkillsTxt->nFlags26 & 0x10) != 0 && (pSkillsTxt->nFlags27 & 1) != 0;

    D2UnitStrc* pTarget = GetTargetUnit(pGame, pUnit);

    if (bFlag)
    {
        if (!pTarget || pTarget->dwUnitType != 1)
            return 0;
        if (!sub_00000001403B2460(pGame, pUnit, nSkillId))
            return 0;
        if (!sub_0000000140379B10(pGame, pUnit, pTarget, true))
            return 0;
        if (!sub_0000000140284550(pTarget))
            return 0;
        if (!sub_0000000140294290(pTarget, 1))
            return 0;
        if (!sub_000000014006CAE0(pTarget->tableIndex, pTarget->dwClassId)->wField68)
            return 0;
    }

    unsigned char nPetType = pSkillsTxt->nPetType;
    if (nPetType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        nPetType = 0;

    unsigned char nSumMode = pSkillsTxt->nSumMode;
    if (nSumMode >= 16)
        nSumMode = 1;

    D2SummonArgStrc tArg;
    tArg.dwFlags = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = pSkillsTxt->wSummon;
    tArg.n12 = 0;
    tArg.nAiState = 0;
    tArg.nMode = nSumMode;
    tArg.nX = 0;
    tArg.nY = 0;
    tArg.nPetType = nPetType;
    tArg.n2C = 0;
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkillId, nSkillLevel);

    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return 0;

    sub_000000014045E530(pGame, pUnit, pPet, nSkillId, nSkillLevel, pUnit->dwOwnerGUID);

    if (bFlag)
    {
        if (!pTarget)
        {
            // no target: fall through with default unit type/id
        }
        else if (pPet->dwUnitType == 1 && pTarget->dwUnitType == 1)
        {
            D2MonsterDataStrc* pPetData = (D2MonsterDataStrc*)pPet->pData;
            D2MonsterDataStrc* pTargetData = (D2MonsterDataStrc*)pTarget->pData;
            if (GetUMods(pPet) && GetUMods(pTarget))
            {
                if (pPetData)
                    pPetData->wFlags1A |= 1;
                if (pPet->dwUnitType == 1)
                {
                    D2MonsterDataStrc* pData = (D2MonsterDataStrc*)pPet->pData;
                    if (pData && !(pData->nFlags30 & 2))
                    {
                        D2MonsterRegionStrc* pRegion = (D2MonsterRegionStrc*)pGame->pMonsterRegions[pData ? pData->nRegion : 0];
                        if (pRegion && !(pData->wFlags1A & 8) && sub_0000000140255080(pPet) != 2)
                            ++pRegion->nCount2D4;
                    }
                }
                if (pPet->dwUnitType == 1 && pPetData)
                    pPetData->wFlags1A |= 8;
                sub_00000001403D4310(pTarget, pPet, pTargetData, 0);
                UNITS_GetRoom(pPet);
                sub_00000001403D7330(pPet);
                sub_00000001403D7400(pPet);
                pPet->dwFlagEx |= 0x800;
                if (pPet->dwUnitType == 1 && pPetData)
                    pPetData->nFlags30 |= 1;
            }
        }
        if (pTarget)
        {
            FreeMinion(pTarget);
        }
        int nType;
        int nId;
        if (!pTarget)
        {
            nType = 6;
            nId = -1;
        }
        else
        {
            nType = pTarget->dwUnitType;
            nId = pTarget->id;
        }
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        sub_000000014023CB20(pRoom, nType, nId);
        sub_00000001403757F0(pGame, pTarget);
    }

    D2ClientStrc* pClient = nullptr;
    if (pUnit->dwUnitType == 0)
        pClient = ((D2PlayerDataStrc*)pUnit->pData)->pClient;
    sub_000000014035CBC0(pClient, pPet);
    sub_00000001404367B0(pGame, pPet, nullptr, pUnit->nNode);
    return 1;
}
