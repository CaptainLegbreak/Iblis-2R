// A random value in [-n, n] (0x1401FDA20 draws below 2n + 1).

int sub_00000001401FDA20(int nRange);   // 0x00000001401FDA20

// 0x00000001401FDBA0
int sub_00000001401FDBA0(int nSpread)
{
    return sub_00000001401FDA20(nSpread * 2 + 1) - nSpread;
}
