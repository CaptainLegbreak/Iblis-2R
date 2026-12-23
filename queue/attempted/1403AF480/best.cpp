#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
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
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0x8];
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
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SkillsTxt
{
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x18];
    unsigned char nParam2;                  // 0x28
    char p29[0xF];
    int nSkillLevel;                        // 0x38
    char p3C[0x8];
    int nOwnerGUID;                         // 0x44
    char p48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct StatRecord;
struct StatList;

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x00000001402945D0
bool sub_000000014031D6B0(D2GameStrc* pGame, D2UnitStrc* pItem, int nStat, int nMax);   // 0x000000014031D6B0
int sub_00000001402726B0(D2UnitStrc* pItem);   // 0x00000001402726B0
void sub_000000014032EC20(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014032EC20
void sub_0000000140383C10(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140383C10
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
int sub_0000000140256330(D2UnitStrc* pUnit);   // 0x0000000140256330
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline unsigned int RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return pSeed->nLowSeed;
}

inline D2SeedStrc* GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline void SetItemStat(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nStat, int nValue)
{
    D2ClientStrc* pClient = GetClient(pUnit);
    sub_0000000140254410(pItem, nStat, nValue, 0);
    if (pClient)
        sub_000000014035D530(pClient, pItem, pUnit->id, nStat, nValue, 0);
}

// SKILLS_ConsumeItemQuantity (1.14d 0x0056C310, body from Iblis-Codex): takes one from the item's quantity and repairs its durability; D2R adds the
// chances of the masteries and the item to use none, and to fill it up again.
// 0x00000001403AF480
int sub_00000001403AF480(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, bool bMayRefill)
{
    if (!pItem)
        return 0;
    const int nRefill = SKILLS_GetWeaponMasteryBonus(pUnit, pItem, nullptr, 5);
    int nChance = GetStat(pItem, 205, 0);
    nChance += SKILLS_GetWeaponMasteryBonus(pUnit, pItem, nullptr, 4);
    int bNoQuantity = 0;
    bool bKeep = false;
    const bool bRefill = nRefill && bMayRefill;
    if (nChance)
        bKeep = (int)(RollRandomNumber(GetSeed(pUnit)) % 100) < nChance;
    int nQuantity = GetStat(pItem, 70, 0);
    if (!bKeep && !bRefill)
    {
        --nQuantity;
        if (nQuantity < 0)
        {
            bNoQuantity = 1;
            nQuantity = 0;
        }
        sub_0000000140254410(pItem, 70, nQuantity, 0);
        // the third argument is never read and the link removed it, so its value here is not known
        sub_000000014035D530(GetClient(pUnit), pItem, pUnit->id, 70, nQuantity, 0);
        const int nMaxDurability = sub_0000000140256330(pItem);
        if (GetStat(pItem, 72, 0) != nMaxDurability)
            SetItemStat(pUnit, pItem, 72, nMaxDurability);
        sub_0000000140383C10(pGame, pUnit);
    }
    else if (bRefill)
        sub_000000014031D6B0(pGame, pItem, 70, sub_00000001402726B0(pItem));
    sub_000000014032EC20(pGame, pItem);
    if (bNoQuantity)
        return 0;
    return nQuantity + 1;
}
