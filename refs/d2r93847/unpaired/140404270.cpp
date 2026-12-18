// D2R-only id counter on the game (+0x16C, after the classic per-type GUID counters; wraps to 1 before INT_MAX; -1 is the invalid id).
// No 1.14d counterpart in Iblis-Codex's Game.cpp.
struct D2GameStrc
{
    char _unk0x00[0x16C];
    unsigned int nLastUsedId;   // +0x16C
};

// 0x0000000140404270
// 0x0000000140404270
unsigned int GAME_GetNextId(D2GameStrc* pGame)
{
    if (!pGame)
    {
        return 0xFFFFFFFF;
    }

    pGame->nLastUsedId = pGame->nLastUsedId == 0x7FFFFFFE ? 1 : pGame->nLastUsedId + 1;
    return pGame->nLastUsedId;
}
