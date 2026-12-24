// Iblis-Codex PLRSAVE_ReadLegacySkills (1.14d 0x00532E90, Source/D2Game/PLAYER/PlrSave.cpp), made x64.
#include "D2Assert.h"

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Tables14024E600
{
    char _unk0x00[0x1208];
    int* pCounts;                   // 0x1208
    char _unk0x1210[0x10];
    int nStride;                    // 0x1220
    char _unk0x1224[4];
    short* pValues;                 // 0x1228
};

struct D2GameStrc
{
    char unk00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2ClientStrc
{
    char unk00[0xC];
    unsigned char nClassId;                 // 0x0C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk04[0xD4];
    D2GameStrc* pGame;                      // 0xD8
};

void sub_00000001402487B0(D2UnitStrc* pUnit, bool bRefresh);   // 0x00000001402487B0
void sub_0000000140311080(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x0000000140311080
void sub_0000000140318D70(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140318D70
void sub_0000000140369A60(D2UnitStrc* pUnit, int nSkillId, int nLevel, int bFlag);   // 0x0000000140369A60

// Clients.cpp, inlined by LTCG
inline unsigned char CLIENTS_GetClassId(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    return pClient->nClassId;
}

// Skills.cpp, inlined by LTCG
inline int SKILLS_GetPlayerSkillCount(unsigned char nSlot, unsigned int nClass)
{
    if (nClass <= 7)
    {
        D2_ASSERT(nSlot >= 1 && nSlot <= 3);
        Tables14024E600* pTables = (Tables14024E600*)g_aDataTables[nSlot].pDataTables;
        return pTables->pCounts[(int)nClass];
    }
    return 0;
}

// Skills.cpp (0x000000014024E600), inlined by LTCG
inline int SKILLS_GetClassSkillId(unsigned char nSlot, unsigned int nClass, int nIndex)
{
    if (nClass <= 7)
    {
        D2_ASSERT(nSlot >= 1 && nSlot <= 3);
        Tables14024E600* pTables = (Tables14024E600*)g_aDataTables[nSlot].pDataTables;
        if (nIndex >= 0 && nIndex < pTables->pCounts[(int)nClass])
            return pTables->pValues[(int)(nClass * pTables->nStride + nIndex)];
    }
    return -1;
}

// Skills.cpp, inlined by LTCG
inline void SKILLS_RefreshPassivesAndPetLimits(D2UnitStrc* pUnit)
{
    sub_00000001402487B0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
        sub_0000000140318D70(pUnit->pGame, pUnit);
}

// 0x00000001402CABF0
int PLRSAVE_ReadLegacySkills(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pUnit, unsigned char* pSection, int nUnused, int* pSkillCount)
{
    *pSkillCount = 0;

    if (*(unsigned short*)pSection != 0x6669)
        return 5;

    const unsigned char* pData = pSection + 2;
    const unsigned char nClassId = CLIENTS_GetClassId(pClient);
    for (int i = 0; i < SKILLS_GetPlayerSkillCount(pGame->nVersion, nClassId); ++i)
    {
        const int nSkillId = SKILLS_GetClassSkillId(pGame->nVersion, nClassId, i);
        if (pData[i])
            sub_0000000140369A60(pUnit, nSkillId, pData[i], 1);
    }

    sub_0000000140311080(pClient, pUnit);

    const int nCount = SKILLS_GetPlayerSkillCount(pGame->nVersion, nClassId) + 2;
    SKILLS_RefreshPassivesAndPetLimits(pUnit);
    *pSkillCount = nCount;
    return 0;
}
