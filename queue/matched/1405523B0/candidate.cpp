struct Game_1405523B0
{
    char _pad0000[0x1570];
    bool bPending;                  // 0x1570
};

struct Host_1405523B0
{
    char _pad00[0x08];
    Game_1405523B0* pGame;          // 0x08
};

void sub_0000000140503390(Game_1405523B0* pGame);   // 0x0000000140503390
bool sub_000000014006E900(bool bQuick);   // 0x000000014006E900
void sub_00000001405057E0();   // 0x00000001405057E0

// 0x00000001405523B0
bool sub_00000001405523B0(Host_1405523B0* pHost)
{
    Game_1405523B0* pGame = pHost->pGame;
    sub_0000000140503390(pGame);
    if (pGame->bPending && sub_000000014006E900(0))
    {
        pGame->bPending = false;
    }
    sub_00000001405057E0();
    return true;
}
