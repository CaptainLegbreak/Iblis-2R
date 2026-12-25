#include "D2Assert.h"

struct StatList;
struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    void* pMonsterData;                     // 0x010
    char unk0x018[0x70];
    StatList* stats;                        // 0x088
    char unk0x090[0x48];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char unk0x0E0[0xDD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2ItemsTxt
{
    char unk0x000[0x88];
    unsigned int dwUberCode;                // 0x088
    unsigned int dwUltraCode;               // 0x08C
    char unk0x090[0x130];
};

struct Table_140761FF0;

struct D2DataTablesStrc
{
    char unk0x0000[0x220];
    Table_140761FF0* pItemCodes;          // 0x0220
    char unk0x0228[0x1378];
    D2ItemsTxt* pItemsTxt;                  // 0x15A0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;
    void* pReserved;
};

struct D2MonsterEquipmentStrc
{
    unsigned int nItemCode;                 // 0x00
    int nBodyLoc;                              // 0x04
};

struct StatRecord;

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
typedef D2MonsterEquipmentStrc AncientEquipment[3];   // one piece for each Ancient
extern const AncientEquipment g_0000000141647320[4];   // 0x0000000141647320
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nStat, StatRecord* pRecord);   // 0x000000014020BB70
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
void sub_000000014035F8F0(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterEquipmentStrc* pItemCode, int nItemLevel, int nQuality);   // 0x000000014035F8F0

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (!pUnit)
        return tStyle;
    if (pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned char nVersion, unsigned int dwCode)
{
    D2DataTablesStrc* pTables = GetDataTables(nVersion);
    const int nIndex = sub_0000000140761FF0(pTables->pItemCodes, dwCode);
    if (nIndex < 0)
        return nullptr;
    return &pTables->pItemsTxt[nIndex];
}

__forceinline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}

inline int STATLIST_GetUnitLevel(D2UnitStrc* pUnit)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, 12);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, 12 << 16, pRecord);
}

// Gives each of the three Ancients his four pieces of equipment, in the exceptional or elite version on the higher difficulties.
// 0x00000001403E2880
void sub_00000001403E2880(D2UnitStrc* pUnit, short nBaseId)
{
    D2_ASSERT(pUnit);
    // non-original: the two references only keep the registers of the original
    struct { int v; } tIndex;
    int& nIndex = tIndex.v;
    nIndex =  pUnit->dwClassId - nBaseId;
    D2GameStrc* o_pGame;
    D2GameStrc*& pGame = o_pGame;
    pGame = SUNIT_GetGameFromUnit(pUnit);
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    const int nLevel = STATLIST_GetUnitLevel(pUnit);
    for (int i = 0; i < 4; ++i)
    {
        D2MonsterEquipmentStrc tItem = g_0000000141647320[i][nIndex];
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemRecordFromItemCode(nVersion, tItem.nItemCode);
        switch (nDifficulty)
        {
        case 1:
            tItem.nItemCode = pItemsTxtRecord->dwUberCode;
            break;
        case 2:
            tItem.nItemCode = pItemsTxtRecord->dwUltraCode;
            break;
        }
        sub_000000014035F8F0(pGame, pUnit, &tItem, nLevel, nBaseId != 745 ? 4 : 2);
    }
}
