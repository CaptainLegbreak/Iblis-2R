#include "D2Assert.h"

struct Grid
{
    char p00[0x28];
};
struct Region
{
    int x, y, width, height;
    Region() {}
};
// One loaded preset map file.
struct File
{
    char p00[0x14];
    int nWidth;                             // 0x14
    int nHeight;                            // 0x18
    int nWalls;                             // 0x1C
    int nFloors;                            // 0x20
    char p24[4];
    unsigned long long* pOrientations[4];   // 0x28
    unsigned long long* pWalls[4];          // 0x48
    unsigned long long* pFloors[2];         // 0x68
    unsigned long long* pShadows;           // 0x78
    char p80[8];
    int bLoaded;                            // 0x88
};
struct DrlgMap
{
    int n00;
    char szPath[0x154];                     // 0x04
    File* pFile;                            // 0x158
    Grid tOrientations[4];                  // 0x160
    Grid tWalls[4];                         // 0x200
    Grid tFloor;                            // 0x2A0
    Grid tShadow;                           // 0x2C8
};

void sub_00000001402A0AF0(unsigned char version, File** out, const char* path);   // 0x00000001402A0AF0
void sub_00000001402B9060(Grid* self, unsigned long long* data, Region* region, int stride);   // 0x00000001402B9060
struct Grid_00000001402B89A0;
void sub_00000001402B89A0(Grid_00000001402B89A0* pGrid, unsigned __int64 nMask);   // 0x00000001402B89A0

// Loads the map's preset file when it has none yet and lays the grids of its layers out over the file's cells.
// 0x00000001402B7E30
void sub_00000001402B7E30(unsigned char nVersion, DrlgMap* pMap)
{
    if (pMap->pFile)
        return;
    sub_00000001402A0AF0(nVersion, &pMap->pFile, pMap->szPath);

    Region tRegion;
    tRegion.x = 0;
    tRegion.y = 0;
    const int nStride = pMap->pFile->nWidth + 1;
    const int nHeight = pMap->pFile->nHeight + 1;
    tRegion.width = nStride;
    tRegion.height = nHeight;
    D2_ASSERT(pMap->pFile->bLoaded);

    for (int i = 0; i < pMap->pFile->nWalls; ++i)
    {
        sub_00000001402B9060(&pMap->tWalls[i], pMap->pFile->pWalls[i], &tRegion, nStride);
        sub_00000001402B9060(&pMap->tOrientations[i], pMap->pFile->pOrientations[i], &tRegion, nStride);
    }
    for (int i = 1; i < pMap->pFile->nWalls; ++i)
        sub_00000001402B89A0((Grid_00000001402B89A0*)&pMap->tWalls[i], i << 18);
    if (pMap->pFile->nFloors)
        sub_00000001402B9060(&pMap->tFloor, pMap->pFile->pFloors[0], &tRegion, nStride);
    if (pMap->pFile->pShadows)
        sub_00000001402B9060(&pMap->tShadow, pMap->pFile->pShadows, &tRegion, nStride);
}
