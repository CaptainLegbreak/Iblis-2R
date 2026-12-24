struct mp_int
{
    int used;
    int alloc;
    int sign;
    unsigned int* dp;
};

int sub_0000000141444510(mp_int* a, int size);   // 0x0000000141444510

// Multiplies a by b into c, keeping only the low digs digits, with column sums in a 64-bit accumulator.
// 0x000000014144BFE0
int sub_000000014144BFE0(const mp_int* a, const mp_int* b, mp_int* c, int digs)
{
    int olduse;
    int res;
    int pa;
    int ix;
    int iz;
    unsigned int W[512];
    unsigned long long _W;

    if (c->alloc < digs)
    {
        if ((res = sub_0000000141444510(c, digs)) != 0)
            return res;
    }

    pa = digs < a->used + b->used ? digs : a->used + b->used;

    _W = 0;
    for (ix = 0; ix < pa; ix++)
    {
        int tx;
        int ty;
        int iy;
        unsigned int* tmpx;
        unsigned int* tmpy;

        ty = b->used - 1 < ix ? b->used - 1 : ix;
        tx = ix - ty;

        tmpx = a->dp + tx;
        tmpy = b->dp + ty;

        iy = a->used - tx < ty + 1 ? a->used - tx : ty + 1;

        for (iz = 0; iz < iy; ++iz)
            _W += (unsigned long long)*tmpx++ * (unsigned long long)*tmpy--;

        W[ix] = (unsigned int)_W & 0x0FFFFFFF;
        _W = _W >> 28;
    }

    olduse = c->used;
    c->used = pa;

    {
        unsigned int* tmpc = c->dp;
        for (ix = 0; ix < pa; ix++)
            *tmpc++ = W[ix];

        for (; ix < olduse; ix++)
            *tmpc++ = 0;
    }

    while (c->used > 0 && c->dp[c->used - 1] == 0)
        --c->used;
    if (c->used == 0)
        c->sign = 0;
    return 0;
}
