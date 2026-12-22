// A hash context's Update: adds the bytes to the bit count, completes and hashes a partly filled block, hashes the
// whole 64-byte blocks straight from the input in one call, and keeps the rest in the block buffer.
typedef unsigned long long size_t;

struct HashContext_1414D0B70
{
    void* p00;                              // 0x00
    unsigned long long nBits;               // 0x08
    unsigned int aState[5];                 // 0x10
    unsigned char aBlock[64];               // 0x24
};

void sub_00000001414D1020(unsigned int* pState, const unsigned char* pBlocks, size_t nBlocks);   // 0x00000001414D1020

// 0x00000001414D0B70
void sub_00000001414D0B70(HashContext_1414D0B70* pContext, const unsigned char* pData, size_t nLength)
{
    unsigned int nUsed = (static_cast<unsigned int>(pContext->nBits) >> 3) & 63;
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
            sub_00000001414D1020(pContext->aState, pContext->aBlock, 1);
            pData += 64;
            nLength -= 64;
            nUsed = 0;
        }
    }
    sub_00000001414D1020(pContext->aState, pData, nLength >> 6);
    unsigned long long nRest = static_cast<unsigned int>(nLength) & 63;
    pData += nLength - nRest;
    for (; nUsed < nRest; ++nUsed)
        pContext->aBlock[nUsed] = pData[nUsed];
}
