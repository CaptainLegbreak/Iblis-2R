struct Game;
struct Unit {
    int type;
    int classId;
};
struct Quest {
    int id;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char extra[86];
    unsigned char firstDialog;
    unsigned char data[17];
    unsigned char secondDialog;
    unsigned char tail[53];
    bool npcVisited;
};
struct QuestEvent {
    Game* game;
    Unit* unit;
    Unit* target;
    Unit* player;
};
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void sub_0000000140423A70(); // 0x140423A70
void VisitPlayer(); // 0x140423AF0

// 0x140423BA0
void sub_0000000140423BA0(Quest* quest, QuestEvent* event)
{
    int npc = !event->target ? -1 : event->target->classId;
    if ((short)npc == 148) {
        if (quest->firstDialog == 1) {
            quest->flags = 0;
            Unit* player = event->player;
            quest->lastState = 1;
            SUNIT_IterateUnitsOfType(quest->game, 0, player, sub_0000000140423A70);
            static_cast<volatile Quest*>(quest)->firstDialog = 0;
            SUNIT_IterateUnitsOfType(static_cast<volatile Quest*>(quest)->game, 0, nullptr, VisitPlayer);
        }
        if (quest->secondDialog == 1) {
            quest->flags = 0;
            Unit* player = event->player;
            quest->lastState = 3;
            SUNIT_IterateUnitsOfType(quest->game, 0, player, sub_0000000140423A70);
            SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
            quest->secondDialog = 0;
        }
    } else if ((short)npc == 146) {
        quest->npcVisited = true;
    }
}
