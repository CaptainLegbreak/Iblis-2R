#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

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

struct Rect_140328900
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Point_140328900
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
};

D2TxtRecord_0000000140254330* sub_0000000140254330(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140254330
int sub_0000000140325020(void* pRoom, Rect_140328900* pRect, Point_140328900* pPoint, int nWidth, int nHeight);   // 0x0000000140325020
void* sub_000000014032B170(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int Kind(D2SeedStrc* pSeed)
{
    if ((SEED_RollRandomNumber(pSeed) & 3) == 0)
        return 11;
    return 7;
}

inline int KindB(D2SeedStrc* pSeed)
{
    int n = 7;
    if (SEED_RollRandomNumber(pSeed) % 4 == 0)
        n = 11;
    return n;
}

inline void OBJECTS_Spawn(D2GameStrc* pGame, void* pRoom, int nObjectId, int nX, int nY)
{
    D2_ASSERT(pRoom);
    sub_000000014032B170(2, nObjectId, nX, nY, pGame, pRoom, 1, 0, 0, nullptr);
}

inline void SpawnAt(D2GameStrc* pGame, void* pRoom, const int& nObjectId, const Point_140328900& t)
{
    OBJECTS_Spawn(pGame, pRoom, nObjectId, t.nX, t.nY);
}

// Puts an object on every second free spot of the rectangle, one in four of them of the other kind, at most 32.
// 0x0000000140328740
int sub_0000000140328740(D2GameStrc* pGame, void* pRoom, Rect_140328900* pRect)
{
    const int nWidth = pRect->nWidth + 1;
    const int nHeight = pRect->nHeight + 1;
    const unsigned int nEndX = pRect->nX + nWidth;
    const unsigned int nEndY = pRect->nY + nHeight;
    int nCount = 0;
    D2TxtRecord_0000000140254330* pRecord = sub_0000000140254330(pGame->nItemsTxtVersion, 7);
    D2SeedStrc* pSeed = pGame->pSeed;
    for (unsigned int nX = pRect->nX; nX < nEndX; nX += 2)
    {
        for (unsigned int nY = pRect->nY; nY < nEndY; nY += 2)
        {
            Point_140328900 tPoint;
            tPoint.nX = nX;
            tPoint.nY = nY;
            const int nKind = (SEED_RollRandomNumber(pSeed) & 3) == 0 ? 11 : 7;
            const int& nObjectId = nKind;
            if (sub_0000000140325020(pRoom, pRect, &tPoint, pRecord->nSizeX, pRecord->nSizeY) == 1)
            {
                OBJECTS_Spawn(pGame, pRoom, nObjectId, tPoint.nX, tPoint.nY);
                if (++nCount >= 32)
                    return 1;
            }
        }
    }
    return 1;
}
