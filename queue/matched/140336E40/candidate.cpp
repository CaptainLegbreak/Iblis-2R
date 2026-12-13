struct Spot_140336E40
{
    int nX;     // 0x00
    int nY;     // 0x04
};

struct List_140336E40
{
    unsigned char pad00[0x18];
    int nCount;                     // 0x18
    unsigned char pad1C[0x4];
    Spot_140336E40 aSpots[1];           // 0x20
};

struct Level_140336E40
{
    unsigned char pad00[0x68];
    List_140336E40* aLists[1];          // 0x68
};

struct Game_140336E40
{
    unsigned char pad0000[0x21D0];
    Level_140336E40* pLevel;            // 0x21D0
};

extern "C" int abs(int n);
#pragma intrinsic(abs)

// True when no spot in the list is within 100 of the position on either axis.
// 0x0000000140336E40
bool sub_0000000140336E40(Game_140336E40* pGame, int nList, int nX, int nY)
{
    List_140336E40* pList = pGame->pLevel->aLists[nList];
    for (int i = 0; i < pList->nCount; ++i)
    {
        if (abs(pList->aSpots[i].nX - nX) < 100)
            return false;
        if (abs(pList->aSpots[i].nY - nY) < 100)
            return false;
    }
    return true;
}
