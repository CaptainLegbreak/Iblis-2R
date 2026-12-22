// Rebuilds a cumulative table from symbol counts, scaled so the counts sum to 0x4000 above a 0x8000 base.
struct Model_140E35CD0
{
    unsigned short nTotal;                  // 0x00
    unsigned short nLimit;                  // 0x02
    unsigned short nMaxIncrement;           // 0x04
    unsigned short nIncrement;              // 0x06
    unsigned short n08;                     // 0x08
    unsigned short nLastSymbol;             // 0x0A
    unsigned short nSymbols;                // 0x0C
    char unk0x0E[0x18 - 0x0E];
    unsigned short* pCounts;                // 0x18
    char unk0x20[0x58 - 0x20];
    unsigned short aCumulative[1];          // 0x58

    void Rescale();
};

// 0x0000000140E35CD0
void Model_140E35CD0::Rescale()
{
    const unsigned int nScale = 0x20000 / nTotal;
    unsigned int nSum = ((pCounts[0] * nScale) >> 3) + 0x8000;
    aCumulative[0] = 0x8000;
    aCumulative[1] = (unsigned short)nSum;
    for (unsigned int i = 1; i <= nLastSymbol;)
    {
        const unsigned int nCount = pCounts[i];
        ++i;
        nSum += (nCount * nScale) >> 3;
        aCumulative[i] = (unsigned short)nSum;
    }
    unsigned int nStep = nIncrement * 2;
    unsigned int nAdd = nMaxIncrement;
    if (nStep <= nAdd)
    {
        nIncrement = (unsigned short)nStep;
        nAdd = (short)nStep;
    }
    [&]() -> void
    {
        nLimit = (unsigned short)(nTotal + nAdd);
        nSymbols = nLastSymbol;
        aCumulative[nLastSymbol + 1] = 0xC000;
    }();
}
