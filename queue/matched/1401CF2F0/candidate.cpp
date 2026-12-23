struct Settings_077F30 {
    unsigned int reserved[2];
    unsigned int ticks;
};
extern Settings_077F30* g_0000000141E11688; // 0x141E11688
extern unsigned int g_0000000141F6C984; // 0x141F6C984
struct D2UnitStrc;
void sub_00000001400D0DB0(D2UnitStrc*, int, int); // 0x1400D0DB0

// 0x1401CF2F0
int sub_00000001401CF2F0(D2UnitStrc* unit)
{
    unsigned int now = g_0000000141E11688->ticks;
    if (now > g_0000000141F6C984)
    {
        g_0000000141F6C984 = now + 200;
        sub_00000001400D0DB0(unit, 1, 0);
    }
    return 1;
}
