// LibTomMath mp_montgomery_calc_normalization with 28-bit digits: a = R mod b, by doubling 2^(bits-1) up to the
// next digit boundary and reducing after each step.

// mp_int: used digits, allocated digits, sign, digits.
struct MpInt_1414DC300
{
    int used;                               // 0x00
    int alloc;                              // 0x04
    int sign;                               // 0x08
    int n0C;                                // 0x0C
    unsigned int* dp;                       // 0x10
};

struct IntArray_1414D2B40;
int sub_00000001414D2B40(IntArray_1414D2B40* pArray, int nNeeded);   // 0x00000001414D2B40
int sub_00000001414DD6E0(IntArray_1414D2B40* pValue, int nBit);   // 0x00000001414DD6E0
struct BigInt_1414D4DC0;
int sub_00000001414D4DC0(const BigInt_1414D4DC0* pLeft, const BigInt_1414D4DC0* pRight);   // 0x00000001414D4DC0
struct MpInt_1414D4CA0;
int sub_00000001414D4CA0(MpInt_1414D4CA0* a, MpInt_1414D4CA0* b, MpInt_1414D4CA0* c);   // 0x00000001414D4CA0

#define DIGIT_BIT 28
#define MP_MASK ((1u << DIGIT_BIT) - 1)

inline int mp_count_bits(const MpInt_1414DC300* a)
{
    if (a->used == 0)
        return 0;
    int r = (a->used - 1) * DIGIT_BIT;
    unsigned int q = a->dp[a->used - 1];
    while (q > 0)
    {
        ++r;
        q >>= 1;
    }
    return r;
}

inline void mp_zero(MpInt_1414DC300* a)
{
    a->sign = 0;
    a->used = 0;
    unsigned int* tmp = a->dp;
    for (int n = 0; n < a->alloc; n++)
        *tmp++ = 0;
}

inline void mp_set(MpInt_1414DC300* a, unsigned int b)
{
    mp_zero(a);
    a->dp[0] = b & MP_MASK;
    a->used = (a->dp[0] != 0) ? 1 : 0;
}

inline int mp_mul_2(MpInt_1414DC300* a, MpInt_1414DC300* b)
{
    int x, res, oldused;
    if (b->alloc < (a->used + 1))
    {
        if ((res = sub_00000001414D2B40((IntArray_1414D2B40*)b, a->used + 1)) != 0)
            return res;
    }
    oldused = b->used;
    b->used = a->used;
    {
        unsigned int r, rr, *tmpa, *tmpb;
        tmpa = a->dp;
        tmpb = b->dp;
        r = 0;
        for (x = 0; x < a->used; x++)
        {
            rr = *tmpa >> ((unsigned int)DIGIT_BIT - 1);
            *tmpb++ = ((*tmpa++ << 1) | r) & MP_MASK;
            r = rr;
        }
        if (r != 0)
        {
            *tmpb = 1;
            ++(b->used);
        }
        tmpb = b->dp + b->used;
        for (x = b->used; x < oldused; x++)
            *tmpb++ = 0;
    }
    b->sign = a->sign;
    return 0;
}

// 0x00000001414DC300
int sub_00000001414DC300(MpInt_1414DC300* a, MpInt_1414DC300* b)
{
    int x, bits, res;
    bits = mp_count_bits(b) % DIGIT_BIT;
    if (b->used > 1)
    {
        if ((res = sub_00000001414DD6E0((IntArray_1414D2B40*)a, (b->used - 1) * DIGIT_BIT + bits - 1)) != 0)
            return res;
    }
    else
    {
        mp_set(a, 1);
        bits = 1;
    }
    for (x = bits - 1; x < (int)DIGIT_BIT; x++)
    {
        if ((res = mp_mul_2(a, a)) != 0)
            return res;
        if (sub_00000001414D4DC0((const BigInt_1414D4DC0*)a, (const BigInt_1414D4DC0*)b) != -1)
        {
            if ((res = sub_00000001414D4CA0((MpInt_1414D4CA0*)a, (MpInt_1414D4CA0*)b, (MpInt_1414D4CA0*)a)) != 0)
                return res;
        }
    }
    return 0;
}
