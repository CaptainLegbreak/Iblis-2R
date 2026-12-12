struct QuestObjects {
    unsigned char reserved[132];
    int mode;
    unsigned char padding[37];
    bool activated;
};
struct Quest {
    int id;
    unsigned char reserved[28];
    QuestObjects objects;
    unsigned char tail[576];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
void sub_0000000140389480(Quest*, QuestObjects*); // 0x140389480

// 0x14038BB80
void sub_000000014038BB80(Game* game)
{
    QuestList* list = game->quests;
    if (list) {
        for (Quest* quest = list->first; quest; quest = quest->next) {
            if (quest->id == 33) {
                QuestObjects* objects = &quest->objects;
                objects->activated = true;
                objects->mode = 2;
                sub_0000000140389480(quest, objects);
                return;
            }
        }
    }
}
