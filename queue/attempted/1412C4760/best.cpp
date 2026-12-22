// A hash context's Update: adds the bytes to the bit count, completes and hashes a partly filled block, hashes the
// whole 64-byte blocks straight from the input in one call, and keeps the rest in the block buffer.
typedef unsigned long long size_t;

struct HashContext_1412C4760
{
    void* p00;                              // 0x00
    unsigned long long nBits;               // 0x08
    unsigned int aState[8];                 // 0x10
    unsigned char aBlock[64];               // 0x30
};

void sub_00000001412C4920(unsigned int* pState, const unsigned char* pBlocks, size_t nBlocks);   // 0x00000001412C4920

// 0x00000001412C4760
void sub_00000001412C4760(HashContext_1412C4760* pContext, const unsigned char* pData, size_t nLength)
{
    unsigned int nUsed = (pContext->nBits >> 3) & 63;
    pContext->nBits += nLength * 8;
    if (nUsed)
    {
        // the input is indexed as if it began at the start of the buffered block
        nLength += nUsed;
        pData -= nUsed;
        if (nLength >= 64)
        {
            for (unsigned int i = nUsed; i < 64; ++i)
                pContext->aBlock[i] = pData[i];
            sub_00000001412C4920(pContext->aState, pContext->aBlock, 1);
            pData += 64;
            nLength -= 64;
            nUsed = 0;
        }
    }
    sub_00000001412C4920(pContext->aState, pData, nLength >> 6);
    const unsigned int nRest = static_cast<unsigned int>(nLength) & 63;
    pData += nLength - nRest;
    for (; nUsed < nRest; ++nUsed)
        pContext->aBlock[nUsed] = pData[nUsed];
}
