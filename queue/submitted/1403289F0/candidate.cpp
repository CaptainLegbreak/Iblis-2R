#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ActiveRoomStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char unk0x0000[0x106];
    uint8_t nItemsTxtVersion;               // 0x0106
    char unk0x0107[0x21D0 - 0x107];
    D2SeedStrc* pSeed;                      // 0x21D0
};

struct D2TxtRecord_0000000140254330
{
    char unk0x000[0x90];
    unsigned int nSizeX;                    // 0x090
    unsigned int nSizeY;                    // 0x094
};

struct Bounds_140324E80
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int width;                              // 0x08
    int height;                             // 0x0C
};

struct Point_140324E80
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};

typedef int ObjectPair_1419018E0[2];
extern ObjectPair_1419018E0 g_00000001419018E0[2];   // 0x00000001419018E0
D2TxtRecord_0000000140254330* sub_0000000140254330(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140254330
int sub_0000000140324E80(D2ActiveRoomStrc* room, Bounds_140324E80* bounds, Point_140324E80* point, int sx, int sy);   // 0x0000000140324E80
void* sub_000000014032B170(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170

// The game's random numbers.
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    struct SeedValue { unsigned long long lSeed; } next;
    next.lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(next.lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(next.lSeed >> 32);
    return static_cast<unsigned int>(next.lSeed);
}

inline void OBJECTS_Spawn(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nObjectId, int nX, int nY)
{
    D2_ASSERT(pRoom);
    sub_000000014032B170(2, nObjectId, nX, nY, pGame, pRoom, 1, 0, 0, nullptr);
}

// Puts a row of objects along the left or the upper wall of a room, two object sizes apart; the pair of object ids comes
// from the kind of row.
// 0x00000001403289F0
void sub_00000001403289F0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, Bounds_140324E80* pBounds, int nKind)
{
    if (nKind >= 2)
        return;
    const int nSide = SEED_RollRandomNumber(pGame->pSeed) & 1;
    const int* pObjectId = &g_00000001419018E0[nKind][nSide];
    D2TxtRecord_0000000140254330* pRecord = sub_0000000140254330(pGame->nItemsTxtVersion, *pObjectId);
    Point_140324E80 tPoint;
    const int& nTop = pBounds->y;
    const int& nWide = pRecord->nSizeX;
    const unsigned int& nLeft = pBounds->x;
    const int& nHigh = pRecord->nSizeY;
    const unsigned int nEndY = pBounds->height - nHigh + nTop;
    if (nSide == 0)
    {
        unsigned int nX = nLeft + nWide;
        const unsigned int nEndX = pBounds->width - nWide + nLeft;
        const int nY = nTop + 1;
        for (; nX < nEndX; nX += 2 * pRecord->nSizeX)
        {
            const int nSizeX = pRecord->nSizeX;
            const int nSizeY = pRecord->nSizeY;
            tPoint.x = nX;
            tPoint.y = nY;
            if (sub_0000000140324E80(pRoom, pBounds, &tPoint, nSizeX, nSizeY) == 1)
                OBJECTS_Spawn(pGame, pRoom, *pObjectId, tPoint.x, tPoint.y);
        }
    }
    else
    {
        const int nX = nLeft + 1;
        unsigned int nY = nTop + nHigh;
        for (; nY < nEndY; nY += 2 * pRecord->nSizeY)
        {
            const int nSizeX = pRecord->nSizeX;
            const int nSizeY = pRecord->nSizeY;
            tPoint.x = nX;
            tPoint.y = nY;
            if (sub_0000000140324E80(pRoom, pBounds, &tPoint, nSizeX, nSizeY) == 1)
                OBJECTS_Spawn(pGame, pRoom, *pObjectId, tPoint.x, tPoint.y);
        }
    }
}
