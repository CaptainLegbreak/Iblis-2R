extern const unsigned int g_00000001415E55D0[];   // 0x00000001415E55D0

// 0x0000000141545B60
unsigned int sub_0000000141545B60(unsigned char nSeed, const unsigned char* pData, int nLength)
{
    unsigned int nCrc = 0xFFFFFFFF;
    nCrc = g_00000001415E55D0[(nCrc ^ nSeed) & 0xFF] ^ (nCrc >> 8);
    for (int nRemaining = nLength - 4; nRemaining > 0; --nRemaining)
    {
        unsigned int nShift = nCrc >> 8;
        nCrc = g_00000001415E55D0[(nCrc ^ *pData++) & 0xFF];
        nCrc ^= nShift;
    }
    return ~nCrc;
}
