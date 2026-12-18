// 0x00000001403D4900
void ITEMMODS_Unpack9_5_7(int nPacked, int* pLow, int* pMid, int* pHigh)
{
    *pLow = nPacked & 511;
    *pMid = (nPacked >> 9) & 31;
    *pHigh = (nPacked >> 14) & 127;
}
