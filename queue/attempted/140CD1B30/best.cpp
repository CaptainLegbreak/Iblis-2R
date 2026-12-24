inline bool Equal_140CD1B30(const char* pLeft, const char* pRight)
{
    int nLeft = (unsigned char)*pLeft++;
    int nRight = (unsigned char)*pRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*pLeft++;
        nRight = (unsigned char)*pRight++;
    }
    return nLeft == nRight;
}

struct Setting_0000000140093760;
struct Object_1407B3040;
struct Owner_1406060E0;

struct Difficulty_140CD1B30
{
    char pad0[0x8];
    const char* pName;                  // 0x08
};

struct Game_140CD1B30
{
    char pad0[0x190];
    Difficulty_140CD1B30* pDifficulty;  // 0x190
};

struct UI
{
    char pad0[0xd0];
    Game_140CD1B30* pGame;              // 0xd0
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

Setting_0000000140093760* sub_0000000140C2A580();   // 0x0000000140C2A580
void sub_00000001407B3040(Object_1407B3040* pObject, int nInput);   // 0x00000001407B3040
void sub_00000001406060E0(Owner_1406060E0* pOwner);   // 0x00000001406060E0

// 0x0000000140CD1B30
void sub_0000000140CD1B30(Owner_1406060E0* pOwner)
{
    int nDifficulty = 0;
    Difficulty_140CD1B30* pDifficulty = g_0000000141E076A8->pGame->pDifficulty;
    if (pDifficulty)
    {
        const char* pName = pDifficulty->pName;
        if (Equal_140CD1B30(pName, "Nightmare"))
            nDifficulty = 1;
        if (Equal_140CD1B30(pName, "Hell"))
            nDifficulty = 2;
    }
    sub_00000001407B3040((Object_1407B3040*)sub_0000000140C2A580(), nDifficulty);
    sub_00000001406060E0(pOwner);
}
