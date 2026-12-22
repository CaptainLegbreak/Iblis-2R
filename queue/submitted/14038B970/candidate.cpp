struct Room;
struct Unit { int type, classId, id; };
struct QuestData_14038B970
{
    int nQuestId;                           // 0x000
    char unk0x004[0xA0];
    int nActive;                            // 0x0A4
    char unk0x0A8[0x29];
    unsigned char bSpawned;                 // 0x0D1
    char unk0x0D2[0xE];
    int nObjectId;                          // 0x0E0
    int nX;                                 // 0x0E4
    int nY;                                 // 0x0E8
    char unk0x0EC[0x224];
    QuestData_14038B970* pNext;             // 0x310
};
struct QuestControl_14038B970 { QuestData_14038B970* pFirst; };
struct Game { char unk0x000[0x21D8]; QuestControl_14038B970* pQuestControl; };
Room* UNITS_GetRoom(Unit*);   // 0x000000014027EBF0
Room* COLLISION_GetRoomBySubTileCoordinates(Room* pRoom, int nX, int nY);   // 0x000000014029DA80
// iblis: differs this unit names the room type Room
Unit* AllocUnit(int, int, int, int, Game*, Room*, unsigned short, int, int, void*);   // 0x00000001403767C0
// iblis: differs genuine modern ten-formal allocation ABI/modeushort established by exact FliesOnCorpse371E30, actual object layout samepointer.

// Spawns quest 33's object (189) at its stored spot once; if the spot is not in a loaded room the spot moves by
// (3, 3) for the next try. Returns whether the object exists.
// 0x000000014038B970
int sub_000000014038B970(Game* pGame, Unit* pUnit)
{
    QuestData_14038B970* pQuest = nullptr;
    if (pGame->pQuestControl)
    {
        for (QuestData_14038B970* p = pGame->pQuestControl->pFirst; p; p = p->pNext)
        {
            if (p->nQuestId == 33)
            {
                pQuest = p;
                break;
            }
        }
    }
    if (!pQuest)
        return 0;
    if (pQuest->bSpawned)
        return 1;
    if (!pQuest->nActive)
        return 0;
    int nY = pQuest->nY;
    int nX = pQuest->nX;
    Room* pUnitRoom = UNITS_GetRoom(pUnit);
    Room* pRoom = COLLISION_GetRoomBySubTileCoordinates(pUnitRoom, nX, nY);
    if (!pRoom)
    {
        pQuest->nX += 3;
        pQuest->nY += 3;
        return 0;
    }
    Unit* pObject = AllocUnit(2, 189, pQuest->nX, pQuest->nY, pGame, pRoom, 1, 1, 0, nullptr);
    if (!pObject)
        return 0;
    pQuest->bSpawned = 1;
    pQuest->nObjectId = pObject->id;
    return 1;
}
