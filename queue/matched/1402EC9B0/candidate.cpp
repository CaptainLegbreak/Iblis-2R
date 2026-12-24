struct Spot_1402EC9B0
{
    int nX;     // 0x00
    int nY;     // 0x04
};

struct List_1402EC9B0
{
    unsigned char pad00[0x14];
    int nCount;                     // 0x14
    unsigned char pad18[0x28];
    Spot_1402EC9B0 aSpots[1];           // 0x40
};

struct Level_1402EC9B0
{
    unsigned char pad00[0x68];
    List_1402EC9B0* aLists[1];          // 0x68
};

struct Game_1402EC9B0
{
    unsigned char pad0000[0x21D0];
    Level_1402EC9B0* pLevel;            // 0x21D0
};

static inline int Abs_1402EC9B0(int n)
{
    return n < 0 ? -n : n;
}

// True when no spot in the list is within 50 of the position on either axis.
// 0x00000001402EC9B0
bool sub_00000001402EC9B0(Game_1402EC9B0* pGame, int nList, int nX, int nY)
{
    List_1402EC9B0* pList = pGame->pLevel->aLists[nList];
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (Abs_1402EC9B0(pList->aSpots[i].nX - nX) < 50)
            return false;
        if (Abs_1402EC9B0(pList->aSpots[i].nY - nY) < 50)
            return false;
    }
    return true;
}
