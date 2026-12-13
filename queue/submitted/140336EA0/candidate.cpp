struct Spot_140336EA0
{
    int nX;     // 0x00
    int nY;     // 0x04
};

struct List_140336EA0
{
    unsigned char pad00[0x14];
    int nCount;                     // 0x14
    unsigned char pad18[0x28];
    Spot_140336EA0 aSpots[1];           // 0x40
};

struct Level_140336EA0
{
    unsigned char pad00[0x68];
    List_140336EA0* aLists[1];          // 0x68
};

struct Game_140336EA0
{
    unsigned char pad0000[0x21D0];
    Level_140336EA0* pLevel;            // 0x21D0
};

static inline int Abs_140336EA0(int n)
{
    return n < 0 ? -n : n;
}

// True when no spot in the list is within 50 of the position on either axis.
// 0x0000000140336EA0
bool sub_0000000140336EA0(Game_140336EA0* pGame, int nList, int nX, int nY)
{
    List_140336EA0* pList = pGame->pLevel->aLists[nList];
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (Abs_140336EA0(pList->aSpots[i].nX - nX) < 50)
            return false;
        if (Abs_140336EA0(pList->aSpots[i].nY - nY) < 50)
            return false;
    }
    return true;
}
