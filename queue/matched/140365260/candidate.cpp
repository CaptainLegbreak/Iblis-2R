#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x0000[0x12F8];
    void* pRecords_12F8;                    // 0x12F8
    unsigned long long nRecords_12F8;       // 0x1300
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_140362190
{
    char aData[0x20];
};

struct List_140365260
{
    Record_140362190* pEntries;              // 0x00
};

struct PlayerData_140365260
{
    char unk0x00[0x98];
    List_140365260* pList;                  // 0x98
};

struct Unit
{
    int type;                         // 0x00
    char unk0x04[0x0C];
    PlayerData_140365260* pPlayerData;      // 0x10
};

struct Game
{
    char unk0x000[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

void sub_00000001403650A0(Game* pGame, Unit* pUnit, void* pArg3, void* pArg4, Record_140362190* pEntry);   // 0x00000001403650A0

inline int GetCount_140365260(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (int)g_aDataTables[nVersion].pDataTables->nRecords_12F8;
}

inline Record_140362190* GetRecord_140362190(List_140365260* pList, uint8_t nVersion, int nIndex)
{
    if (nIndex >= 0)
    {
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (nIndex < (int)g_aDataTables[nVersion].pDataTables->nRecords_12F8)
            return &pList->pEntries[nIndex];
    }
    return nullptr;
}

// 0x0000000140365260
void sub_0000000140365260(Game* pGame, Unit* pUnit, void* pArg3, void* pArg4)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type == 0);
    List_140365260* pList = pUnit->pPlayerData->pList;
    if (!pList)
        return;
    for (int i = 1; i < GetCount_140365260(pGame->nItemsTxtVersion); ++i)
    {
        if (Record_140362190* pEntry = GetRecord_140362190(pList, pGame->nItemsTxtVersion, i))
            sub_00000001403650A0(pGame, pUnit, pArg3, pArg4, pEntry);
    }
}
