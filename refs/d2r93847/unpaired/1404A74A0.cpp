// 0x00000001404A74A0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): moves to the target along path type 15 (with flag, no steps).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001404A8A10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001404A8A10

// 0x00000001404A74A0
int sub_00000001404A74A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    return sub_00000001404A8A10(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
}
