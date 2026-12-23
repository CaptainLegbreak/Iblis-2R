// MONSTERSPAWN_EquipAncientBarbarians: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterSpawn.cpp). D2R
// passes the first class id of the set (the ancients, and the second set at 0x2E9), reads the difficulty from the
// unit's game settings (0x140377340) and inlines the item record lookup by code.
#include "D2Assert.h"

struct D2GameStrc;
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x88 - 0x08];
    StatList* stats;                        // 0x88
    char unk0x90[0xD8 - 0x90];
    D2GameStrc* pGame;                      // 0xD8
    char unk0xE0[0x1BD - 0xE0];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct D2MonsterEquipmentStrc
{
    int nItemCode;                          // 0x00
    char nBodyLoc;                          // 0x04
    char bOwnerItem;                        // 0x05
};

struct D2ItemsTxt
{
    char unk0x00[0x88];
    int dwUberCode;                         // 0x88
    int dwUltraCode;                        // 0x8C
    char unk0x90[0x1C0 - 0x90];
};

struct Table_1407D2F30;
struct D2DataTablesStrc
{
    char unk0x00[0x258];
    Table_1407D2F30* pItemCodes;            // 0x258
    char unk0x260[0x15C0 - 0x260];
    D2ItemsTxt* pItemsTxt;                  // 0x15C0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern const D2MonsterEquipmentStrc gtAncientEquipment[];   // 0x0000000141733D00
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
void sub_00000001403AB600(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterEquipmentStrc* pItemCode, int nItemLevel, int nQuality);   // 0x00000001403AB600

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.

// 0x0000000140377340
static __declspec(noinline) Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnitArg)
{
    Defaults_140377340* pDefaults = (Defaults_140377340*)pGame;
    Unit_140377340* pUnit = (Unit_140377340*)pUnitArg;
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}

inline D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode, int* pItemId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_00000001407D2F30(pDataTables->pItemCodes, dwCode);
    *pItemId = nItemId;
    if (nItemId < 0)
        return nullptr;
    return &pDataTables->pItemsTxt[nItemId];
}

// 0x000000014042E700
void MONSTERSPAWN_EquipAncientBarbarians(D2UnitStrc* pUnit, short nFirstClassId)
{
    D2_ASSERT(pUnit);
    D2GameStrc* pGame = pUnit->pGame;
    const int nIndex = pUnit->dwClassId - nFirstClassId;
    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
    const D2MonsterEquipmentStrc* pItemInfo = &gtAncientEquipment[nIndex];
    int nItemId;
    int nCount = 4;
    do
    {
        D2MonsterEquipmentStrc itemInfo = *pItemInfo;
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemRecordFromItemCode(nVersion, itemInfo.nItemCode, &nItemId);
        switch (tStyle.nFirst)
        {
        case 1:
            itemInfo.nItemCode = pItemsTxtRecord->dwUberCode;
            break;
        case 2:
            itemInfo.nItemCode = pItemsTxtRecord->dwUltraCode;
            break;
        }
        sub_00000001403AB600(pGame, pUnit, &itemInfo, nLevel, nFirstClassId != 0x2E9 ? 4 : 2);
        pItemInfo += 3;
        --nCount;
    }
    while (nCount);
}
