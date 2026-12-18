// Game.cpp: runs 0x14041E0D0 with no leaver, then stores 0x14120D720's value at +0x5800 of the game.

struct D2GameStrc
{
    char _unk0x0000[0x5800];
    unsigned long long nValue0x5800;                 // +0x5800
};

void sub_000000014041E0D0(D2GameStrc* pGame, void* pLeaver);   // 0x000000014041E0D0
unsigned long long sub_000000014120D720();   // 0x000000014120D720

// 0x0000000140406E10
void sub_0000000140406E10(D2GameStrc* pGame)
{
    sub_000000014041E0D0(pGame, nullptr);
    pGame->nValue0x5800 = sub_000000014120D720();
}
