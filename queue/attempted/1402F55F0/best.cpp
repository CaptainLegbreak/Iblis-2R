extern const int g_0000000141730740[9][9]; // 0x0000000141730740
extern const int g_0000000141642230[][2]; // 0x0000000141642230
extern const int g_0000000141642580[][4]; // 0x0000000141642580
// 0x00000001402F55F0
int sub_00000001402F55F0(int nDX, int nX, int nDY, int nY, int nType)
{
    const __int64 nTableType = nType;
    if (nDX < 0) nDX -= 2;
    else if (nDX > 0) nDX += 2;
    if (nDY < 0) nDY -= 2;
    else if (nDY > 0) nDY += 2;
    int nIndex = g_0000000141730740[nDY + nY][nDX + nX];
    if (nIndex == -1) return 0;
    const __int64 nRow = static_cast<__int64>(nIndex) - 1;
    if (nType >= 4) return g_0000000141642230[nRow][nTableType];
    return g_0000000141642580[nRow][nTableType];
}
