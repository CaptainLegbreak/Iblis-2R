struct D2GameStrc;
struct DynamicPath {
    unsigned short xFraction, x, yFraction, y;
};
struct StaticPath {
    unsigned char reserved[16];
    int x, y;
};
struct D2UnitStrc {
    int dwUnitType;
    unsigned char reserved[52];
    union {
        StaticPath* fixed;
        DynamicPath* path;
    };
};
struct AiCommand {
    unsigned char reserved[20];
    int x, y;
};
AiCommand* sub_0000000140339B40(D2GameStrc*, D2UnitStrc*, int); // 0x140339B40
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x14042C5B0

// 0x1404B4F60
bool sub_00000001404B4F60(D2GameStrc* game, D2UnitStrc* unit)
{
    AiCommand* command = sub_0000000140339B40(game, unit, 7);
    if (!command || command->x || command->y)
        return false;
    int x;
    switch (unit->dwUnitType) {
    case 2: case 4: case 5: x = unit->fixed->x; break;
    default: x = unit->path ? unit->path->x : 0; break;
    }
    command->x = x;
    int y;
    switch (unit->dwUnitType) {
    case 2: case 4: case 5: y = unit->fixed->y; break;
    default: y = unit->path ? unit->path->y : 0; break;
    }
    command->y = y;
    sub_000000014042C5B0(game, unit, 20);
    return true;
}
