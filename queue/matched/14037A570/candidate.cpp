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
struct Game_140335020;
struct Unit_140335020;
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020

// 0x14037A570
int sub_000000014037A570(Game* game, Unit* unit)
{
    if (!unit || unit->type != 0 || !unit->player)
        return 0;
    PlayerData* data = unit->player;
    data->duration = data->pending = 0;
    for (Event* event = unit->events; event; ) {
        Event* next = event->next;
        if (event->type == 14 && reinterpret_cast<void*>(&sub_000000014037A570) == event->callback)
            sub_0000000140335020((Game_140335020*)game, (Unit_140335020*)event);
        event = next;
    }
    return 1;
}
