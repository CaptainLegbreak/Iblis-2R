// 0x00000001404A7240  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): moves to a point along path type 2, no flags.
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001404A8A10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001404A8A10

// 0x00000001404A7240
int sub_00000001404A7240(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
{
    return sub_00000001404A8A10(pGame, pUnit, nullptr, 2, nX, nY, 0, 0);
}
