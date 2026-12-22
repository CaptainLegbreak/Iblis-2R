struct Words_140B2A0B0
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned int* pWords;                   // 0x08
    char unk0x10[8];
    unsigned int nFirst;                    // 0x18

    unsigned int Size() const { return nCount - nFirst; }
    bool Has(unsigned int n) const { return nFirst + n < nCount; }
    unsigned int At(unsigned int n) const { return n < nCount ? pWords[n] : 0; }
    unsigned int Get(unsigned int n) const { return At(nFirst + n); }
};

// Compares two word numbers aligned at their first words: 1, -1, or 0 when equal (the highest differing word decides).
// 0x0000000140B2A0B0
int sub_0000000140B2A0B0(const Words_140B2A0B0* pLeft, const Words_140B2A0B0* pRight)
{
    int nResult = 0;
    for (unsigned int i = 0; pLeft->Has(i) || pRight->Has(i); ++i)
    {
        if (pLeft->Get(i) != pRight->Get(i))
            nResult = pLeft->Get(i) > pRight->Get(i) ? 1 : -1;
    }
    return nResult;
}
