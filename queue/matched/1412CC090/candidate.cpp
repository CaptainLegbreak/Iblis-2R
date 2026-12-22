// A hash context's Update: adds the bytes to the bit count, completes and hashes a partly filled block, hashes
// every whole 64-byte block straight from the input, and keeps the rest in the block buffer.
typedef unsigned long long size_t;

struct HashContext_1412CC090
{
    unsigned long long nBits;               // 0x00
    unsigned int aState[5];                 // 0x08
    unsigned char aBlock[64];               // 0x1C

    void Update(const void* pInput, size_t nLength);
};

void sub_00000001412CBA70(unsigned int* pState, const unsigned char* pBlock);   // 0x00000001412CBA70

// 0x00000001412CC090
void HashContext_1412CC090::Update(const void* pInput, size_t nLength)
{
    const unsigned char* pData = static_cast<const unsigned char*>(pInput);
    unsigned int nUsed = (static_cast<unsigned int>(nBits) >> 3) & 63;
    nBits += nLength * 8;
    if (nUsed)
    {
        // the input is indexed as if it began at the start of the buffered block
        nLength += nUsed;
        pData -= nUsed;
        if (nLength >= 64)
        {
            for (unsigned int i = nUsed; i < 64; ++i)
                aBlock[i] = pData[i];
            sub_00000001412CBA70(aState, aBlock);
            pData += 64;
            nLength -= 64;
            nUsed = 0;
        }
        else
            goto Rest;
    }
    while (nLength >= 64)
    {
        sub_00000001412CBA70(aState, pData);
        pData += 64;
        nLength -= 64;
    }
Rest:
    for (unsigned int i = nUsed; i < nLength; ++i)
        aBlock[i] = pData[i];
}
