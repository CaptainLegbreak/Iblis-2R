struct sub_00000001413AD400Strc
{
    char pad0[0x90];
    long long n90;
    char pad98[0x10];
    long long nA8;
};

// 0x00000001413AD400
long long sub_00000001413AD400(sub_00000001413AD400Strc* p)
{
    return p->nA8 + p->n90;
}
