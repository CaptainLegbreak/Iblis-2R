extern int g_0000000141DD23C4;   // 0x0000000141DD23C4
extern int g_0000000141DD23CC;   // 0x0000000141DD23CC
extern int g_0000000141DD23D8;   // 0x0000000141DD23D8
extern int g_0000000141DDEFF0;   // 0x0000000141DDEFF0
extern int g_0000000141DD6FE0[64][64];   // 0x0000000141DD6FE0
extern int g_0000000141DDAFF0[64][64];   // 0x0000000141DDAFF0

inline int GetCell_140088610(int nX, int nY)
{
    int nValue = g_0000000141DD6FE0[nY][nX];
    if (!nValue)
        nValue = g_0000000141DDAFF0[nY][nX];
    return nValue;
}

inline int Blend_140088610(int nFrom, int nTo)
{
    return ((0x100 - g_0000000141DDEFF0) * nFrom + g_0000000141DDEFF0 * nTo) >> 8;
}

// Fills one cell of the output grid from the cells shifted by the current offsets, blending two of them by the
// current weight, as the current mode says.
// 0x0000000140088610
void sub_0000000140088610(int nX, int nY)
{
    int nMode = g_0000000141DD23C4;
    if (nMode == 0)
        return;
    if (nMode == 1)
        g_0000000141DDAFF0[nY][nX] = GetCell_140088610(nX + g_0000000141DD23CC, nY);
    else if (nMode == 2)
        g_0000000141DDAFF0[nY][nX] = Blend_140088610(GetCell_140088610(nX + g_0000000141DD23CC, nY),
                                                     GetCell_140088610(nX + g_0000000141DD23CC, nY + g_0000000141DD23D8));
    else if (nMode == 3)
        g_0000000141DDAFF0[nY][nX] = Blend_140088610(GetCell_140088610(nX, nY + g_0000000141DD23D8),
                                                     GetCell_140088610(nX + g_0000000141DD23CC, nY + g_0000000141DD23D8));
    else if (nMode == 4)
        g_0000000141DDAFF0[nY][nX] = GetCell_140088610(nX, nY + g_0000000141DD23D8);
}
