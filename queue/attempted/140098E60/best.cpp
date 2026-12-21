extern int g_0000000141EC169C;   // 0x0000000141EC169C
extern int g_0000000141EC16A4;   // 0x0000000141EC16A4
extern int g_0000000141EC5EB0;   // 0x0000000141EC5EB0
extern int g_0000000141EC5EB8;   // 0x0000000141EC5EB8
extern int g_0000000141EC62C0[64][64];   // 0x0000000141EC62C0
extern int g_0000000141ECA2D0[64][64];   // 0x0000000141ECA2D0

inline int GetCell_140098E60(int nX, int nY)
{
    int nValue = g_0000000141EC62C0[nY][nX];
    if (!nValue)
        nValue = g_0000000141ECA2D0[nY][nX];
    return nValue;
}

inline int Blend_140098E60(int nFrom, int nTo)
{
    return ((0x100 - g_0000000141EC5EB8) * nFrom + g_0000000141EC5EB8 * nTo) >> 8;
}

// Fills one cell of the output grid from the cells shifted by the current offsets, blending two of them by the
// current weight, as the current mode says.
// 0x0000000140098E60
void sub_0000000140098E60(int nX, int nY)
{
    int nMode = g_0000000141EC169C;
    if (nMode == 0)
        return;
    if (nMode == 1)
        g_0000000141ECA2D0[nY][nX] = GetCell_140098E60(nX + g_0000000141EC16A4, nY);
    else if (nMode == 2)
        g_0000000141ECA2D0[nY][nX] = Blend_140098E60(GetCell_140098E60(nX + g_0000000141EC16A4, nY),
                                                     GetCell_140098E60(nX + g_0000000141EC16A4, nY + g_0000000141EC5EB0));
    else if (nMode == 3)
        g_0000000141ECA2D0[nY][nX] = Blend_140098E60(GetCell_140098E60(nX, nY + g_0000000141EC5EB0),
                                                     GetCell_140098E60(nX + g_0000000141EC16A4, nY + g_0000000141EC5EB0));
    else if (nMode == 4)
        g_0000000141ECA2D0[nY][nX] = GetCell_140098E60(nX, nY + g_0000000141EC5EB0);
}
