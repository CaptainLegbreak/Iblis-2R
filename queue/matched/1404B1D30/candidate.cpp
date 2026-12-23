struct Game;
struct Event {
    unsigned char type;
    unsigned char reserved[55];
    Event* next;
};
struct Unit {
    unsigned char reserved[328];
    Event* events;
};
struct Game_140335020;
struct Unit_140335020;
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020
struct AiControl {
    unsigned char reserved[68];
    int state;
};
struct AiParams {
    AiControl* control;
};
void sub_00000001404B1910(Game*, Unit*, AiParams*); // 0x1404B1910
void sub_00000001404B14C0(Game*, Unit*, AiParams*); // 0x1404B14C0

// 0x1404B1D30
void sub_00000001404B1D30(Game* game, Unit* unit, AiParams* params)
{
    for (Event* event = unit ? unit->events : nullptr; event; ) {
        Event* next = event->next;
        if (event->type == 2)
            sub_0000000140335020((Game_140335020*)game, (Unit_140335020*)event);
        event = next;
    }
    if (params->control->state)
        sub_00000001404B1910(game, unit, params);
    else
        sub_00000001404B14C0(game, unit, params);
}
