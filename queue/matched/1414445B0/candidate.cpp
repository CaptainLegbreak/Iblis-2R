// A signed big integer: digit count, sign (1 for negative) and 32-bit digits, least significant first.
struct BigInt_1414445B0
{
    int nDigits;                            // 0x00
    char pad04[4];
    int nSign;                              // 0x08
    char pad0C[4];
    unsigned int* pDigits;                  // 0x10
};

static __forceinline int CompareMagnitude_1414445B0(const BigInt_1414445B0* pX, const BigInt_1414445B0* pY)
{
    const int n = pX->nDigits;
    if (n > pY->nDigits)
        return 1;
    if (n < pY->nDigits)
        return -1;
    const unsigned int* pA = pX->pDigits + (n - 1);
    const unsigned int* pB = pY->pDigits + (n - 1);
    for (int i = 0; i < n; ++i, --pA, --pB)
    {
        if (*pA > *pB)
            return 1;
        if (*pA < *pB)
            return -1;
    }
    return 0;
}

// Compares two big integers: -1, 0 or 1.
// 0x00000001414445B0
int sub_00000001414445B0(const BigInt_1414445B0* pA, const BigInt_1414445B0* pB)
{
    if (pA->nSign != pB->nSign)
        return pA->nSign == 1 ? -1 : 1;
    if (pA->nSign == 1)
        return CompareMagnitude_1414445B0(pB, pA);
    return CompareMagnitude_1414445B0(pA, pB);
}
