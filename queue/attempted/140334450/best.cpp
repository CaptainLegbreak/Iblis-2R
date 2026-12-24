// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x4];
    int nFlags;                             // 0x14
    char unk0x18[0x20];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xB10];
    unsigned int dwStateFlags[8];           // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x8];
    int mode;                               // 0x00C
    char unk0x10[0x78];
    D2StatListExStrc* pStatListEx;          // 0x088
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStatesTxtRecordCount;                      // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2SkillsRecordStrc
{
    char unk0x00[0x24];
    unsigned char unk0x24_0 : 4;            // 0x24
    unsigned char bUnk0x24_4 : 1;
    unsigned char unk0x24_5 : 3;
};
D2SkillsRecordStrc* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
int sub_0000000140333E30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2SkillStrc* pSkill, int bArg5);   // 0x0000000140333E30
int sub_0000000140333C10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, bool bArg4);   // 0x0000000140333C10

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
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
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pUnit->tableIndex)->nStatesTxtRecordCount)
        return 0;
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return 0;
    return (pStatListEx->dwStateFlags[nState >> 5] & (1 << (nState & 31))) != 0;
}

// Whether a player in its present mode may begin another one, with the skill it would use.
// 0x0000000140334450
int PLRMODE_CanStartMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2SkillStrc* pSkill, int bArg5)
{
    if (bArg5 && nMode != 1 && nMode != 5)
        return 1;
    bool bFlag = false;
    if (pSkill)
    {
        const D2SkillsRecordStrc* pRecord = sub_0000000140067390(pGame->nItemsTxtVersion, pSkill->pSkillsTxt->nSkillId);
        if (!pRecord)
            return 1;
        bFlag = pRecord->bUnk0x24_4;
    }
    switch (pUnit->mode)
    {
    case 0:
        if (nMode != 17)
            break;
        return 0;
    case 17:
        if (!bArg5)
            return 1;
        if (STATES_CheckState(pUnit, 7))
            break;
        return 0;
    case 2:
    case 3:
    case 6:
        if (!pSkill)
            return 0;
        if (bFlag)
            break;
        return 0;
    case 1:
    case 5:
        return 0;
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
        return sub_0000000140333E30(pGame, pUnit, nMode, pSkill, bArg5);
    case 4:
    case 9:
    case 19:
        return sub_0000000140333C10(pGame, pUnit, nMode, bArg5 != 0);
    }
    return 1;
}
