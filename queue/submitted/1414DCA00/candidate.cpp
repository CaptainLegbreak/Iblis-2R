// LibTomMath mp_dr_reduce: reduces x modulo n in place, for a modulus of the form B^m - k (28-bit digits).
struct IntArray_1414D2B40;
int sub_00000001414D2B40(IntArray_1414D2B40* pArray, int nNeeded);   // 0x00000001414D2B40

struct MpInt_1414D4CA0
{
    int nUsed;                              // 0x00
    int nAlloc;                             // 0x04
    int nSign;                              // 0x08
    int n0C;                                // 0x0C
    unsigned int* pDigits;                  // 0x10
};
struct BigInt_1414D4DC0;
int sub_00000001414D4DC0(const BigInt_1414D4DC0* pLeft, const BigInt_1414D4DC0* pRight);   // 0x00000001414D4DC0
int sub_00000001414D4CA0(MpInt_1414D4CA0* a, MpInt_1414D4CA0* b, MpInt_1414D4CA0* c);   // 0x00000001414D4CA0

// 0x00000001414DCA00
int sub_00000001414DCA00(MpInt_1414D4CA0* x, MpInt_1414D4CA0* n, unsigned int k)
{
    int err, i, m;
    unsigned long long r;
    unsigned int mu, *tmpx1, *tmpx2;

    m = n->nUsed;
    if (x->nAlloc < m + m)
    {
        if ((err = sub_00000001414D2B40(reinterpret_cast<IntArray_1414D2B40*>(x), m + m)) != 0)
            return err;
    }

top:
    tmpx1 = x->pDigits;
    tmpx2 = x->pDigits + m;
    mu = 0;
    for (i = 0; i < m; i++)
    {
        r = ((unsigned long long)*tmpx2++) * ((unsigned long long)k) + *tmpx1 + mu;
        *tmpx1++ = (unsigned int)(r & 0x0FFFFFFF);
        mu = (unsigned int)(r >> 28);
    }
    *tmpx1++ = mu;
    for (i = m + 1; i < x->nUsed; i++)
        *tmpx1++ = 0;

    while (x->nUsed > 0 && x->pDigits[x->nUsed - 1] == 0)
        --x->nUsed;
    if (x->nUsed == 0)
        x->nSign = 0;

    if (sub_00000001414D4DC0(reinterpret_cast<BigInt_1414D4DC0*>(x), reinterpret_cast<BigInt_1414D4DC0*>(n)) != -1)
    {
        if ((err = sub_00000001414D4CA0(x, n, x)) != 0)
            return err;
        goto top;
    }
    return 0;
}
