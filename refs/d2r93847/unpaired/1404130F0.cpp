// 0x00000001404130F0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "resetnominions" cheat handler (D2R-only): stores its argument, read as a number, in its setting, and records
// in 0x142A9E031 whether the setting was on before.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AAF4AC;   // 0x0000000142AAF4AC
extern bool g_0000000142A9E031;   // 0x0000000142A9E031
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4

// 0x00000001404130F0
int PLRMSGCHEATS_CheatResetnominions(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nValue = sub_00000001412DA3A4(szArgs);
    g_0000000142A9E031 = g_0000000142AAF4AC != 0;
    g_0000000142AAF4AC = nValue;
    return 1;
}
