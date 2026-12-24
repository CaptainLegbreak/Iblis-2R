struct Tile_1401D74D0
{
    int nId;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};
extern int g_000000014198C3C0;   // 0x000000014198C3C0

// Lays out a diamond of 6 by 6 tiles around a point (moved a quarter of the width left for 1, right for 2); only its four
// corners when bCornersOnly is set.
// 0x00000001401D74D0
void sub_00000001401D74D0(Tile_1401D74D0* pTiles, int nX, int nY, int nSide, int bCornersOnly)
{
    switch (nSide)
    {
    case 1:
        nX -= g_000000014198C3C0 / 4;
        break;
    case 2:
        nX += g_000000014198C3C0 / 4;
        break;
    }
    for (int i = 0; i < 6; ++i)
    {
        for (int j = 0; j < 6; ++j)
        {
            if (!bCornersOnly || (j == 0 && i == 0) || (j == 5 && i == 0) || (j == 5 && i == 5) || (j == 0 && i == 5))
            {
                pTiles->nX = nX + (j - i) * 16;
                pTiles->nY = nY + (i + j) * 8;
                pTiles->nId = -1;
            }
            ++pTiles;
        }
    }
}
