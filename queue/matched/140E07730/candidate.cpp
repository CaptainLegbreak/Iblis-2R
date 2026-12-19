typedef unsigned long long size_t;
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long __cdecl _byteswap_ulong(unsigned long nValue);
#pragma intrinsic(_byteswap_ulong)

typedef int (*ReadFn_140E07730)(void* pDest, size_t* pSize, void* pUser);

// A big-endian bit reader's word buffer.
struct BitReader_140E07730
{
    unsigned int* pWords;                   // 0x00
    unsigned int nCapacity;                 // 0x08, in words
    unsigned int nWords;                    // 0x0C, whole words held
    unsigned int nTailBytes;                // 0x10, bytes of a partial word after them
    unsigned int nConsumed;                 // 0x14, words already read
    char unk18[0x28 - 0x18];
    ReadFn_140E07730 pfnRead;               // 0x28
    void* pUser;                            // 0x30
};

// Refills the buffer: drops the words already consumed, reads more bytes through the callback after the held ones and
// byte-swaps the new words to host order. Returns 0 when there is no room or nothing could be read.
// 0x0000000140E07730
int sub_0000000140E07730(BitReader_140E07730* pReader)
{
    unsigned int nConsumed = pReader->nConsumed;
    if (nConsumed)
    {
        memcpy(pReader->pWords, pReader->pWords + nConsumed,
               ((pReader->nTailBytes != 0) - nConsumed + pReader->nWords) * 4);
        pReader->nWords -= nConsumed;
        pReader->nConsumed = 0;
    }
    size_t nSize = (pReader->nCapacity - pReader->nWords) * 4 - pReader->nTailBytes;
    if (!nSize)
        return 0;
    char* pDest = (char*)pReader->pWords + pReader->nWords * 4ull + pReader->nTailBytes;
    if (pReader->nTailBytes)
        pReader->pWords[pReader->nWords] = _byteswap_ulong(pReader->pWords[pReader->nWords]);
    if (!pReader->pfnRead(pDest, &nSize, pReader->pUser))
        return 0;
    unsigned int nEnd = (unsigned int)((pReader->nTailBytes + pReader->nWords * 4 + nSize + 3) >> 2);
    for (unsigned int i = pReader->nWords; i < nEnd; ++i)
        pReader->pWords[i] = _byteswap_ulong(pReader->pWords[i]);
    unsigned int nTotal = pReader->nTailBytes + pReader->nWords * 4 + (unsigned int)nSize;
    pReader->nWords = nTotal >> 2;
    pReader->nTailBytes = nTotal & 3;
    return 1;
}
