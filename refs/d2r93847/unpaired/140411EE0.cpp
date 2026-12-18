// 0x0000000140411EE0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "killmonster" cheat handler (D2R-only): kills the player's pet of type 7 (0x1404FF1A0), the player as the
// killer; refused without one. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAlive); // 0x00000001404FF1A0
void sub_000000014044DB20_KillUnit(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int nFlag);   // 0x000000014044DB20

// 0x0000000140411EE0
int PLRMSGCHEATS_CheatKillmonster(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2UnitStrc* pPet = sub_00000001404FF1A0(pGame, pPlayer, 7, 0);
    if (!pPet)
    {
        return 0;
    }

    sub_000000014044DB20_KillUnit(pGame, pPet, pPlayer, 1);
    return 1;
}
