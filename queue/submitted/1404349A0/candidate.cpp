// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Unit {
    int type;
    int classId;
    int id;
};
struct Game;
struct D2TxtRecord_000000014029C050 {
    unsigned char reserved[156];
    unsigned int dwFrameCnt1;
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
struct EventData {
    Game* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

void Event(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char, unsigned int); // 0x14029C050

// 0x1404349A0
void sub_00000001404349A0(EventData* event)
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
        UNITS_ChangeAnimMode(event->unit, 1);
        int classId = -1;
        if (event->unit)
            classId = event->unit->classId;
        D2TxtRecord_000000014029C050* record = sub_000000014029C050(event->game->objectTableIndex, classId);
        Game* game = event->game;
        Event(game, event->unit, 1, game->frame + (record->dwFrameCnt1 >> 7), nullptr, 0, 0, 0);
    } else {
        UNITS_ChangeAnimMode(event->unit, 2);
    }
}
