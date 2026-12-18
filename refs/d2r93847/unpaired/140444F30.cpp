// D2Game monster modes: deletes the unit's events of no particular type and reports success.

struct D2GameStrc;
struct D2UnitStrc;

void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890

// 0x0000000140444F30
int sub_0000000140444F30(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    EVENT_DeleteEvent(pGame, pUnit, 0, 0);
    return 1;
}
