struct D2GameStrc;
struct D2UnitStrc;
struct UnitEvent {
    D2GameStrc* game;
    D2UnitStrc* unit;
};
void sub_000000014027F320(D2UnitStrc*, int); // 0x14027F320

// 0x1403700A0
void sub_00000001403700A0(UnitEvent* event)
{
    sub_000000014027F320(event->unit, 1);
}
