// A multi-precision integer: digit count, allocated digits, sign (0 positive, 1 negative), digits.
struct BigInt_141444480
{
    int nUsed;                              // 0x00
    int nAlloc;                             // 0x04
    int nSign;                              // 0x08
    unsigned long long* pDigits;            // 0x10
};

int sub_0000000141449340(BigInt_141444480* pA, BigInt_141444480* pB, BigInt_141444480* pC);   // 0x0000000141449340
int sub_000000014144B790(BigInt_141444480* pA, BigInt_141444480* pB, BigInt_141444480* pC);   // 0x000000014144B790
int sub_000000014144BFE0(BigInt_141444480* pA, BigInt_141444480* pB, BigInt_141444480* pC, int nDigits);   // 0x000000014144BFE0
int sub_0000000141449160(BigInt_141444480* pA, BigInt_141444480* pB, BigInt_141444480* pC, int nDigits);   // 0x0000000141449160

#define MIN(x, y) (((x) < (y)) ? (x) : (y))

// c = a * b: Toom-3 for 350+ digits, Karatsuba for 80+, otherwise the column (comba) multiply when the result fits
// 512 digits or the schoolbook one; then sets c's sign (a zero result is positive).
// 0x0000000141444480
int sub_0000000141444480(BigInt_141444480* pA, BigInt_141444480* pB, BigInt_141444480* pC)
{
    int nResult;
    int nSign = (pA->nSign == pB->nSign) ? 0 : 1;
    if (MIN(pA->nUsed, pB->nUsed) >= 350)
        nResult = sub_0000000141449340(pA, pB, pC);
    else if (MIN(pA->nUsed, pB->nUsed) >= 80)
        nResult = sub_000000014144B790(pA, pB, pC);
    else
    {
        int nDigits = pA->nUsed + pB->nUsed + 1;
        if (nDigits < 512)
            nResult = sub_000000014144BFE0(pA, pB, pC, nDigits);
        else
            nResult = sub_0000000141449160(pA, pB, pC, nDigits);
    }
    pC->nSign = (pC->nUsed > 0) ? nSign : 0;
    return nResult;
}
