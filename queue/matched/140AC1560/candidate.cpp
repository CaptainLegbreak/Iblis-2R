struct sub_0000000140AC1560Strc
{
    char pad0[0x8];
    unsigned char nFlags;
    char pad9[0x7];
    int n10;
};

// 0x0000000140AC1560
int sub_0000000140AC1560(sub_0000000140AC1560Strc* p)
{
    return (p->nFlags & 2) ? 0x1B : p->n10;
}
