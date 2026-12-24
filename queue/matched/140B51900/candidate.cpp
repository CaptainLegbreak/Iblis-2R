struct HashState_140B51830
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};

void sub_0000000140B515C0(HashState_140B51830* pState, const unsigned char* pBlock);   // 0x0000000140B515C0

// Finishes a 64-byte block hash: pads with 0x80 and zeros, appends the bit count, runs the last block(s) and copies
// out the four state words.
// 0x0000000140B51900
void sub_0000000140B51900(HashState_140B51830* pState, unsigned int* pDigest)
{
    pState->nBits += pState->nBuffered * 8;
    pState->aBlock[pState->nBuffered] = 0x80;
    pState->nBuffered++;
    if (pState->nBuffered > 56)
    {
        while (pState->nBuffered < 64)
        {
            pState->aBlock[pState->nBuffered] = 0;
            pState->nBuffered++;
        }
        sub_0000000140B515C0(pState, pState->aBlock);
        pState->nBuffered = 0;
    }
    while (pState->nBuffered < 56)
    {
        pState->aBlock[pState->nBuffered] = 0;
        pState->nBuffered++;
    }
    *(unsigned long long*)&pState->aBlock[56] = pState->nBits;
    sub_0000000140B515C0(pState, pState->aBlock);
    pDigest[0] = pState->aState[0];
    pDigest[1] = pState->aState[1];
    pDigest[2] = pState->aState[2];
    pDigest[3] = pState->aState[3];
}
