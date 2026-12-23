struct Quest;
struct QuestControl {
    Quest* first;
};
struct Game {
    unsigned char data[8664];
    QuestControl* quests;
};
struct Quest {
    int id;
    Game* volatile game;
    unsigned char reserved;
    unsigned char active;
    unsigned char state;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[155];
    volatile unsigned char pending;
    unsigned char remaining[599];
    Quest* next;
};
void VisitPlayer(); // 0x14038FA60
void UpdatePlayer(); // 0x14038FD00
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140390EC0
bool sub_0000000140390EC0(Quest* source)
{
    Game* game = source->game;
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 36)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (quest->active && !quest->stage) {
        quest->pending = 1;
        quest->lastState = 1;
        quest->stage = 2;
        quest->flags = 0;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, UpdatePlayer);
    }
    return true;
}
