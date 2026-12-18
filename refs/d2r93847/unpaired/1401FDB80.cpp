// A random value in [nMin, nMax]: 0x1401FDA20 draws below the range's size, offset by the minimum.

int sub_00000001401FDA20(int nRange);   // 0x00000001401FDA20

// 0x00000001401FDB80
int sub_00000001401FDB80(int nMin, int nMax)
{
    return sub_00000001401FDA20(nMax - nMin + 1) + nMin;
}
