struct D2GameStrc;
struct CommandData {
    int type, x, y;
    int parameters[3];
};
struct AiCommand {
    AiCommand* next;
    AiCommand* previous;
    CommandData data;
};
struct AiControl {
    unsigned char reserved[0x50];
    AiCommand* command;
};
struct MonsterData {
    unsigned char reserved[0x38];
    AiControl* control;
};
struct D2UnitStrc {
    int dwUnitType;
    unsigned char pad[12];
    MonsterData* monster;
};
AiCommand* AllocateCommand(D2GameStrc*, D2UnitStrc*); // 0x140339860

static inline AiCommand* FindCommand(D2UnitStrc* unit, int type)
{
    if (!unit || unit->dwUnitType != 1 || !unit->monster || !unit->monster->control)
        return nullptr;
    AiCommand* head = unit->monster->control->command;
    if (!head) return nullptr;
    AiCommand* node = head->next;
    while (node->data.type != type && node != head)
        node = node->next;
    return node->data.type == type ? node : nullptr;
}
// 0x140339B40
AiCommand* sub_0000000140339B40(D2GameStrc* game, D2UnitStrc* unit, int type)
{
    if (!FindCommand(unit, type)) {
        CommandData data = {};
        data.type = type;
        AiCommand* node = AllocateCommand(game, unit);
        node->data = data;
        if (unit && unit->dwUnitType == 1 && unit->monster && unit->monster->control)
            unit->monster->control->command = node;
    }
    return FindCommand(unit, type);
}
