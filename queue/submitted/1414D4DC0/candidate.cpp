// Compares the magnitudes of two big integers.
struct BigInt_1414D4DC0
{
    int nUsed;
    int nAlloc;
    int nSign;
    unsigned int* pDigits;
};

// 0x00000001414D4DC0
int sub_00000001414D4DC0(const BigInt_1414D4DC0* pLeft, const BigInt_1414D4DC0* pRight)
{
    if (pLeft->nUsed > pRight->nUsed)
        return 1;
    if (pLeft->nUsed < pRight->nUsed)
        return -1;

    const unsigned int* pA = pLeft->pDigits + (pLeft->nUsed - 1);
    const unsigned int* pB = pRight->pDigits + (pLeft->nUsed - 1);
    for (int n = 0; n < pLeft->nUsed; ++n, --pA, --pB)
    {
        if (*pA > *pB)
            return 1;
        if (*pA < *pB)
            return -1;
    }
    return 0;
}
