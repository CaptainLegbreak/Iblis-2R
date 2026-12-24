struct sub_0000000141318340Strc
{
    char pad0[0x14];
    int n14;
    void* p18;
};

void sub_0000000141315B30(void* p);   // 0x0000000141315B30

// 0x0000000141318340
int sub_0000000141318340(sub_0000000141318340Strc* p)
{
    if (p->n14 >= 0)
        sub_0000000141315B30(p->p18);
    return 0;
}
