#include "D2Assert.h"

struct D2DataTablesStrc
{
    char pad000[0x3D8];
    void* pAiTable;                         // 0x410
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2GameStrc;
struct D2UnitStrc;
struct Unit_140255BE0;
struct Owner_1403BC0E0
{
    char pad00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nId;                                // 0x68
    int nType;                              // 0x6C
};
struct MonsterData_1403BC0E0
{
    char pad00[0x30];
    Owner_1403BC0E0* pOwner;                // 0x38
};
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char aUnk08[4];
    int mode;                               // 0x0C
    MonsterData_1403BC0E0* pMonsterData;    // 0x10
    char aUnk18[0x124 - 0x18];
    unsigned int flags;                   // 0x124
    char aUnk128[0x1BD - 0x128];
    unsigned char tableIndex;               // 0x1BD
};
int sub_00000001403BACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001403BACE0
int sub_0000000140255A00(Unit_140255BE0* pUnit, void* pEntry);   // 0x0000000140255A00
// iblis: differs this caller tests the 32-bit result
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80

struct Search_1403BC0E0
{
    Unit* pBest;                            // 0x00
    char pad08[0x10];
    int nBestDistance;                      // 0x18
    char pad1C[4];
    int nMaxDistance;                       // 0x20
    char pad24[0x10];
    int nFound;                             // 0x34
};

inline D2UnitStrc* GetSummoner_1403BC0E0(Unit* pUnit)
{
    if (pUnit->type != 1 || !pUnit->pMonsterData)
        return nullptr;
    Owner_1403BC0E0* pInfo = pUnit->pMonsterData->pOwner;
    if (!pInfo || !pInfo->pGame)
        return nullptr;
    return sub_000000014032BC80(pInfo->pGame, pInfo->nType, pInfo->nId);
}

// Area search callback: a monster in mode 12 with flag 2 that is within range, passes its AI check and was summoned
// by the searcher becomes the best match. Always goes on searching.
// 0x00000001403BC0E0
int sub_00000001403BC0E0(D2GameStrc* pGame, Unit* pSearcher, Unit* pUnit, Search_1403BC0E0* pSearch)
{
    int nDistance = sub_00000001403BACE0(reinterpret_cast<D2UnitStrc*>(pSearcher), reinterpret_cast<D2UnitStrc*>(pUnit));
    if (nDistance <= pSearch->nMaxDistance && pUnit && pUnit->type == 1 && pUnit->mode == 12 && (pUnit->flags & 2))
    {
        D2_ASSERT((unsigned char)(pUnit->tableIndex - 1) <= 2);
        if (!sub_0000000140255A00(reinterpret_cast<Unit_140255BE0*>(pUnit), g_aDataTables[pUnit->tableIndex].pDataTables->pAiTable))
        {
            if (reinterpret_cast<Unit*>(GetSummoner_1403BC0E0(pUnit)) == pSearcher)
            {
                ++pSearch->nFound;
                pSearch->pBest = pUnit;
                pSearch->nBestDistance = nDistance;
            }
        }
    }
    return 0;
}
