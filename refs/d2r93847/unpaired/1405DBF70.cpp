// 0x00000001405DBF70  Source/D2Game/Quests/a1q4.cpp
// Based on Iblis-Codex OBJECTS_InitFunction54_CainStartPosition (Source/D2Game/QUESTS/a1q4.cpp): records Cain's start
// object and position in the quest, and spawns Cain in town when that is pending. In D2R the quest's extra data sits
// inside the quest object at +0x20 and the object is not null-checked.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x10];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x51];
    unsigned char bCainInTownSpawned;                // +0x51
    unsigned char bCainInTownSpawnPending;           // +0x52
    char _unk0x53[0x1D];
    int nCainObjectGUID;                             // +0x70
    unsigned char bCainObjectInitialized;            // +0x74
    char _unk0x75[0x17];
    D2CoordStrc pCainStartPositionCoords;            // +0x8C
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
void ACT1Q4_SpawnCainInTown(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001405DCAA0

// 0x00000001405DBF70
void OBJECTS_InitFunction54_CainStartPosition(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 4);
    if (!pQuestData)
    {
        return;
    }

    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
#line 2103 "D2Game\\src\\Quests\\a1q4.cpp"
    pQuestDataEx->nCainObjectGUID = UNITS_GetUnitId(pOp->pObject, __FILE__, __LINE__);

    pQuestDataEx->bCainObjectInitialized = 1;
    pQuestDataEx->pCainStartPositionCoords.nX = pOp->nX;
    pQuestDataEx->pCainStartPositionCoords.nY = pOp->nY;

    if (pQuestDataEx->bCainInTownSpawnPending == 1 && !pQuestDataEx->bCainInTownSpawned)
    {
        ACT1Q4_SpawnCainInTown(pOp->pGame, pOp->pRoom, pOp->nX, pOp->nY);
    }
}
