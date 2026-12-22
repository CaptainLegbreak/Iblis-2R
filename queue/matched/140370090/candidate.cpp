struct D2GameStrc;
struct D2UnitStrc;
struct UnitEvent {
    D2GameStrc* game;
    D2UnitStrc* unit;
};
void UNITS_ChangeAnimMode(D2UnitStrc*, int); // 0x14027F320

// 0x140370090
void sub_0000000140370090(UnitEvent* event)
{
    UNITS_ChangeAnimMode(event->unit, 2);
}
