struct sub_00000001413911B0Strc
{
    char pad0[0x20];
    bool b20;
};

void sub_0000000141390BB0(sub_00000001413911B0Strc* p, int n);   // 0x0000000141390BB0

// 0x00000001413911B0
bool sub_00000001413911B0(sub_00000001413911B0Strc* p)
{
    sub_0000000141390BB0(p, 0);
    return p->b20;
}
