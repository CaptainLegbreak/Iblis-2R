// D2Game monsters: the table 0x141D3D4A8 below 9, else (n - 2) * 50.

extern const int g_0000000141D3D4A8[9];   // 0x0000000141D3D4A8

// 0x0000000140543100
int sub_0000000140543100(int nValue)
{
    if (nValue < 9)
    {
        return g_0000000141D3D4A8[nValue];
    }
    return (nValue - 2) * 50;
}
