// MD5 over a buffer: init, update (0x140BCBBD0), pad and finish, write the 16-byte digest.
struct HashState_140BCBBD0
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};

void sub_0000000140BCB960(HashState_140BCBBD0* pState, const unsigned char* pBlock);   // 0x0000000140BCB960
void sub_0000000140BCBBD0(HashState_140BCBBD0* pState, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140BCBBD0

// 0x0000000140B18EA0
void sub_0000000140B18EA0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize)
{
    HashState_140BCBBD0 tState;
    tState.aState[0] = 0x67452301;
    tState.aState[1] = 0xEFCDAB89;
    tState.aState[2] = 0x98BADCFE;
    tState.aState[3] = 0x10325476;
    tState.nBuffered = 0;
    tState.nBits = 0;
    sub_0000000140BCBBD0(&tState, pData, nSize);

    unsigned int nIndex = tState.nBuffered;
    tState.nBits += nIndex * 8;
    tState.aBlock[nIndex] = 0x80;
    ++tState.nBuffered;
    if (tState.nBuffered > 56)
    {
        while (tState.nBuffered < 64)
            tState.aBlock[tState.nBuffered++] = 0;
        sub_0000000140BCB960(&tState, tState.aBlock);
        tState.nBuffered = 0;
    }
    while (tState.nBuffered < 56)
        tState.aBlock[tState.nBuffered++] = 0;
    *(unsigned long long*)&tState.aBlock[56] = tState.nBits;
    sub_0000000140BCB960(&tState, tState.aBlock);
    pDigest[0] = tState.aState[0];
    pDigest[1] = tState.aState[1];
    pDigest[2] = tState.aState[2];
    pDigest[3] = tState.aState[3];
}
