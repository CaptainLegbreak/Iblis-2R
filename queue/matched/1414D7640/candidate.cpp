struct mp_int
{
    int used;
    int alloc;
    int sign;
    unsigned int* dp;
};

int sub_00000001414D2B40(mp_int* a, int size);   // 0x00000001414D2B40

// 0x00000001414D7640
int sub_00000001414D7640(mp_int* a, int b)
{
    int x;
    int res;

    if (b <= 0)
        return 0;

    if (a->used == 0)
        return 0;

    if (a->alloc < a->used + b)
    {
        if ((res = sub_00000001414D2B40(a, a->used + b)) != 0)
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
