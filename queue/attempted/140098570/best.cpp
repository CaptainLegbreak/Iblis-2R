// 0x0000000140098570: rebuilds the 48x48 light/colour grid at 0x141EC16B0. Mode 0 with a list fills every cell with
// the ambient colour, then paints each listed source's rectangle (relative to the grid origin, clipped to the grid)
// with its own colour; any other mode, or no list, clears the grid.
struct Cell_1400981E0
{
    int nValue;                             // 0x00
    unsigned char aColor[4];                // 0x04
};

struct Row_1400981E0
{
    Cell_1400981E0 aCells[48];
};

struct Rect_140098570
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Source_140098570
{
    char pad00[0x80];
    Rect_140098570 tRect;                   // 0x80
};

struct SourceList_140098570
{
    Source_140098570** ppSources;           // 0x00
    char pad08[0x40 - 0x08];
    int nCount;                             // 0x40
};

extern Row_1400981E0 g_0000000141EC16B0[];   // 0x0000000141EC16B0
extern int g_0000000141ECA2C0;   // 0x0000000141ECA2C0
extern int g_0000000141ECA2C4;   // 0x0000000141ECA2C4

void sub_00000001400981E0(int nX0, int nY0, int nX1, int nY1, unsigned int nColor);   // 0x00000001400981E0
void sub_00000001400982A0(Source_140098570* pSource, int* pRed, unsigned char* pGreen, unsigned char* pBlue, unsigned char* pAlpha, int a6, bool a7);   // 0x00000001400982A0

// 0x0000000140098570
void sub_0000000140098570(int nMode, SourceList_140098570* pList, unsigned int nColor)
{
    if (pList && nMode == 0)
    {
        int nCount = pList->nCount;
        Source_140098570** ppSources = pList->ppSources;
        for (int y = 0; y < 48; ++y)
        {
            Cell_1400981E0* p = g_0000000141EC16B0[y].aCells;
            for (int x = 0; x < 48; ++x, ++p)
            {
                p->nValue = 0;
                p->aColor[0] = (unsigned char)nColor;
                p->aColor[1] = (unsigned char)(nColor >> 8);
                p->aColor[2] = (unsigned char)(nColor >> 16);
                p->aColor[3] = (unsigned char)(nColor >> 24);
            }
        }
        for (int i = 0; i < nCount; ++i)
        {
            if (ppSources[i] == (Source_140098570*)pList)
                continue;
            int nRed = 0;
            unsigned char nGreen = 0, nBlue = 0, nAlpha = 0;
            sub_00000001400982A0(ppSources[i], &nRed, &nGreen, &nBlue, &nAlpha, 1, false);
            unsigned int nSourceColor = (((((unsigned int)nAlpha << 8) | nBlue) << 8 | nGreen) << 8) | nRed;
            Rect_140098570 tRect;
            if (ppSources[i])
                tRect = ppSources[i]->tRect;
            else
                tRect = {};
            int nX0 = tRect.nX - g_0000000141ECA2C0;
            int nX1 = nX0 + tRect.nWidth;
            if (nX0 > 48 || nX1 < 0)
                continue;
            int nY0 = tRect.nY - g_0000000141ECA2C4;
            int nY1 = nY0 + tRect.nHeight;
            if (nY0 > 48 || nY1 < 0)
                continue;
            sub_00000001400981E0(nX0 < 0 ? 0 : nX0, nY0 < 0 ? 0 : nY0, nX1 >= 48 ? 47 : nX1, nY1 >= 48 ? 47 : nY1, nSourceColor);
        }
    }
    else
    {
        for (int y = 0; y < 48; ++y)
        {
            Cell_1400981E0* p = g_0000000141EC16B0[y].aCells;
            for (int x = 0; x < 48; ++x, ++p)
            {
                p->nValue = 0;
                p->aColor[0] = 0;
                p->aColor[1] = 0;
                p->aColor[2] = 0;
                p->aColor[3] = 0;
            }
        }
    }
}
