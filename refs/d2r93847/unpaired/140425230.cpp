// Source/D2Game/Player/Player.cpp
// From Iblis-Codex's PLAYER_CountPlayersInLevel (1.14d): counts the living players in a level through the player
// walk 0x140490D00 and its callback.

struct D2GameStrc;
struct D2UnitStrc;

struct D2UnitProxyArgStrc
{
    int nLevelId;                                    // +0x00
    int nCounter;                                    // +0x04
};

void sub_0000000140490D00(D2GameStrc* pGame, void (*pfIterate)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140490D00
void PLAYER_CountPlayersInLevelCallback(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140426060

// 0x0000000140425230
int PLAYER_CountPlayersInLevel(D2GameStrc* pGame, int nLevelId)
{
    D2UnitProxyArgStrc arg = {};
    arg.nLevelId = nLevelId;
    sub_0000000140490D00(pGame, PLAYER_CountPlayersInLevelCallback, &arg);
    return arg.nCounter;
}
