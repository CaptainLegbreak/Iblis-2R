// Iblis-Codex's OBJMODE_DropFromChestTCWithQuality (1.14d 0x00585B90, Source/D2Game/OBJECTS/ObjMode.cpp), D2R form.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2TCExShortStrc;

struct D2GameStrc
{
    char unk0x000[0x104];
    unsigned char nDifficulty;          // 0x104
    char unk0x105;
    unsigned char nVersion;             // 0x106
};

struct D2ObjectTxt;

struct D2ObjectDataStrc
{
    D2ObjectTxt* pObjectTxt;            // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                     // 0x00
    char unk0x04[0x0C];
    D2ObjectDataStrc* pObjectData;      // 0x10
    char unk0x18[0xC0];
    D2GameStrc* pGame;                  // 0xD8
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                  // 0x00
    D2UnitStrc* hObject;                // 0x08
    D2UnitStrc* hPlayer;                // 0x10
};

struct D2LevelsTxt;
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                       // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;            // 0x90
};

struct D2ActiveRoomStrcView
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;          // 0x18
};

struct D2ChestActLevelsStrc
{
    char unk0x00[0x0C];
    int nMinLevelId;                    // 0x0C
    int nMaxLevelId;                    // 0x10
    char unk0x14[0x8C - 0x14];
};

struct D2ChestTCStrc
{
    D2TCExShortStrc** ppRecords;        // 0x00
    char unk0x08[0x88];
};

struct D2DataTables
{
    char unk0x000[0x100];
    D2ChestActLevelsStrc* pChestActLevels;  // 0x100
    int nChestActLevels;                // 0x108
    char unk0x10C[0xDE0 - 0x10C];
    D2ChestTCStrc aChestTC[3];          // 0xDE0
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record14029FB60 { char pad[0x20]; short normal[3]; short alternate[3]; };
Record14029FB60* sub_000000014029FB60(unsigned char, int); // 0x000000014029FB60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
struct Game;
int sub_0000000140334B10(Game* game, int id, unsigned char index, int alternate);   // 0x0000000140334B10
// iblis: differs its definition is void, but it ends in a tail call whose value this caller reads as the area's monster level
void sub_000000014032F650(D2GameStrc* pGame, D2UnitStrc* hObject, D2UnitStrc* hPlayer, D2TCExShortStrc* pTCExRecord, int nItemQuality, int nTCIndex, int a7, D2UnitStrc** ppItems, int* pnItems, int nMaxItems);   // 0x000000014032F650

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int DATATBLS_GetMonsterLevelInArea(unsigned char nVersion, int nLevelId, unsigned char nDifficulty, int bAlternate)
{
    if (nDifficulty >= 3)
        return 1;
    Record14029FB60* pRecord = sub_000000014029FB60(nVersion, nLevelId);
    if (!pRecord)
        return 1;
    if (bAlternate)
        return pRecord->alternate[nDifficulty];
    return pRecord->normal[nDifficulty];
}

template<typename T> inline T Max(T a, T b) { return a > b ? a : b; }
template<typename T> inline T Min(T a, T b) { return a < b ? a : b; }

inline D2TCExShortStrc* DATATBLS_GetChestTreasureClass(unsigned char nVersion, unsigned int nDifficulty, int nAct, unsigned int nTCIndex)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
    const unsigned int nDiff = Min(Max(nDifficulty, 0u), 2u);
    const int nActIndex = Min((int)Max((unsigned int)nAct, 0u), pTables->nChestActLevels - 1);
    const unsigned int nIndex = Min(Max(nTCIndex, 0u), 2u);
    return pTables->aChestTC[nDiff].ppRecords[3 * nActIndex + nIndex];
}

// 0x00000001403EECE0
D2UnitStrc* OBJMODE_DropFromChestTCWithQuality(D2ObjOperateFnStrc* pOp, int nItemQuality)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(pOp->pGame->nVersion);
    D2_ASSERT(pOp->hObject);

    D2GameStrc* ptGame = pOp->hObject->pGame;

    D2_ASSERT(ptGame);
    D2_ASSERT(pOp->hObject->dwUnitType == 2 && pOp->hObject->pObjectData->pObjectTxt);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
    if (!pRoom)
        return 0;

    const int nLevelId = ((D2ActiveRoomStrcView*)pRoom)->pDrlgRoom->pLevel->nLevelId;
    const unsigned char nAct = DATATBLS_GetActFromLevel(pOp->pGame->nVersion, nLevelId);

    const int nCurrentMonsterLevel = sub_0000000140334B10((Game*)ptGame, nLevelId, ptGame->nDifficulty, ptGame->nVersion != 1);
    const int nMinMonsterLevel = DATATBLS_GetMonsterLevelInArea(pOp->pGame->nVersion, pTables->pChestActLevels[nAct].nMinLevelId, ptGame->nDifficulty, ptGame->nVersion != 1);
    const int nMaxMonsterLevel = DATATBLS_GetMonsterLevelInArea(pOp->pGame->nVersion, pTables->pChestActLevels[nAct].nMaxLevelId, ptGame->nDifficulty, ptGame->nVersion != 1);

    int nMonsterLevelDiff = nMaxMonsterLevel - nMinMonsterLevel;
    if (nMonsterLevelDiff < 0)
        nMonsterLevelDiff = -nMonsterLevelDiff;

    const int nOffset = (nMonsterLevelDiff + 1) / 3;
    int nTCIndex;
    if (nCurrentMonsterLevel < nOffset + nMinMonsterLevel)
        nTCIndex = 0;
    else
        nTCIndex = (nCurrentMonsterLevel >= nMinMonsterLevel + 2 * nOffset) + 1;

    D2TCExShortStrc* pTCExRecord = DATATBLS_GetChestTreasureClass(pOp->pGame->nVersion, ptGame->nDifficulty, nAct, nTCIndex);
    if (!pTCExRecord)
        return 0;

    int nItemDropCount = 0;
    D2UnitStrc* ppDroppableItems[6] = {};
    sub_000000014032F650(ptGame, pOp->hObject, pOp->hPlayer, pTCExRecord, nItemQuality, nTCIndex, 0, ppDroppableItems, &nItemDropCount, 6);
    return ppDroppableItems[0];
}
