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
AiCommand* sub_00000001402EF0E0(D2GameStrc*, D2UnitStrc*, int); // 0x1402EF0E0
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x1403D47E0

// 0x140469350
bool sub_0000000140469350(D2GameStrc* game, D2UnitStrc* unit)
{
    AiCommand* command = sub_00000001402EF0E0(game, unit, 7);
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
    sub_00000001403D47E0(game, unit, 20);
    return true;
}
