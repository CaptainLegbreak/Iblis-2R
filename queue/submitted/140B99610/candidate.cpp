// Picks the highest-priority raised condition that is both enabled and in the mask (4, 0x40, 2, 8, 0x20, 1, then 0x80),
// records it as the result (or 0x40000000 when none is raised), clears the raised set and returns whether one was.
struct Conditions_140B99610
{
    unsigned int nEnabled;                  // 0x00
    unsigned int nResult;                   // 0x04
    unsigned int nRaised;                   // 0x08

    bool Take(unsigned int nMask);
};

// 0x0000000140B99610
bool Conditions_140B99610::Take(unsigned int nMask)
{
    unsigned int nBits = nRaised & nEnabled & nMask;
    bool bRaised = true;
    if (nBits & 0x04)
        nResult = 0x04;
    else if (nBits & 0x40)
        nResult = 0x40;
    else if (nBits & 0x02)
        nResult = 0x02;
    else if (nBits & 0x08)
        nResult = 0x08;
    else if (nBits & 0x20)
        nResult = 0x20;
    else if (nBits & 0x01)
        nResult = 0x01;
    else if (nBits & 0x80)
        nResult = 0x80;
    else
    {
        bRaised = false;
        nResult = 0x40000000;
    }
    nRaised = 0;
    return bRaised;
}
