struct Game_1405C0E20
{
    char _pad0000[0x1570];
    bool bPending;                  // 0x1570
};

struct Host_1405C0E20
{
    char _pad00[0x08];
    Game_1405C0E20* pGame;          // 0x08
};

void sub_0000000140571D00(Game_1405C0E20* pGame);   // 0x0000000140571D00
bool sub_0000000140078840(bool bQuick);   // 0x0000000140078840
void sub_0000000140574160();   // 0x0000000140574160

// 0x00000001405C0E20
bool sub_00000001405C0E20(Host_1405C0E20* pHost)
{
    Game_1405C0E20* pGame = pHost->pGame;
    sub_0000000140571D00(pGame);
    if (pGame->bPending && sub_0000000140078840(0))
    {
        pGame->bPending = false;
    }
    sub_0000000140574160();
    return true;
}
