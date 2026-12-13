unsigned int* sub_0000000140B1EF60();   // 0x0000000140B1EF60

// Decrypts a block in place with the MPQ-style cipher (key table from sub_140B1EF60).
// 0x0000000140B1C330
void sub_0000000140B1C330(unsigned int* pData, unsigned int nBytes, unsigned int nKey)
{
    unsigned int* pTable = sub_0000000140B1EF60();
    unsigned int nCount = nBytes >> 2;
    unsigned int nSeed = 0xEEEEEEEE;
    while (nCount--)
    {
        nSeed += pTable[0x400 + (nKey & 0xFF)];
        *pData ^= nKey + nSeed;
        unsigned int nValue = *pData;
        nSeed = nValue + nSeed + (nSeed << 5) + 3;
        nKey = ((~nKey << 0x15) + 0x11111111) | (nKey >> 0x0B);
        ++pData;
    }
}
