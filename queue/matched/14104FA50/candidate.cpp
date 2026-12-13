struct sub_000000014104FA50Strc
{
    char pad0[0x60];
    float fA;
    float fB;
    float fC;
};

// 0x000000014104FA50
float sub_000000014104FA50(sub_000000014104FA50Strc* p)
{
    return ((p->fA + p->fB) * p->fA + (p->fB - p->fC) * p->fC) * 6.2831855f;
}
