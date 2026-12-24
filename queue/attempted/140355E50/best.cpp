#include "D2Assert.h"
#include <string.h>

typedef unsigned char uint8_t;

struct D2GameStrc
{
    char unk0x000[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2CharStatsRefStrc
{
    char unk0x00[0x0C];
    uint8_t nClass;                         // 0x0C
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2CharStatsRefStrc* pCharacter;         // 0xF0
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pTxt;                      // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[8];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x100 - 0x018];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1BD - 0x108];
    uint8_t nVersion;                       // 0x1BD
};

struct D2DifficultyRow
{
    int nMax;                               // 0x00
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1208];
    int* pClassSkillCount;                  // 0x1208
    char unk0x1210[0x1220 - 0x1210];
    int nHighestClassSkillCount;            // 0x1220
    int unk0x1224;
    short* pClassSkillList;                 // 0x1228
    char unk0x1230[0x1500 - 0x1230];
    int* pMaxSkillLevel;                    // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int GetClassSkillId(D2DataTablesStrc* pTables, int nClass, int nIndex)
{
    if (nIndex >= 0)
        return pTables->pClassSkillList[nClass * pTables->nHighestClassSkillCount + nIndex];
    return -1;

}

__forceinline D2SkillStrc* SKILLS_GetSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* p = pUnit->pSkills->pFirstSkill; p; p = p->pNextSkill)
        if (p->pTxt->nSkillId == nSkillId && p->nOwnerGUID == -1)
            return p;
    return nullptr;
}

__forceinline int GetMaxLevel(uint8_t nVersion)
{
    return *GetTables(nVersion)->pMaxSkillLevel;
}

__forceinline const int& GetMaxLevelRef(uint8_t nVersion)
{
    return *GetTables(nVersion)->pMaxSkillLevel;
}

__forceinline int Max(int a, int b)
{
    return a > b ? a : b;
}

__forceinline int Min(int a, int b)
{
    return a < b ? a : b;
}

__forceinline int Clamp(D2SkillStrc* pSkill, D2UnitStrc* pUnit)
{
    const int nLevel = Max(pSkill->nSkillLevel, 0);
    const uint8_t nVersion = pUnit->nVersion;
    int* pMax = GetTables(nVersion)->pMaxSkillLevel;
    if (nLevel < *pMax)
        return nLevel;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return *static_cast<int volatile*>(pMax);
}

__forceinline int LevelOf(D2UnitStrc* pUnit, int nSkillId)
{
    if (pUnit->pSkills)
        for (D2SkillStrc* p = pUnit->pSkills->pFirstSkill; p; p = p->pNextSkill)
            if (p->pTxt->nSkillId == nSkillId && p->nOwnerGUID == -1)
                return Clamp(p, pUnit);
    return 0;
}

__forceinline void Put(uint8_t*& p, const uint8_t& n)
{
    *p = n;
    ++p;
}

template <class T>
__forceinline void PutT(uint8_t*& p, T n)
{
    memcpy(p, &n, sizeof(T));
    p += sizeof(T);
}

// Writes a player's skill section into the save buffer: the "if" tag, then one level byte per skill of the player's
// class. 1 when the section does not fit before pEnd, 2 for an unknown class, 0 when written (and *ppData moved past it).
// 0x0000000140355E50
int sub_0000000140355E50(D2GameStrc* pGame, D2UnitStrc* pPlayer, uint8_t** ppData, uint8_t* pEnd)
{
    uint8_t* pData = *ppData;
    if (pData + 2 + GetTables(pGame->nItemsTxtVersion)->nHighestClassSkillCount > pEnd)
        return 1;
    *reinterpret_cast<unsigned short*>(pData) = 0x6669;
    pData += 2;
    D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0 && pPlayer->pPlayerData->pCharacter);
    const unsigned int nClass = pPlayer->pPlayerData->pCharacter->nClass;
    if (nClass >= 8)
        return 2;
    int i = 0;
    bool bMore;
    do
    {
        D2DataTablesStrc* pTables = GetTables(pGame->nItemsTxtVersion);
        bMore = i < pTables->pClassSkillCount[nClass];
        if (bMore)
        {
            int nValue = LevelOf(pPlayer, GetClassSkillId(pTables, nClass, i));
            memcpy(pData, &nValue, 1);
            ++pData;
            ++i;
        }
    } while (bMore);
    *ppData = pData;
    return 0;
}
