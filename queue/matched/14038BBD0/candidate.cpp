struct Unit {
    int type;
    int classId;
    int id;
};
struct Game;
struct Quest {
    int id;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char reserved2;
    unsigned char lastState;
    unsigned char pad[8];
    unsigned char flags;
    unsigned char data[255];
    int unitId;
    unsigned char tail[496];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    Game* game;
    Unit* unit;
};
void VisitPlayer(); // 0x140388FE0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14038BBD0
void sub_000000014038BBD0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 33)
                goto found;
        }
    }
    return;
found:
    quest->unitId = !event->unit ? -1 : event->unit->id;
    if (quest->active && quest->lastState < 2) {
        quest->flags = 0;
        quest->lastState = 2;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
}
