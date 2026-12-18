// The "multiunique" cheat handler (D2R-only; its entry in the cheat table at 0x14238BC20 names it).
// Handler signature as the table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int gbMultiUnique;   // 0x0000000142AA6050

// 0x0000000140411E60
int PLRMSGCHEATS_CheatMultiUnique(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    gbMultiUnique = 1;
    return 1;
}
