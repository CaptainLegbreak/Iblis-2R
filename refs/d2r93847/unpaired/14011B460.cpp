// Passes 0x140092A10's answer for the game to 0x1400C66A0 (tail call).

struct D2GameStrc;

bool sub_0000000140092A10(D2GameStrc* pGame);   // 0x0000000140092A10
void sub_00000001400C66A0(int bValue);   // 0x00000001400C66A0

// 0x000000014011B460
void sub_000000014011B460(D2GameStrc* pGame)
{
    sub_00000001400C66A0(sub_0000000140092A10(pGame));
}
