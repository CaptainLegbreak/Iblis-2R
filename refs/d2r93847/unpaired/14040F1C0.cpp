// 0x000000014040F1C0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "playerspawn" cheat handler (D2R-only): picks a character class by its argument's first letter (a amazon,
// s sorceress, n necromancer, p paladin, b barbarian, d druid, i assassin, w warlock) and sends it to the player's
// client (0x140484330); any other letter is refused. Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140484330(D2ClientStrc* pClient, int nClass);   // 0x0000000140484330

// 0x000000014040F1C0
int PLRMSGCHEATS_CheatPlayerspawn(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int nClass;
    switch (szArgs[0])
    {
    case 'p':
        nClass = 3;
        break;
    case 'a':
        nClass = 0;
        break;
    case 's':
        nClass = 1;
        break;
    case 'n':
        nClass = 2;
        break;
    case 'b':
        nClass = 4;
        break;
    case 'd':
        nClass = 5;
        break;
    case 'i':
        nClass = 6;
        break;
    case 'w':
        nClass = 7;
        break;
    default:
        return 0;
    }

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    sub_0000000140484330(pClient, nClass);
    return 1;
}
