// 0x00000001404A77E0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): moves to a point along path type 15 (flag 1).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001404A8A10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001404A8A10

// 0x00000001404A77E0
int sub_00000001404A77E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
{
    return sub_00000001404A8A10(pGame, pUnit, nullptr, 15, nX, nY, 1, 0);
}
