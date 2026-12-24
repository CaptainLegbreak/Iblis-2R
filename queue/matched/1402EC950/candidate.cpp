struct Spot_1402EC950
{
    int nX;     // 0x00
    int nY;     // 0x04
};

struct List_1402EC950
{
    unsigned char pad00[0x18];
    int nCount;                     // 0x18
    unsigned char pad1C[0x4];
    Spot_1402EC950 aSpots[1];           // 0x20
};

struct Level_1402EC950
{
    unsigned char pad00[0x68];
    List_1402EC950* aLists[1];          // 0x68
};

struct Game_1402EC950
{
    unsigned char pad0000[0x21D0];
    Level_1402EC950* pLevel;            // 0x21D0
};

extern "C" int abs(int n);
#pragma intrinsic(abs)

// True when no spot in the list is within 100 of the position on either axis.
// 0x00000001402EC950
bool sub_00000001402EC950(Game_1402EC950* pGame, int nList, int nX, int nY)
{
    List_1402EC950* pList = pGame->pLevel->aLists[nList];
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (abs(pList->aSpots[i].nX - nX) < 100)
            return false;
        if (abs(pList->aSpots[i].nY - nY) < 100)
            return false;
    }
    return true;
}
