// A growable array of ints: a count at +0x04 and the storage at +0x10.
struct IntArray_1414D2B40
{
    int n00;          // 0x00
    int nCount;       // 0x04
    char pad08[8];
    int* pData;       // 0x10
};

int sub_00000001414D2B40(IntArray_1414D2B40* pArray, int nNeeded);   // 0x00000001414D2B40

// A big number of 28-bit digits: the digits in use, the digits allocated, the sign and the digits.
struct BigInt_1414D6AD0
{
    int nUsed;                  // 0x00
    int nAlloc;                 // 0x04
    int nSign;                  // 0x08
    unsigned int* pDigits;      // 0x10
};

// Squares a into b column by column: each column doubles the cross products, adds the square term on even
// columns and carries the bits past 28 into the next. Returns 0, or the grow error.
// 0x00000001414D6AD0
int sub_00000001414D6AD0(BigInt_1414D6AD0* a, BigInt_1414D6AD0* b)
{
    unsigned int aW[512];
    int nOutput = a->nUsed + a->nUsed;
    if (b->nAlloc < nOutput)
    {
        int nResult = sub_00000001414D2B40((IntArray_1414D2B40*)b, nOutput);
        if (nResult != 0)
            return nResult;
    }

    unsigned long long nCarry = 0;
    for (int ix = 0; ix < nOutput; ++ix)
    {
        unsigned long long nColumn = 0;
        int ty = a->nUsed - 1 < ix ? a->nUsed - 1 : ix;
        int tx = ix - ty;
        unsigned int* pX = a->pDigits + tx;
        unsigned int* pY = a->pDigits + ty;
        int iy = a->nUsed - tx < ty + 1 ? a->nUsed - tx : ty + 1;
        iy = iy < ((ty - tx + 1) >> 1) ? iy : ((ty - tx + 1) >> 1);
        for (int iz = 0; iz < iy; ++iz)
            nColumn += (unsigned long long)*pX++ * (unsigned long long)*pY--;
        nColumn = nColumn + nColumn + nCarry;
        if ((ix & 1) == 0)
            nColumn += (unsigned long long)a->pDigits[ix >> 1] * (unsigned long long)a->pDigits[ix >> 1];
        aW[ix] = (unsigned int)(nColumn & 0x0FFFFFFF);
        nCarry = nColumn >> 28;
    }

    int nOldUsed = b->nUsed;
    b->nUsed = a->nUsed + a->nUsed;
    {
        unsigned int* pOut = b->pDigits;
        int ix;
        for (ix = 0; ix < nOutput; ++ix)
            *pOut++ = aW[ix] & 0x0FFFFFFF;
        for (; ix < nOldUsed; ++ix)
            *pOut++ = 0;
    }
    while (b->nUsed > 0 && b->pDigits[b->nUsed - 1] == 0)
        --b->nUsed;
    if (b->nUsed == 0)
        b->nSign = 0;
    return 0;
}
