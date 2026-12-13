struct Game_14041B130;
struct Unit_14041B130;

void sub_000000014041B040(Game_14041B130* pGame, Unit_14041B130* pUnit, Unit_14041B130* pOther);   // 0x000000014041B040
void sub_0000000140378EF0(Game_14041B130* pGame, void (*pfnCallback)(Game_14041B130*, Unit_14041B130*, Unit_14041B130*), Unit_14041B130* pUnit);   // 0x0000000140378EF0
void sub_000000014041ADA0(Game_14041B130* pGame, Unit_14041B130* pUnit);   // 0x000000014041ADA0
void sub_0000000140354250(Unit_14041B130* pUnit);   // 0x0000000140354250

// Runs the same three steps on both units: the callback pass, the per-unit update, then the final refresh.
// 0x000000014041B130
void sub_000000014041B130(Game_14041B130* pGame, Unit_14041B130* pFirst, Unit_14041B130* pSecond)
{
    sub_0000000140378EF0(pGame, sub_000000014041B040, pFirst);
    sub_0000000140378EF0(pGame, sub_000000014041B040, pSecond);
    sub_000000014041ADA0(pGame, pFirst);
    sub_000000014041ADA0(pGame, pSecond);
    sub_0000000140354250(pFirst);
    sub_0000000140354250(pSecond);
}
