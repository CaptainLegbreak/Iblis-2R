struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char state;
    bool active;
};
extern int questDebug; // 0x141D70684
extern const char pickupMessage[]; // 0x141733B78
void LogQuest(Game*, const char*, int, int); // 0x14033F500
void VisitPlayer(); // 0x140423AF0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x1404255B0
void ACT1Q4_Callback04_ItemPickedUp(Quest* quest, void* event)
{
    if (questDebug)
        LogQuest(quest->game, pickupMessage, 25, 4);
    if (quest->active)
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
}
