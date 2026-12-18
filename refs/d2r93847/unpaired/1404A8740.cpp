// 0x00000001404A8740  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): moves to the target along path type 2 for the given steps.
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001404A8A10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001404A8A10

// 0x00000001404A8740
int sub_00000001404A8740(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSteps)
{
    return sub_00000001404A8A10(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
}
