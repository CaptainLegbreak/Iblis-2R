struct sub_000000014097C120Data
{
    unsigned long long a[8];
};

struct sub_00000001409096E0Strc
{
    void* p0;
    sub_000000014097C120Data tData;
};

// 0x00000001409096E0
void sub_00000001409096E0(sub_00000001409096E0Strc* p, sub_000000014097C120Data** ppOut)
{
    **ppOut = p->tData;
}
