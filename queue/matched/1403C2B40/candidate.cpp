struct Game_1403C2B40;
struct Unit_1403C2B40;

void sub_00000001403C2A50(Game_1403C2B40* pGame, Unit_1403C2B40* pUnit, Unit_1403C2B40* pOther);   // 0x00000001403C2A50
void sub_000000014032D800(Game_1403C2B40* pGame, void (*pfnCallback)(Game_1403C2B40*, Unit_1403C2B40*, Unit_1403C2B40*), Unit_1403C2B40* pUnit);   // 0x000000014032D800
void sub_00000001403C27B0(Game_1403C2B40* pGame, Unit_1403C2B40* pUnit);   // 0x00000001403C27B0
void sub_0000000140309020(Unit_1403C2B40* pUnit);   // 0x0000000140309020

// Runs the same three steps on both units: the callback pass, the per-unit update, then the final refresh.
// 0x00000001403C2B40
void sub_00000001403C2B40(Game_1403C2B40* pGame, Unit_1403C2B40* pFirst, Unit_1403C2B40* pSecond)
{
    sub_000000014032D800(pGame, sub_00000001403C2A50, pFirst);
    sub_000000014032D800(pGame, sub_00000001403C2A50, pSecond);
    sub_00000001403C27B0(pGame, pFirst);
    sub_00000001403C27B0(pGame, pSecond);
    sub_0000000140309020(pFirst);
    sub_0000000140309020(pSecond);
}
