// Calls 0x140516AA0 with its arguments and returns true.

struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140516AA0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140516AA0

// 0x0000000140580F10
bool sub_0000000140580F10(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140516AA0(pGame, pUnit);
    return true;
}
