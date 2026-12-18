// 0x0000000140413430  Source/D2Game/Player/PlrMsgCheats.cpp
// The "vfxslowmissile" cheat handler (D2R-only): passes its argument, read as a number, to 0x140125990.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_0000000140125990(int nValue);   // 0x0000000140125990

// 0x0000000140413430
int PLRMSGCHEATS_CheatVfxslowmissile(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    sub_0000000140125990(sub_00000001412DA3A4(szArgs));
    return 1;
}
