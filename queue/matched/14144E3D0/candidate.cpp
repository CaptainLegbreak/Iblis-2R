// LibTomMath mp_dr_reduce: reduces x modulo n in place, for a modulus of the form B^m - k (28-bit digits).
struct IntArray_141444510;
int sub_0000000141444510(IntArray_141444510* pArray, int nNeeded);   // 0x0000000141444510

struct MpInt_141446670
{
    int nUsed;                              // 0x00
    int nAlloc;                             // 0x04
    int nSign;                              // 0x08
    int n0C;                                // 0x0C
    unsigned int* pDigits;                  // 0x10
};
struct BigInt_141446790;
int sub_0000000141446790(const BigInt_141446790* pLeft, const BigInt_141446790* pRight);   // 0x0000000141446790
int sub_0000000141446670(MpInt_141446670* a, MpInt_141446670* b, MpInt_141446670* c);   // 0x0000000141446670

// 0x000000014144E3D0
int sub_000000014144E3D0(MpInt_141446670* x, MpInt_141446670* n, unsigned int k)
{
    int err, i, m;
    unsigned long long r;
    unsigned int mu, *tmpx1, *tmpx2;

    m = n->nUsed;
    if (x->nAlloc < m + m)
    {
        if ((err = sub_0000000141444510(reinterpret_cast<IntArray_141444510*>(x), m + m)) != 0)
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

    if (sub_0000000141446790(reinterpret_cast<BigInt_141446790*>(x), reinterpret_cast<BigInt_141446790*>(n)) != -1)
    {
        if ((err = sub_0000000141446670(x, n, x)) != 0)
            return err;
        goto top;
    }
    return 0;
}
