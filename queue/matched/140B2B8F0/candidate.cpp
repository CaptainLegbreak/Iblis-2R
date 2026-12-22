struct Bytes_140B2B8F0
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned char* pData;                   // 0x08
};
void sub_0000000140B2BA50(Bytes_140B2B8F0* pBytes, unsigned int nExtra);   // 0x0000000140B2BA50

inline void Append_140B2B8F0(Bytes_140B2B8F0* pBytes, unsigned char nByte)
{
    sub_0000000140B2BA50(pBytes, 1);
    unsigned int& nCount = pBytes->nCount;
    unsigned char* const pEnd = pBytes->pData + nCount;
    nCount++;
    *pEnd = nByte;
}

struct Words_140B2B8F0
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned int* pData;                    // 0x08
    char unk0x10[8];
    unsigned int nFirst;                    // 0x18

    unsigned int Size() const { return nCount - nFirst; }
    unsigned int Get(unsigned int n) const { return nFirst + n < nCount ? pData[nFirst + n] : 0; }
};

// Appends the words' bytes, lowest first, without the zero bytes that end the last word.
// 0x0000000140B2B8F0
void sub_0000000140B2B8F0(Bytes_140B2B8F0* pBytes, const Words_140B2B8F0* pWords)
{
    for (unsigned int i = 0; i < pWords->Size() * 4ull; ++i)
    {
        const unsigned int nWord = i / 4;
        const unsigned int nByte = i % 4;
        const unsigned int nValue = pWords->Get(nWord) >> (nByte * 8);
        if (nValue || nWord + 1 < pWords->Size())
            Append_140B2B8F0(pBytes, (unsigned char)nValue);
    }
}
