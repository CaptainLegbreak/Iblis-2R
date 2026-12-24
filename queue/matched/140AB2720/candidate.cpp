struct HashContext_140AB2630
{
    unsigned long long nBits;               // 0x00
    unsigned int aState[5];                 // 0x08
    unsigned char aBlock[64];               // 0x1C

    void Update(const void* pInput, unsigned long long nLength);   // 0x0000000140AB2630
};
extern const unsigned char g_0000000141C440B0[64];   // 0x0000000141C440B0

inline void PutBigEndian64(unsigned char* pOut, unsigned long long nValue)
{
    for (int i = 7; i >= 0; --i)
    {
        pOut[i] = (unsigned char)nValue;
        nValue >>= 8;
    }
}

inline void PutBigEndian32(unsigned char* pOut, unsigned int nValue)
{
    for (int i = 3; i >= 0; --i)
    {
        pOut[i] = (unsigned char)nValue;
        nValue >>= 8;
    }
}

// Pads the message to a whole block, appends its bit count and writes the 20-byte digest.
// 0x0000000140AB2720
void sub_0000000140AB2720(HashContext_140AB2630* pContext, unsigned char* pDigest)
{
    unsigned char aCount[8];
    PutBigEndian64(aCount, pContext->nBits);
    pContext->Update(g_0000000141C440B0, ((0xFFFFFFF7u - ((unsigned int)pContext->nBits >> 3)) & 63) + 1);
    pContext->Update(aCount, 8);
    for (int i = 0; i < 5; ++i)
        PutBigEndian32(pDigest + i * 4, pContext->aState[i]);
}
