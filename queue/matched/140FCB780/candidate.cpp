struct sub_0000000140FCB780Strc
{
    char pad0[0x60];
    float fA;
    float fB;
    float fC;
};

// 0x0000000140FCB780
float sub_0000000140FCB780(sub_0000000140FCB780Strc* p)
{
    return ((p->fA + p->fB) * p->fA + (p->fB - p->fC) * p->fC) * 6.2831855f;
}
