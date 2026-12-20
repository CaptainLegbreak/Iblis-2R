// libtommath mp_mul_2d (28-bit digits): c = a * 2**b.
struct mp_int
{
    int used;
    int alloc;
    int sign;
    unsigned int* dp;
};

int sub_00000001414D34A0(mp_int* a, mp_int* b);   // 0x00000001414D34A0
// iblis: differs mp_copy; the same mp_int its verified source calls IntArray_1414D34A0
int sub_00000001414D2B40(mp_int* a, int size);   // 0x00000001414D2B40
// iblis: differs mp_grow; the same mp_int its verified source calls IntArray_1414D2B40
int sub_00000001414D7640(mp_int* a, int b);   // 0x00000001414D7640

#define DIGIT_BIT 28
#define MP_MASK ((((unsigned int)1) << ((unsigned int)DIGIT_BIT)) - ((unsigned int)1))

// 0x00000001414D3370
int sub_00000001414D3370(mp_int* a, int b, mp_int* c)
{
    unsigned int d;
    int res;

    if (a != c)
    {
        if ((res = sub_00000001414D34A0(a, c)) != 0)
            return res;
    }

    if (c->alloc < (c->used + (b / DIGIT_BIT) + 1))
    {
        if ((res = sub_00000001414D2B40(c, c->used + (b / DIGIT_BIT) + 1)) != 0)
            return res;
    }

    if (b >= DIGIT_BIT)
    {
        if ((res = sub_00000001414D7640(c, b / DIGIT_BIT)) != 0)
            return res;
    }

    d = (unsigned int)(b % DIGIT_BIT);
    if (d != 0u)
    {
        unsigned int* tmpc;
        unsigned int shift;
        unsigned int mask;
        unsigned int r;
        unsigned int rr;
        int x;

        mask = (((unsigned int)1) << d) - (unsigned int)1;
        shift = (unsigned int)DIGIT_BIT - d;
        tmpc = c->dp;
        r = 0;
        for (x = 0; x < c->used; x++)
        {
            rr = (*tmpc >> shift) & mask;
            *tmpc = ((*tmpc << d) | r) & MP_MASK;
            ++tmpc;
            r = rr;
        }

        if (r != 0u)
            c->dp[(c->used)++] = r;
    }

    while (c->used > 0 && c->dp[c->used - 1] == 0u)
        --(c->used);
    if (c->used == 0)
        c->sign = 0;
    return 0;
}
