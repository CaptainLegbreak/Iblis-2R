struct D2GameStrc;
struct D2UnitStrc;
struct AiContext;
bool sub_00000001404B4F60(D2GameStrc*, D2UnitStrc*); // 0x1404B4F60
bool sub_00000001404B54F0(D2GameStrc*, D2UnitStrc*); // 0x1404B54F0
bool sub_00000001404B5D90(D2GameStrc*, D2UnitStrc*, AiContext*); // 0x1404B5D90
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x14042C5B0

// 0x1404B6AB0
void sub_00000001404B6AB0(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    if (sub_00000001404B4F60(game, unit))
        return;
    if (sub_00000001404B54F0(game, unit))
        return;
    if (sub_00000001404B5D90(game, unit, context))
        return;
    sub_000000014042C5B0(game, unit, 12);
}
