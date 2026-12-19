// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Unit {
    int type;
    int classId;
    int id;
};
struct Game;
struct ObjectRecord {
    unsigned char reserved[156];
    unsigned int duration;
};
struct Quest23 {
    int id;
    unsigned char reserved[108];
    int mode70;
    unsigned char tail[668];
    Quest23* next;
};
struct QuestList {
    Quest23* first;
};
struct Game {
    unsigned char reserved[262];
    unsigned char objectTableIndex;
    unsigned char padding[105];
    unsigned int frame;
    unsigned char extra[8292];
    QuestList* quests;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320

void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

ObjectRecord* sub_000000014029C050(unsigned char, int); // 0x14029C050

// 0x1404349A0
void sub_00000001404349A0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest23* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 23)
                goto found;
        }
    }
    return;
found:
    if (quest->mode70 != 2) {
        quest->mode70 = 2;
        sub_000000014027F320(event->unit, 1);
        int classId = -1;
        if (event->unit)
            classId = event->unit->classId;
        ObjectRecord* record = sub_000000014029C050(event->game->objectTableIndex, classId);
        Game* game = event->game;
        sub_0000000140336310(game, event->unit, 1, game->frame + (record->duration >> 7), nullptr, 0, 0, 0);
    } else {
        sub_000000014027F320(event->unit, 2);
    }
}
