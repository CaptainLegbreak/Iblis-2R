// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Unit {
    int type;
    int classId;
    int id;
};
struct Game;
struct Quest24 {
    int id;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char unused;
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char extra[3];
    unsigned short objectMode;
    unsigned char tail[750];
    Quest24* next;
};
struct QuestList {
    Quest24* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    Game* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void sub_0000000140434D50(); // 0x140434D50
// iblis: differs matched before the verified tree settled this declaration

// 0x140434DD0
void sub_0000000140434DD0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest24* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 24)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (!quest || !quest->active) {
        UNITS_ChangeAnimMode(event->unit, 3);
        return;
    }
    UNITS_ChangeAnimMode(event->unit, quest->objectMode);
    if (quest->lastState != 13 && quest->lastState != 2 && quest->lastState != 3) {
        quest->flags = 0;
        quest->lastState = 2;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, sub_0000000140434D50);
    }
}
