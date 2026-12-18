// 0x000000014040D110  Source/D2Game/Player/PlrMsgCheats.cpp
// The "player" cheat handler (D2R-only): reads a count from its argument and runs 0x14043F8E0 (100) once per count;
// refused below 1. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_000000014043F8E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nValue);   // 0x000000014043F8E0

// 0x000000014040D110
int PLRMSGCHEATS_CheatPlayer(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nCount = sub_00000001412DA3A4(szArgs);
    if (nCount >= 1)
    {
        for (int i = 0; i < nCount; ++i)
        {
            sub_000000014043F8E0(pGame, pPlayer, 100);
        }

        return 1;
    }

    return 0;
}
