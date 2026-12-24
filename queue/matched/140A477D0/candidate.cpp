struct sub_0000000140A477D0Strc
{
    char pad0[0x8];
    unsigned char nFlags;
    char pad9[0x7];
    int n10;
};

// 0x0000000140A477D0
int sub_0000000140A477D0(sub_0000000140A477D0Strc* p)
{
    return (p->nFlags & 2) ? 0x1B : p->n10;
}
