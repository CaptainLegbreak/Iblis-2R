struct Tile_140194F50
{
    int nId;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};
extern int g_000000014189D3E0;   // 0x000000014189D3E0

// Lays out a diamond of 6 by 6 tiles around a point (moved a quarter of the width left for 1, right for 2); only its four
// corners when bCornersOnly is set.
// 0x0000000140194F50
void sub_0000000140194F50(Tile_140194F50* pTiles, int nX, int nY, int nSide, int bCornersOnly)
{
    switch (nSide)
    {
    case 1:
        nX -= g_000000014189D3E0 / 4;
        break;
    case 2:
        nX += g_000000014189D3E0 / 4;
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
