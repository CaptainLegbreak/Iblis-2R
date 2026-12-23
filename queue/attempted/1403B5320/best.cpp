#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x1208];
    int* pClassSkillCount;                  // 0x1208
    char p1210[0x10];
    int nHighestClassSkillCount;            // 0x1220
    char p1224[0x4];
    short* pClassSkillList;                 // 0x1228
    char p1230[0x2D0];
    int* pMaxSkillLevel;                    // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x000
    D2SkillStrc* pNextSkill;                // 0x008
    char p010[0x28];
    int nSkillLevel;                        // 0x038
    char p03C[0x8];
    int nOwnerGUID;                         // 0x044
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x000
};

void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_00000001403B5790(D2UnitStrc* pUnit, int nSkillId, int nLevel, int bFlag);   // 0x00000001403B5790
void sub_000000014035C020(D2ClientStrc* pClient, D2UnitStrc* pUnit, unsigned short nSkillId, unsigned char nSkillLevel, int nBonus);   // 0x000000014035C020
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0
void sub_000000014031DD40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014031DD40
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline int GetClassSkillCount(unsigned char nVersion, int nClass)
{
    if (static_cast<unsigned int>(nClass) > 7)
        return 0;
    return GetTables(nVersion)->pClassSkillCount[nClass];
}

inline int GetClassSkillId(unsigned char nVersion, int nClass, int nIndex)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nIndex < pTables->pClassSkillCount[nClass])
        return pTables->pClassSkillList[nClass * pTables->nHighestClassSkillCount + nIndex];
    return -1;
}

inline D2SkillStrc* GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

inline int GetBaseLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    int nLevel = pSkill->nSkillLevel;
    if (nLevel < 0)
        nLevel = 0;
    if (nLevel >= *GetTables(pUnit->tableIndex)->pMaxSkillLevel)
        nLevel = *GetTables(pUnit->tableIndex)->pMaxSkillLevel;
    return nLevel;
}

inline void RequestUpdate(D2UnitStrc* pUnit)
{
    sub_00000001402AA2B0(pUnit);
    pUnit->secondaryFlags |= 1;
    if (pUnit->dwUnitType == 0)
        pUnit->secondaryFlags |= 2;
}

// SKILLS_ResetSkillsAndRefundPoints (1.14d 0x00570360, body from Iblis-Codex): takes the player's class skills away and gives the points back.
// 0x00000001403B5320
void sub_00000001403B5320(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    const int nClass = pUnit->dwClassId;
    const int nSkillCount = GetClassSkillCount(pGame->nItemsTxtVersion, nClass);
    int nSkillPoints = 0;
    for (int i = 0; i < nSkillCount; ++i)
    {
        const int nSkillId = GetClassSkillId(pGame->nItemsTxtVersion, nClass, i);
        D2SkillStrc* pSkill = GetSkillById(pUnit, nSkillId, -1);
        if (pSkill)
        {
            nSkillPoints += GetBaseLevel(pUnit, pSkill);
            sub_00000001403B5790(pUnit, nSkillId, 0, 1);
            sub_000000014035C020(GetClient(pUnit), pUnit, nSkillId, 0, 1);
        }
    }
    sub_00000001402544F0(pUnit, 5, nSkillPoints);
    // the first argument is never read and the link removed it, so its value here is not known
    sub_000000014031DD40(nullptr, pUnit);
    sub_000000014031BC80(pGame, pUnit, 0);
    RequestUpdate(pUnit);
}
