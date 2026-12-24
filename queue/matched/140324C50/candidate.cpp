struct D2GameStrc;
struct D2UnitStrc;
struct UnitEvent {
    D2GameStrc* game;
    D2UnitStrc* unit;
};
void UNITS_ChangeAnimMode(D2UnitStrc*, int); // 0x140238380

// 0x140324C50
void sub_0000000140324C50(UnitEvent* event)
{
    UNITS_ChangeAnimMode(event->unit, 1);
}
