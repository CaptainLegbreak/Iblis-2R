inline bool Equal_140D55D90(const char* pLeft, const char* pRight)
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

struct Setting_00000001400A4060;
struct Object_140824160;
struct Owner_140675990;

struct Difficulty_140D55D90
{
    char pad0[0x8];
    const char* pName;                  // 0x08
};

struct Game_140D55D90
{
    char pad0[0x190];
    Difficulty_140D55D90* pDifficulty;  // 0x190
};

struct UI
{
    char pad0[0xd0];
    Game_140D55D90* pGame;              // 0xd0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

Setting_00000001400A4060* sub_0000000140CA6090();   // 0x0000000140CA6090
void sub_0000000140824160(Object_140824160* pObject, int nInput);   // 0x0000000140824160
void sub_0000000140675990(Owner_140675990* pOwner);   // 0x0000000140675990

// 0x0000000140D55D90
void sub_0000000140D55D90(Owner_140675990* pOwner)
{
    int nDifficulty = 0;
    Difficulty_140D55D90* pDifficulty = g_0000000141EF6910->pGame->pDifficulty;
    if (pDifficulty)
    {
        const char* pName = pDifficulty->pName;
        if (Equal_140D55D90(pName, "Nightmare"))
            nDifficulty = 1;
        if (Equal_140D55D90(pName, "Hell"))
            nDifficulty = 2;
    }
    sub_0000000140824160((Object_140824160*)sub_0000000140CA6090(), nDifficulty);
    sub_0000000140675990(pOwner);
}
