struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char padding[95];
    bool placementBlocked;
    unsigned char placementStage;
    unsigned char extra[29];
    int objectGuid90;
    bool placed;
    unsigned char data[23];
    int objectX;
    int objectY;
    unsigned char tail[604];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct ObjectPlacement {
    Game* game;
    Unit* unit;
    Unit* player;
    unsigned char reserved[16];
    int x;
    int y;
};
void sub_0000000140424750(Game*, Unit*, int, int); // 0x140424750

// 0x140427860
void sub_0000000140427860(ObjectPlacement* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 4)
                goto found;
        }
    }
    return;
found:
    quest->objectGuid90 = !event->unit ? -1 : event->unit->id;
    quest->placed = true;
    quest->objectX = event->x;
    quest->objectY = event->y;
    if (quest->placementStage == 1 && !quest->placementBlocked)
        sub_0000000140424750(event->game, event->player, event->x, event->y);
}
