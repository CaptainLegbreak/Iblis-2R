// Fills the cells (x0..x1, y0..y1) of the 48-wide cell grid at 0x141DD23E0: each cell's value is cleared and its
// colour set to the four bytes of nColor.
struct Cell_140087B90
{
    int nValue;                             // 0x00
    unsigned char aColor[4];                // 0x04
};

struct Row_140087B90
{
    Cell_140087B90 aCells[48];
};

extern Row_140087B90 g_0000000141DD23E0[];   // 0x0000000141DD23E0

// 0x0000000140087B90
void sub_0000000140087B90(int nX0, int nY0, int nX1, int nY1, unsigned int nColor)
{
    for (int y = nY0; y <= nY1; ++y)
    {
        Cell_140087B90* p = &g_0000000141DD23E0[y].aCells[nX0];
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
