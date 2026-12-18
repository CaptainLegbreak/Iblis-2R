// SUnit.cpp: deletes the unit's events of type 0 and type 1.

struct D2GameStrc;
struct D2UnitStrc;

void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890

// 0x000000014048F820
void sub_000000014048F820(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    EVENT_DeleteEvent(pGame, pUnit, 0, 0);
    EVENT_DeleteEvent(pGame, pUnit, 1, 0);
}
