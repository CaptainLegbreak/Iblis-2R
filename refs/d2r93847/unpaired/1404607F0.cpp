// 0x00000001404607F0  Source/D2Game/Missiles/MissMode.cpp
// D2R-only missile hit callback (Colossal Ancients): runs the shared hit handler 0x140463540 with mode 6 and adds
// the "remove" flag (2) to its result, as the 1.14d SrvHit callbacks combine their flags.

struct D2GameStrc;
struct D2UnitStrc;

int sub_0000000140463540(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, int nMode);   // 0x0000000140463540

// 0x00000001404607F0
int sub_00000001404607F0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    return sub_0000000140463540(pGame, pMissile, pUnit, 6) | 2;
}
