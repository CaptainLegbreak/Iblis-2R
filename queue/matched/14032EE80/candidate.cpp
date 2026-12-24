struct Game;
struct PlayerData {
    unsigned char reserved[448];
    int pending;
    int duration;
};
struct Event {
    unsigned char type;
    unsigned char reserved[55];
    Event* next;
    unsigned char padding[8];
    void* callback;
};
struct Unit {
    int type;
    unsigned char reserved[12];
    PlayerData* player;
    unsigned char padding[304];
    Event* events;
};
struct Game_1402EB5B0;
struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit);   // 0x00000001402EB5B0

// 0x14032EE80
int sub_000000014032EE80(Game* game, Unit* unit)
{
    if (!unit || unit->type != 0 || !unit->player)
        return 0;
    PlayerData* data = unit->player;
    data->duration = data->pending = 0;
    for (Event* event = unit->events; event; ) {
        Event* next = event->next;
        if (event->type == 14 && reinterpret_cast<void*>(&sub_000000014032EE80) == event->callback)
            sub_00000001402EB5B0((Game_1402EB5B0*)game, (Unit_1402EB5B0*)event);
        event = next;
    }
    return 1;
}
