struct D2UnitStrc {
    int type;
    int classId;
    int id;
    int mode;
};
struct Level {
    unsigned char reserved[504];
    int id;
};
struct Room {
    unsigned char reserved[144];
    Level* level;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[24];
    Room* data;
};
struct QuestObjects {
    bool blocked;
    unsigned char reserved[11];
    int counter;
    bool started;
    bool finished;
};
struct Quest {
    int id;
    unsigned char reserved[28];
    QuestObjects objects;
    unsigned char tail[732];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
void sub_0000000140341F90(Game*, Quest*, QuestObjects*); // 0x140341F90

// 0x140343C20
void sub_0000000140343C20(Game* game, D2UnitStrc* player)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(player);
    if (!room || room->data->level->id != 120)
        return;
    QuestList* list = game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 35)
                goto found;
        }
    }
    quest = nullptr;
found:
    QuestObjects* objects = &quest->objects;
    if (!quest->objects.blocked) {
        ++quest->objects.counter;
        quest->objects.started = false;
        quest->objects.finished = false;
        sub_0000000140341F90(game, quest, objects);
    }
}
