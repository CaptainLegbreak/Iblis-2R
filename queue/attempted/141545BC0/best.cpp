extern const unsigned int g_00000001415E55D0[256];   // 0x00000001415E55D0

static inline unsigned int Crc32_141545BC0(unsigned char nSeed, const unsigned char* pData, int nLength)
{
    unsigned int nCrc = 0xFFFFFFFF;
    nCrc = g_00000001415E55D0[(nCrc ^ nSeed) & 0xFF] ^ (nCrc >> 8);
    while (nLength > 0)
    {
        nCrc = g_00000001415E55D0[(nCrc ^ *pData++) & 0xFF] ^ (nCrc >> 8);
        --nLength;
    }
    return ~nCrc;
}

// Checks the CRC-32 stored in the last four bytes of a block; the seed byte is fed in first.
// 0x0000000141545BC0
bool sub_0000000141545BC0(unsigned char nSeed, const unsigned char* pData, int nSize)
{
    const int nLength = nSize - 4;
    const unsigned int nStored = *(const unsigned int*)(pData + nLength);
    return nStored != Crc32_141545BC0(nSeed, pData, nLength);
}
