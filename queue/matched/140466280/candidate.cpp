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
struct Game_1402EB5B0;
struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit);   // 0x00000001402EB5B0
struct AiControl {
    unsigned char reserved[68];
    int state;
};
struct AiParams {
    AiControl* control;
};
void sub_0000000140465E60(Game*, Unit*, AiParams*); // 0x140465E60
void sub_0000000140465A10(Game*, Unit*, AiParams*); // 0x140465A10

// 0x140466280
void sub_0000000140466280(Game* game, Unit* unit, AiParams* params)
{
    for (Event* event = unit ? unit->events : nullptr; event; ) {
        Event* next = event->next;
        if (event->type == 2)
            sub_00000001402EB5B0((Game_1402EB5B0*)game, (Unit_1402EB5B0*)event);
        event = next;
    }
    if (params->control->state)
        sub_0000000140465E60(game, unit, params);
    else
        sub_0000000140465A10(game, unit, params);
}
