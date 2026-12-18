// 0x00000001405EBAE0  Source/D2Game/Quests/a3q6.cpp
// Based on Iblis-Codex OBJECTS_InitFunction44_HellGatePortal (Source/D2Game/QUESTS/a3q6.cpp): the Hellgate portal is open
// in the Outer Steppes; elsewhere it records itself in Mephisto's quest and takes the mode the quest holds for it.
// In D2R the quest's extra data sits inside the quest object at +0x20 and the object is not null-checked.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
};

struct D2Act3Quest6Strc
{
    char _unk0x00[0x1];
    unsigned char bHellGatePortalInitialized;        // +0x01
    char _unk0x02[0x2];
    int nHellGatePortalGUID;                         // +0x04
    char _unk0x08[0x4];
    int nHellGatePortalObjectMode;                   // +0x0C
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act3Quest6Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// 0x00000001405EBAE0
void OBJECTS_InitFunction44_HellGatePortal(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 20);
    if (DUNGEON_GetLevelIdFromRoom(pOp->pRoom) == 104)
    {
        UNITS_ChangeAnimMode(pOp->pObject, 2);
        return;
    }

    if (!pQuestData)
    {
        return;
    }

    D2Act3Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bHellGatePortalInitialized = 1;
#line 704 "D2Game\\src\\Quests\\a3q6.cpp"
    pQuestDataEx->nHellGatePortalGUID = UNITS_GetUnitId(pOp->pObject, __FILE__, __LINE__);
    UNITS_ChangeAnimMode(pOp->pObject, pQuestDataEx->nHellGatePortalObjectMode);
}
