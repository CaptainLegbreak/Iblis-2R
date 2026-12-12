struct sub_00000001404E2910Strc
{
    char pad0[0x168];
    bool b168;
};

void sub_00000001404E2DD0(sub_00000001404E2910Strc* p);   // 0x00000001404E2DD0

// 0x00000001404E2910
void sub_00000001404E2910(sub_00000001404E2910Strc* p)
{
    if (p->b168)
    {
        sub_00000001404E2DD0(p);
        p->b168 = false;
    }
}
