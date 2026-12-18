// 0x00000001403D4920
void ITEMMODS_Unpack9_5_8_8(int nPacked, int* pLow, int* pMid, int* pHigh, int* pTop)
{
    *pLow = nPacked & 511;
    *pMid = (nPacked >> 9) & 31;
    *pHigh = (nPacked >> 14) & 255;
    *pTop = (nPacked >> 22) & 255;
}
