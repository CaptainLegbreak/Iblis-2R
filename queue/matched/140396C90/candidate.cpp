#include "D2Assert.h"

struct D2UnitStrc;

struct D2RoomDataStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
};

struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2RoomDataStrc* data;                   // 0x018
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};

struct D2DynamicPathStrc
{
    char p00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char p010[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
    char p040[0x24];
    int nFrameCountPrecise;                        // 0x064
    char p068[0xF0];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char p00000[0x106];
    unsigned char nItemsTxtVersion;         // 0x00106
    char p00107[0x69];
    int dwGameFrame;                        // 0x00170
    char p00174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x02230
    D2UnitStrc* pMonsterList[128];          // 0x02630
    D2UnitStrc* pObjectList[128];           // 0x02A30
    D2UnitStrc* pItemList[128];             // 0x02E30
    D2UnitStrc* pMissileList[128];          // 0x03230
    char p03630[0x14050];
    int aStatueIds[3];                      // 0x17680
    char p1768C[0xC];
    int aStatueStates[3];                   // 0x17698
    int nState;                             // 0x176A4
    int nAltarId;                           // 0x176A8
    char p176AC[0x6C];
    int nStartFrame;                        // 0x17718
};

struct D2ObjectsTxt
{
    char p000[0x98];
    unsigned int dwFrameCnt[8];             // 0x098
    char p0B8[0xB0];
};

struct D2DataTablesStrc
{
    char p0000[0x1528];
    D2ObjectsTxt* pObjectsTxt;              // 0x1528
    unsigned long long nObjectsTxtRecordCount;   // 0x1530
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
};

int UNITS_ChangeAnimMode(void* pUnit, int nMode);   // 0x0000000140238380
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pfCallback, int nArg5, int nArg6, int nArg7);   // 0x00000001402EC000
void sub_0000000140396B10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nIndex, int nArg4);   // 0x0000000140396B10

static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps values in registers across the call: the link knew the callee leaves it alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetUnitMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->pRoom : nullptr;
    }
}

inline void DUNGEON_ToggleRoomFlag(D2ActiveRoomStrc* pRoom, int bReset)
{
    if (!pRoom)
        return;
    if (bReset)
        pRoom->data->dwFlags &= ~0x400000;
    else
        pRoom->data->dwFlags |= 0x400000;
}

inline int UNITS_GetFrameCount(D2UnitStrc* pUnit)
{
    return pUnit->nFrameCountPrecise >> 8;
}

inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nVersion, unsigned int nObjectId)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    D2_ASSERT(nObjectId < pTables->nObjectsTxtRecordCount);
    return &pTables->pObjectsTxt[static_cast<unsigned int>(nObjectId)];
}

// Operates the altar: raises the three statues around it, sets their timers and those of the altar itself.
// 0x0000000140396C90
int sub_0000000140396C90(D2ObjOperateFnStrc* pOp, int nOperate)
{
    D2GameStrc* pGame = pOp->pGame;
    pGame->nAltarId = UNITS_GetUnitId(pOp->hObject);
    if (!pGame->nStartFrame)
        pGame->nStartFrame = pGame->dwGameFrame;
    D2UnitStrc* aStatues[3];
    for (int i = 0; i < 3; ++i)
    {
        aStatues[i] = SUNIT_GetServerUnit(pGame, 2, pGame->aStatueIds[i]);
        if (!aStatues[i])
            return 0;
        D2UnitStrc* pStatue = aStatues[i];
        DUNGEON_ToggleRoomFlag(UNITS_GetRoom(pStatue), 0);
        UNITS_ChangeAnimMode(pStatue, 3);
        const int nFrames = UNITS_GetFrameCount(pStatue);
        EVENT_ScheduleTimer(pGame, pStatue, 7, pGame->dwGameFrame + nFrames, nullptr, 0, 0, 0);
        pGame->aStatueStates[i] = 3;
        EVENT_ScheduleTimer(pGame, pStatue, 14, pGame->dwGameFrame + nFrames, sub_0000000140396B10, i, 0, 0);
    }
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const int nClassId = UNITS_GetClassId(pOp->hObject);
    const unsigned char nVersion = pOp->pGame->nItemsTxtVersion;
    D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nVersion, nClassId);
    EVENT_ScheduleTimer(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + 1, nullptr, 0, 0, 0);
    pGame->nState = 2;
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
