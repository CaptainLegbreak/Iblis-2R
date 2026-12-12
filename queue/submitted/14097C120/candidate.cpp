struct sub_000000014097C120Data
{
    unsigned long long a[8];
};

struct sub_000000014097C120Strc
{
    void* p0;
    sub_000000014097C120Data tData;
};

// 0x000000014097C120
void sub_000000014097C120(sub_000000014097C120Strc* p, sub_000000014097C120Data** ppOut)
{
    **ppOut = p->tData;
}
