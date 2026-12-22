#include "D2Assert.h"

struct D2DataTablesStrc
{
    char pad000[0x410];
    void* pAiTable;                         // 0x410
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2GameStrc;
struct D2UnitStrc;
struct Unit_14029D900;
struct Owner_140414560
{
    char pad00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nId;                                // 0x68
    int nType;                              // 0x6C
};
struct MonsterData_140414560
{
    char pad00[0x38];
    Owner_140414560* pOwner;                // 0x38
};
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char aUnk08[4];
    int mode;                               // 0x0C
    MonsterData_140414560* pMonsterData;    // 0x10
    char aUnk18[0x124 - 0x18];
    unsigned int flags;                   // 0x124
    char aUnk128[0x1BD - 0x128];
    unsigned char tableIndex;               // 0x1BD
};
int sub_00000001404130C0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001404130C0
int sub_000000014029D720(Unit_14029D900* pUnit, void* pEntry);   // 0x000000014029D720
// iblis: differs this caller tests the 32-bit result
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

struct Search_140414560
{
    Unit* pBest;                            // 0x00
    char pad08[0x10];
    int nBestDistance;                      // 0x18
    char pad1C[4];
    int nMaxDistance;                       // 0x20
    char pad24[0x10];
    int nFound;                             // 0x34
};

inline D2UnitStrc* GetSummoner_140414560(Unit* pUnit)
{
    if (pUnit->type != 1 || !pUnit->pMonsterData)
        return nullptr;
    Owner_140414560* pInfo = pUnit->pMonsterData->pOwner;
    if (!pInfo || !pInfo->pGame)
        return nullptr;
    return sub_00000001403772D0(pInfo->pGame, pInfo->nType, pInfo->nId);
}

// Area search callback: a monster in mode 12 with flag 2 that is within range, passes its AI check and was summoned
// by the searcher becomes the best match. Always goes on searching.
// 0x0000000140414560
int sub_0000000140414560(D2GameStrc* pGame, Unit* pSearcher, Unit* pUnit, Search_140414560* pSearch)
{
    int nDistance = sub_00000001404130C0(reinterpret_cast<D2UnitStrc*>(pSearcher), reinterpret_cast<D2UnitStrc*>(pUnit));
    if (nDistance <= pSearch->nMaxDistance && pUnit && pUnit->type == 1 && pUnit->mode == 12 && (pUnit->flags & 2))
    {
        D2_ASSERT((unsigned char)(pUnit->tableIndex - 1) <= 2);
        if (!sub_000000014029D720(reinterpret_cast<Unit_14029D900*>(pUnit), g_aDataTables[pUnit->tableIndex].pDataTables->pAiTable))
        {
            if (reinterpret_cast<Unit*>(GetSummoner_140414560(pUnit)) == pSearcher)
            {
                ++pSearch->nFound;
                pSearch->pBest = pUnit;
                pSearch->nBestDistance = nDistance;
            }
        }
    }
    return 0;
}
