extern const unsigned int g_00000001415575D0[];   // 0x00000001415575D0

// 0x00000001414B7520
unsigned int sub_00000001414B7520(unsigned char nSeed, const unsigned char* pData, int nLength)
{
    unsigned int nCrc = 0xFFFFFFFF;
    nCrc = g_00000001415575D0[(nCrc ^ nSeed) & 0xFF] ^ (nCrc >> 8);
    for (int nRemaining = nLength - 4; nRemaining > 0; --nRemaining)
    {
        unsigned int nShift = nCrc >> 8;
        nCrc = g_00000001415575D0[(nCrc ^ *pData++) & 0xFF];
        nCrc ^= nShift;
    }
    return ~nCrc;
}
