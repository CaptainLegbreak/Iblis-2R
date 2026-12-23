// INV_AppendBlockChance (Iblis-Codex 0x00485BE0, Source/D2Client/UI/inv.cpp; InventoryTooltips.cpp in D2R 93847):
// appends a shield's chance to block, with the player's class factor and Holy Shield, to the item's description.
#include <cstring>
#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct StatList
{
    char pad000[0x1C];
    int flags;                              // 0x1C
    char pad020[0xB30 - 0x20];
    unsigned int StatFlags[8];              // 0xB30
};
struct StatRecord;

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

struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char pad008[0x88 - 0x08];
    StatList* stats;                        // 0x88
    char pad090[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct UnitRecord
{
    char pad00[0x45];
    unsigned char nBlockFactor;             // 0x45
};

struct D2ItemsTxt
{
    char pad000[0x120];
    unsigned char nBlock;                   // 0x120
};

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char _unk0x2D4[0x1500 - 0x2D4];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

struct StringView_1401EB9D0
{
    const char* data;
    unsigned long long size;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
UnitRecord* sub_0000000140078690(unsigned char nVersion, int nId);   // 0x0000000140078690
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_0000000140292180(Unit* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
int sub_0000000140294980(unsigned char nType, int nLevel, int nId);   // 0x0000000140294980
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
const char* sub_0000000140BC5DE0(const char* szText, const char* szPattern);   // 0x0000000140BC5DE0
char* sub_000000014009D100(char* text, int color);   // 0x000000014009D100
int sub_0000000140183B50(char* szBuffer, const char* szFormat, ...);   // 0x0000000140183B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex and D2MOO).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(Unit* pUnit, const int& nSkillId)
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

inline int STATES_CheckState(Unit* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < DATATBLS_GetDataTables(pUnit->nDataSet)->nStatesTxtRecordCount && pUnit->stats && pUnit->stats->flags < 0)
    {
        return (pUnit->stats->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
    }
    return 0;
}

inline int SKILLS_GetSkillLevel(Unit* pUnit, D2SkillStrc* pSkill, int bBonus)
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

inline void Copy(char* out, const char* text, unsigned long long capacity)
{
    unsigned long long length = strlen(text);
    unsigned long long size = length < capacity - 1 ? length : capacity - 1;
    memcpy(out, text, size);
    out[size] = 0;
}

// 0x0000000140214DB0
void sub_0000000140214DB0(Unit* pItem, char* szOutput, D2ItemsTxt* pItemsTxt)
{
    int nBlock = STATLIST_UnitGetStatValue(pItem, 20, 0);
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        struct { unsigned char v; } tDataSet; unsigned char& nDataSet = tDataSet.v; nDataSet = pPlayer->nDataSet;
        nBlock += sub_0000000140078690(nDataSet, pPlayer->dwClassId)->nBlockFactor;
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pPlayer, 117);
        if (pSkill && STATES_CheckState(pPlayer, 101))
        {
            const int nLevel = SKILLS_GetSkillLevel(pPlayer, pSkill, 1);
            nBlock += sub_0000000140294980(nDataSet, nLevel, 117);
        }
        if (nBlock > 75)
        {
            nBlock = 75;
        }
    }
    if (!nBlock)
    {
        return;
    }

    StringView_1401EB9D0 view{ "ItemStats1r", 11 };
    char szFormat[1024];
    Copy(szFormat, (const char*)sub_00000001404C3C50(&view), 1024);
    char* pNumber = (char*)sub_0000000140BC5DE0(szFormat, "%d");
    if (nBlock > pItemsTxt->nBlock && pNumber)
    {
        sub_000000014009D100(pNumber, 3);
    }
    char szText[1024];
    sub_0000000140183B50(szText, szFormat, nBlock);
    sub_0000000140BC5F20(szOutput, 1024, szText);
    view = { "newline", 7 };
    sub_0000000140BC5F20(szOutput, 1024, (const char*)sub_00000001404C3C50(&view));
}
