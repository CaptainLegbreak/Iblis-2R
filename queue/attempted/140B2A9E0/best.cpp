// Big integer times a scalar: out = in * nFactor, word by word with the carry, growing (and zero-filling) the output.
#include <cstring>
struct BigInt_140B2A9E0
{
    unsigned int nSize;                     // 0x00
    unsigned int* pData;                    // 0x08
    char pad10[8];
    unsigned int nOffset;                   // 0x18

    void sub_0000000140B2BC00(unsigned int nMore);   // 0x0000000140B2BC00
    unsigned int Get(unsigned int i) const
    {
        const unsigned int k = nOffset + i;
        return k < nSize ? pData[k] : 0;
    }
    void Set(unsigned int i, unsigned int nValue)
    {
        const unsigned int k = nOffset + i;
        const unsigned long long nIndex = k;
        if (nIndex >= nSize)
        {
            sub_0000000140B2BC00(k - nSize + 1);
            memset(&pData[nSize], 0, (nIndex - nSize) * sizeof(unsigned int) + sizeof(unsigned int));
            nSize = k + 1;
        }
        pData[nOffset + i] = nValue;
    }
};

// 0x0000000140B2A9E0
void sub_0000000140B2A9E0(BigInt_140B2A9E0* pOut, const BigInt_140B2A9E0* pIn, unsigned long long nFactor)
{
    unsigned long long nCarry = 0;
    unsigned int i = 0;
    for (;;)
    {
        unsigned int nWord;
        if (!nCarry)
        {
            if (pIn->nOffset + i >= pIn->nSize)
                break;
            nWord = pIn->Get(i);
        }
        else
            nWord = pIn->Get(i);
        nCarry += nWord * nFactor;
        const unsigned int nLow = (unsigned int)nCarry;
        nCarry >>= 32;
        pOut->Set(i, nLow);
        ++i;
    }
    const unsigned int nSize = i + pOut->nOffset;
    if (nSize > pOut->nSize)
        pOut->sub_0000000140B2BC00(nSize - pOut->nSize);
    pOut->nSize = nSize;
}
