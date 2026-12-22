// Packs bytes into the word array after its fixed head: byte i goes into word head + i/4 at bits 8*(i%4); the array
// first grows to the head, and each word it reaches grows and zero-fills the array as needed.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct WordArray_140B2B790
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned int* pData;                    // 0x08

    void Grow(unsigned int nMore);   // 0x0000000140B2BC00

    __forceinline void Reach(unsigned long long nIndex)
    {
        if (nIndex >= nSize)
        {
            Grow((unsigned int)nIndex - nSize + 1);
            memset(&pData[nSize], 0, (nIndex - nSize + 1) * sizeof(unsigned int));
            nSize = (unsigned int)nIndex + 1;
        }
    }
};

struct Words_140B2B790
{
    WordArray_140B2B790 tWords;             // 0x00
    char pad10[8];
    unsigned int nHead;                     // 0x18

    void AppendBytes(const unsigned char* pBytes, unsigned int nCount);
};

// 0x0000000140B2B790
void Words_140B2B790::AppendBytes(const unsigned char* pBytes, unsigned int nCount)
{
    unsigned int nNewSize = nHead;
    if (nNewSize > tWords.nSize)
        tWords.Grow(nNewSize - tWords.nSize);
    tWords.nSize = nNewSize;
    for (unsigned int i = 0; i < nCount; ++i, ++pBytes)
    {
        unsigned int nByte = *pBytes;
        unsigned int nWord = i >> 2;
        unsigned int nShift = i & 3;
        unsigned int nOld;
        if (nShift)
        {
            tWords.Reach(nHead + nWord);
            nOld = tWords.pData[nHead + nWord];
        }
        else
        {
            nOld = 0;
        }
        tWords.Reach(nHead + nWord);
        tWords.pData[nHead + nWord] = (nByte << (nShift * 8)) + nOld;
    }
}
