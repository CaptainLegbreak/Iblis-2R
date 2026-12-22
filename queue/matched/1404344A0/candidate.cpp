struct Unit;
struct Position {
    int x;
    int y;
};
struct Quest {
    int id;
    unsigned char unknown[76];
    Position locations[3];
    unsigned char reserved[680];
    Quest* next;
};
struct QuestControl {
    Quest* first;
};
struct Game {
    unsigned char unknown[8664];
    QuestControl* quests;
};
struct Context {
    Game* game;
    Unit* unit;
};

void UNITS_GetPosition(Unit*, Position*); // 0x14027E6D0
void ApplyPosition(Context*, Position*); // 0x140434360

// 0x1404344A0
void sub_00000001404344A0(Context* context)
{
    QuestControl* control = context->game->quests;
    Quest* quest;
    if (control) {
        for (quest = control->first; quest; quest = quest->next) {
            if (quest->id == 23)
                goto found;
        }
    }
    quest = nullptr;
found:
    UNITS_GetPosition(context->unit, &quest->locations[0]);
    quest->locations[0].x -= 12;
    quest->locations[0].y -= 52;
    ApplyPosition(context, &quest->locations[0]);
}
