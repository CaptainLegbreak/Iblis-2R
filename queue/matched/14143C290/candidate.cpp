struct sub_000000014143C290Strc
{
    char pad0[0x90];
    long long n90;
    char pad98[0x10];
    long long nA8;
};

// 0x000000014143C290
long long sub_000000014143C290(sub_000000014143C290Strc* p)
{
    return p->nA8 + p->n90;
}
