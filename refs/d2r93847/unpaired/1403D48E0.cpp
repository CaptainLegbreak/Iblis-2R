// Splits a packed value: the low 9 bits and the 5 bits above them.

// 0x00000001403D48E0
void sub_00000001403D48E0(int nPacked, int* pLow, int* pHigh)
{
    *pLow = nPacked & 0x1FF;
    *pHigh = (nPacked >> 9) & 0x1F;
}
