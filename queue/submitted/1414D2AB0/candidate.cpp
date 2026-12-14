// A multi-precision integer: digit count, allocated digits, sign (0 positive, 1 negative), digits.
struct BigInt_1414D2AB0
{
    int nUsed;                              // 0x00
    int nAlloc;                             // 0x04
    int nSign;                              // 0x08
    unsigned long long* pDigits;            // 0x10
};

int sub_00000001414D7970(BigInt_1414D2AB0* pA, BigInt_1414D2AB0* pB, BigInt_1414D2AB0* pC);   // 0x00000001414D7970
int sub_00000001414D9DC0(BigInt_1414D2AB0* pA, BigInt_1414D2AB0* pB, BigInt_1414D2AB0* pC);   // 0x00000001414D9DC0
int sub_00000001414DA610(BigInt_1414D2AB0* pA, BigInt_1414D2AB0* pB, BigInt_1414D2AB0* pC, int nDigits);   // 0x00000001414DA610
int sub_00000001414D7790(BigInt_1414D2AB0* pA, BigInt_1414D2AB0* pB, BigInt_1414D2AB0* pC, int nDigits);   // 0x00000001414D7790

#define MIN(x, y) (((x) < (y)) ? (x) : (y))

// c = a * b: Toom-3 for 350+ digits, Karatsuba for 80+, otherwise the column (comba) multiply when the result fits
// 512 digits or the schoolbook one; then sets c's sign (a zero result is positive).
// 0x00000001414D2AB0
int sub_00000001414D2AB0(BigInt_1414D2AB0* pA, BigInt_1414D2AB0* pB, BigInt_1414D2AB0* pC)
{
    int nResult;
    int nSign = (pA->nSign == pB->nSign) ? 0 : 1;
    if (MIN(pA->nUsed, pB->nUsed) >= 350)
        nResult = sub_00000001414D7970(pA, pB, pC);
    else if (MIN(pA->nUsed, pB->nUsed) >= 80)
        nResult = sub_00000001414D9DC0(pA, pB, pC);
    else
    {
        int nDigits = pA->nUsed + pB->nUsed + 1;
        if (nDigits < 512)
            nResult = sub_00000001414DA610(pA, pB, pC, nDigits);
        else
            nResult = sub_00000001414D7790(pA, pB, pC, nDigits);
    }
    pC->nSign = (pC->nUsed > 0) ? nSign : 0;
    return nResult;
}
