// Compares the magnitudes of two big integers.
struct BigInt_141446790
{
    int nUsed;
    int nAlloc;
    int nSign;
    unsigned int* pDigits;
};

// 0x0000000141446790
int sub_0000000141446790(const BigInt_141446790* pLeft, const BigInt_141446790* pRight)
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
