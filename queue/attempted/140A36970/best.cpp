extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90

struct OpInfo_0000000141671710
{
    unsigned int n00;
    unsigned int n04;
    unsigned int n08;
    unsigned int nOperands;        // 0x0C
};
extern const OpInfo_0000000141671710 g_0000000141671710[];   // 0x0000000141671710

// Returns the operands of a node kind in reverse order when the kind is flagged for it (copied into pReversed),
// or pOperands unchanged.
// 0x0000000140A36970
int* sub_0000000140A36970(unsigned char nKind, int* pOperands, int* pReversed)
{
    if (nKind < 0x88 && (g_0000000141671F90[nKind] & 0x100))
    {
        OpInfo_0000000141671710 tInfo = g_0000000141671710[nKind];
        unsigned int i = 0;
        int* pSource = pOperands + tInfo.nOperands;
        for (unsigned int n = tInfo.nOperands; n != 0; --n)
            pReversed[i++] = *--pSource;
        return pReversed;
    }
    return pOperands;
}
