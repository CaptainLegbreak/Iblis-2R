struct mp_int
{
    int used;
    int alloc;
    int sign;
    unsigned int* dp;
};

int sub_0000000141444510(mp_int* a, int size);   // 0x0000000141444510

// 0x0000000141449010
int sub_0000000141449010(mp_int* a, int b)
{
    int x;
    int res;

    if (b <= 0)
        return 0;

    if (a->used == 0)
        return 0;

    if (a->alloc < a->used + b)
    {
        if ((res = sub_0000000141444510(a, a->used + b)) != 0)
            return res;
    }

    {
        unsigned int* top;
        unsigned int* bottom;

        a->used += b;
        top = a->dp + a->used - 1;
        bottom = (a->dp + a->used - 1) - b;

        for (x = a->used - 1; x >= b; x--)
            *top-- = *bottom--;

        top = a->dp;
        for (x = 0; x < b; x++)
            *top++ = 0;
    }
    return 0;
}
