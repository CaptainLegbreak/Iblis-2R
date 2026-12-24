struct sub_00000001401052B0Strc
{
    char pad0[0x128];
    unsigned int dwFlags;
};

sub_00000001401052B0Strc* sub_0000000140067500();   // 0x0000000140067500

// 0x00000001401052B0
int sub_00000001401052B0()
{
    sub_00000001401052B0Strc* p = sub_0000000140067500();
    if (p)
        p->dwFlags |= 0x40000;
    return 1;
}
