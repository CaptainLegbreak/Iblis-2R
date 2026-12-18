// 0x0000000140513790  plants cheat
// D2R-only (cheats): arms the plants cheat: resets its counter, remembers the player and sets the pending flag.
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AAF4D4;   // 0x0000000142AAF4D4
extern D2UnitStrc* g_0000000142AAF4D8;   // 0x0000000142AAF4D8
extern bool g_0000000142AAF4D3;   // 0x0000000142AAF4D3

// 0x0000000140513790
void sub_0000000140513790(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    g_0000000142AAF4D4 = 0;
    g_0000000142AAF4D8 = pPlayer;
    g_0000000142AAF4D3 = true;
}
