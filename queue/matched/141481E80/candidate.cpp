typedef unsigned long long size_t;

#define Get16Bits_141481E80(d) (*((const unsigned short*)(d)))

// Paul Hsieh's SuperFastHash, run incrementally on the hash *pHash (a zero hash starts from the length); the final
// avalanche is left to the caller.
// 0x0000000141481E80
void sub_0000000141481E80(unsigned int* pHash, const char* pData, size_t nLength)
{
    if (nLength == 0 || pData == 0)
        return;
    *pHash = *pHash ? *pHash : (unsigned int)nLength;
    int nRem = (int)(nLength & 3);
    nLength >>= 2;
    for (; nLength > 0; nLength--)
    {
        *pHash += Get16Bits_141481E80(pData);
        unsigned int nTmp = (Get16Bits_141481E80(pData + 2) << 11) ^ *pHash;
        *pHash = (*pHash << 16) ^ nTmp;
        pData += 2 * sizeof(unsigned short);
        *pHash += *pHash >> 11;
    }
    switch (nRem)
    {
    case 3:
        *pHash += Get16Bits_141481E80(pData);
        *pHash ^= *pHash << 16;
        *pHash ^= ((signed char)pData[sizeof(unsigned short)]) << 18;
        *pHash += *pHash >> 11;
        break;
    case 2:
        *pHash += Get16Bits_141481E80(pData);
        *pHash ^= *pHash << 11;
        *pHash += *pHash >> 17;
        break;
    case 1:
        *pHash += (signed char)*pData;
        *pHash ^= *pHash << 10;
        *pHash += *pHash >> 1;
        break;
    }
}
