// 0x000000014054A480  Source/D2Game/Quests/a5q3.cpp
// Adapted from Iblis-Codex ACT5Q3_SpawnDrehyaInTown and ACT5Q3_SeqCallback (1.14d, Source/D2Game/Quests/a5q3.cpp)
// and D2MOO (MIT): once Anya's town object exists, spawns her monster on it, hands over the preset map AI and
// opens her portal next to her.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2QuestDataStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MapAIStrc
{
    int nPathNodes;                                  // +0x00
    void* pPosition;                                 // +0x08
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

struct D2Act5Quest3Strc
{
    char _unk0x00[0x91];
    unsigned char bDrehyaMonsterInTownSpawned;       // +0x91
    char _unk0x92[0x2];
    int nDrehyaMonsterInTownGUID;                    // +0x94
    char _unk0x98[0x1A];
    unsigned char bDrehyaPortalInTownSpawned;        // +0xB2
    char _unk0xB3[0x1];
    int nDrehyaPortalInTownGUID;                     // +0xB4
    char _unk0xB8[0x29];
    unsigned char bDrehyaInTownInitialized;          // +0xE1
    char _unk0xE2[0x2];
    int nDrehyaObjectInTownGUID;                     // +0xE4
    char _unk0xE8[0x20];
    D2MapAIStrc* pDrehyaMapAI;                       // +0x108
    char _unk0x110[0x8];
    unsigned char bDrehyaMapAIChanged;               // +0x118
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void DRLGPRESET_ChangeMapAI(D2MapAIStrc** ppPresetMapAI, D2MapAIStrc** ppMapAI);   // 0x00000001403DBB40
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs this caller tests the returned unit and passes the room sixth (1.14d SUNIT_AllocUnitData)
D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc* pUnit);   // 0x00000001404A5AF0
D2UnitStrc* sub_0000000140518A60(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuestFlags, short nMonsterId);   // 0x0000000140518A60
void sub_000000014054AB60(D2QuestDataStrc* pQuestData);   // 0x000000014054AB60

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014054A480
void ACT5Q3_SpawnDrehyaInTown(D2QuestDataStrc* pQuestData, D2Act5Quest3Strc* pQuestDataEx)
{
    if (pQuestDataEx->bDrehyaInTownInitialized != 1)
    {
        return;
    }

    D2UnitStrc* pDrehyaInTown = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nDrehyaObjectInTownGUID);
    if (!pDrehyaInTown)
    {
        return;
    }

    D2ActiveRoomStrc* pTownRoom = UNITS_GetRoom(pDrehyaInTown);
    const int nX = UNITS_GetClientX(pDrehyaInTown);
    const int nY = UNITS_GetClientY(pDrehyaInTown);
    if (pQuestDataEx->bDrehyaMonsterInTownSpawned)
    {
        return;
    }

    D2UnitStrc* pDrehya = sub_0000000140518A60(pQuestData->pGame, nX, nY, pTownRoom, 1, 512);
    if (!pDrehya)
    {
        return;
    }

    pQuestDataEx->nDrehyaMonsterInTownGUID = UNITS_GetUnitId(pDrehya, "D2Game\\src\\Quests\\a5q3.cpp", 286);
    pQuestDataEx->bDrehyaMonsterInTownSpawned = 1;
    D2MapAIStrc** ppMapAI = AIGENERAL_GetMapAiFromUnit(pDrehya);
    if (pQuestDataEx->pDrehyaMapAI && pQuestDataEx->pDrehyaMapAI->pPosition && !pQuestDataEx->bDrehyaMapAIChanged)
    {
        pQuestDataEx->bDrehyaMapAIChanged = 1;
        DRLGPRESET_ChangeMapAI(&pQuestDataEx->pDrehyaMapAI, ppMapAI);
    }

    D2CoordStrc tCoord;
    UNITS_GetCoords(pDrehya, &tCoord);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pDrehya), tCoord.nX, tCoord.nY);
    if (pRoom)
    {
        D2UnitStrc* pDrehyaPortal = sub_0000000140490410(2, 189, tCoord.nX, tCoord.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
        if (pDrehyaPortal)
        {
            pQuestDataEx->bDrehyaPortalInTownSpawned = 1;
            pQuestDataEx->nDrehyaPortalInTownGUID = UNITS_GetUnitId(pDrehyaPortal, "D2Game\\src\\Quests\\a5q3.cpp", 307);
        }
    }

    sub_000000014054AB60(pQuestData);
}
