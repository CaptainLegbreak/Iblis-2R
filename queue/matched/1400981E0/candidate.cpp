// Fills the cells (x0..x1, y0..y1) of the 48-wide cell grid at 0x141EC16B0: each cell's value is cleared and its
// colour set to the four bytes of nColor.
struct Cell_1400981E0
{
    int nValue;                             // 0x00
    unsigned char aColor[4];                // 0x04
};

struct Row_1400981E0
{
    Cell_1400981E0 aCells[48];
};

extern Row_1400981E0 g_0000000141EC16B0[];   // 0x0000000141EC16B0

// 0x00000001400981E0
void sub_00000001400981E0(int nX0, int nY0, int nX1, int nY1, unsigned int nColor)
{
    for (int y = nY0; y <= nY1; ++y)
    {
        Cell_1400981E0* p = &g_0000000141EC16B0[y].aCells[nX0];
        for (int x = nX0; x <= nX1; ++x, ++p)
        {
            p->nValue = 0;
            p->aColor[0] = (unsigned char)nColor;
            p->aColor[1] = (unsigned char)(nColor >> 8);
            p->aColor[2] = (unsigned char)(nColor >> 16);
            p->aColor[3] = (unsigned char)(nColor >> 24);
        }
    }
}
