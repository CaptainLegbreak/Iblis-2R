struct sub_00000001413BEF70Strc
{
    char pad0[0x10];
    int n10;
    char pad14[0x1C];
    unsigned int nFlags;
    int n34;
};

// 0x00000001413BEF70
void sub_00000001413BEF70(sub_00000001413BEF70Strc* p)
{
    unsigned int nFlags = p->nFlags;
    int n = 0;
    if ((unsigned char)nFlags)
    {
        n = (nFlags & 1) * 2;
        nFlags >>= 1;
        if (nFlags & 1)
            n += 2;
    }
    n += p->n10;
    p->n34 = n;
}
