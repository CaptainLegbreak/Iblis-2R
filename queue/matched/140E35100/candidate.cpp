// Adds nDelta to bucket nIndex of a two-level counter. Indices under the limit also add to the coarse counters: the
// odd 16-bit half-group first, then every 32-bit pair from the group onwards. Others add to the overflow counter.
union Coarse_140E35100
{
    unsigned short aWords[16];
    unsigned int aPairs[8];
};
struct Counter_140E35100
{
    Coarse_140E35100 tCoarse;                   // 0x00 (aWords[15] is the overflow counter)
    char aUnk20[0x4];
    unsigned short nLimit;                      // 0x24
    unsigned char nShift;                       // 0x26
    char aUnk27[0x19];
    unsigned short aCounts[1];                  // 0x40
};

// 0x0000000140E35100
void sub_0000000140E35100(Counter_140E35100* pCounter, unsigned int nIndex, int nDelta)
{
    if (nIndex >= pCounter->nLimit)
    {
        pCounter->tCoarse.aWords[15] += nDelta;
        pCounter->aCounts[nIndex] += nDelta;
        return;
    }
    unsigned int nGroup = nIndex >> pCounter->nShift;
    if (nGroup & 1)
    {
        pCounter->tCoarse.aWords[nGroup] += nDelta;
        ++nGroup;
    }
    switch (nGroup >> 1)
    {
    case 0: pCounter->tCoarse.aPairs[0] += nDelta;
    case 1: pCounter->tCoarse.aPairs[1] += nDelta;
    case 2: pCounter->tCoarse.aPairs[2] += nDelta;
    case 3: pCounter->tCoarse.aPairs[3] += nDelta;
    case 4: pCounter->tCoarse.aPairs[4] += nDelta;
    case 5: pCounter->tCoarse.aPairs[5] += nDelta;
    case 6: pCounter->tCoarse.aPairs[6] += nDelta;
    case 7: pCounter->tCoarse.aPairs[7] += nDelta;
    }
    pCounter->aCounts[nIndex] += nDelta;
}
