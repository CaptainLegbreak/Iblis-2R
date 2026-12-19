#include <cstring>

// libtommath's integer: digits of 28 bits.
struct mp_int
{
    int used;            // 0x00
    int alloc;           // 0x04
    int sign;            // 0x08
    unsigned int* dp;    // 0x10
};

int sub_00000001414D2B40(mp_int* a, int size);   // 0x00000001414D2B40
// iblis: differs mp_grow, declared on libtommath's mp_int (the verified tree names the struct IntArray_1414D2B40)

// Adds the magnitudes of a and b into c (s_mp_add).
// 0x00000001414D4E10
int sub_00000001414D4E10(mp_int* a, mp_int* b, mp_int* c)
{
    mp_int* x;
    int olduse, res, min, max;

    if (a->used > b->used)
    {
        min = b->used;
        max = a->used;
        x = a;
    }
    else
    {
        min = a->used;
        max = b->used;
        x = b;
    }

    if (c->alloc < max + 1)
    {
        if ((res = sub_00000001414D2B40(c, max + 1)) != 0)
        {
            return res;
        }
    }

    olduse = c->used;
    c->used = max + 1;

    {
        unsigned int u, *tmpa, *tmpb, *tmpc;
        int i;

        tmpa = a->dp;
        tmpb = b->dp;
        tmpc = c->dp;

        u = 0;
        for (i = 0; i < min; i++)
        {
            *tmpc = *tmpa++ + *tmpb++ + u;
            u = *tmpc >> 28;
            *tmpc++ &= 0x0FFFFFFF;
        }

        if (min != max)
        {
            for (; i < max; i++)
            {
                *tmpc = x->dp[i] + u;
                u = *tmpc >> 28;
                *tmpc++ &= 0x0FFFFFFF;
            }
        }

        *tmpc++ = u;

        for (i = c->used; i < olduse; i++)
        {
            *tmpc++ = 0;
        }
    }

    while (c->used > 0 && c->dp[c->used - 1] == 0)
    {
        --(c->used);
    }
    if (c->used == 0)
    {
        c->sign = 0;
    }
    return 0;
}
