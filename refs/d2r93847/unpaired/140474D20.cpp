// ItemMode.cpp: refreshes the item's inventory stats (0x140470CA0 with 0) and, when bMarkChanged, marks the owner's
// stats changed (0x14034DBE0(owner, 1)). Written from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140470CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg);   // 0x0000000140470CA0
void sub_000000014034DBE0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034DBE0

// 0x0000000140474D20
void sub_0000000140474D20(D2GameStrc* pGame, D2UnitStrc* pUnit, int bMarkChanged)
{
    sub_0000000140470CA0(pGame, pUnit, 0);
    if (bMarkChanged)
        sub_000000014034DBE0(pUnit, 1);
}
