// A number stored as 32-bit words, the lowest word at index nFirst.
struct Words_140B2A0B0
{
    unsigned int nCount;                    // 0x00
    char pad04[4];
    unsigned int* pWords;                   // 0x08
    char pad10[8];
    unsigned int nFirst;                    // 0x18

    unsigned int Get(unsigned int i) const
    {
        return i < nCount ? pWords[i] : 0;
    }
};

// Compares two word numbers aligned at their first words: 1, -1, or 0 when equal (the highest differing word decides).
// 0x0000000140B2A0B0
int sub_0000000140B2A0B0(const Words_140B2A0B0* pLeft, const Words_140B2A0B0* pRight)
{
    int nResult = 0;
    unsigned int nShift = pRight->nFirst - pLeft->nFirst;
    for (unsigned int i = pLeft->nFirst; i < pLeft->nCount || i + nShift < pRight->nCount; ++i)
    {
        if (pLeft->Get(i) != pRight->Get(i + nShift))
            nResult = pLeft->Get(i) > pRight->Get(i + nShift) ? 1 : -1;
    }
    return nResult;
}
