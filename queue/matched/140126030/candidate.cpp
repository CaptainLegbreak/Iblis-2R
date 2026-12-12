struct sub_0000000140126030Strc
{
    char pad0[0x128];
    unsigned int dwFlags;
};

sub_0000000140126030Strc* sub_000000014006EC60();   // 0x000000014006EC60

// 0x0000000140126030
int sub_0000000140126030()
{
    sub_0000000140126030Strc* p = sub_000000014006EC60();
    if (p)
        p->dwFlags |= 0x40000;
    return 1;
}
