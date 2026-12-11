struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char state;
    bool active;
    unsigned char lastState;
    unsigned char status;
    unsigned char unknown20[8];
    unsigned char flags;
    unsigned char unknown29[31];
    int playerIds[32];
    unsigned short playerCount;
};
struct Unit {
    int type;
    int classId;
    int id;
};
struct QuestEvent {
    void* unknown[3];
    Unit* player;
};
extern int questDebug; // 0x141D70684
extern const char pickupMessage[]; // 0x141733DB0
void LogQuest(Game*, const char*, int, int); // 0x14033F500
void VisitPlayer(); // 0x140437580
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0

// 0x140437E90
void ACT3Q1_Callback04_ItemPickedUp(Quest* quest, QuestEvent* event)
{
    if (!quest->active)
        return;
    if (questDebug)
        LogQuest(quest->game, pickupMessage, 13, 4);
    quest->flags = 0;
    quest->status = 2;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    QUESTS_StateDebug(quest, 4);
    int id = -1;
    if (event->player)
        id = event->player->id;
    if (quest->playerCount >= 32)
        return;
    for (int index = 0; index < quest->playerCount; ++index) {
        if (quest->playerIds[index] == id)
            return;
    }
    quest->playerIds[quest->playerCount] = id;
    ++quest->playerCount;
}
