struct D2GameStrc;
struct D2UnitStrc;
struct AiContext;
bool sub_0000000140469350(D2GameStrc*, D2UnitStrc*); // 0x140469350
bool sub_00000001404698E0(D2GameStrc*, D2UnitStrc*); // 0x1404698E0
bool sub_000000014046A180(D2GameStrc*, D2UnitStrc*, AiContext*); // 0x14046A180
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x1403D47E0

// 0x14046AEA0
void sub_000000014046AEA0(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    if (sub_0000000140469350(game, unit))
        return;
    if (sub_00000001404698E0(game, unit))
        return;
    if (sub_000000014046A180(game, unit, context))
        return;
    sub_00000001403D47E0(game, unit, 12);
}
