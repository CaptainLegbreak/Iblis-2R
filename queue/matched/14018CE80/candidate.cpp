struct Settings_077F30 {
    unsigned int reserved[2];
    unsigned int ticks;
};
extern Settings_077F30* g_0000000141D22448; // 0x141D22448
extern unsigned int g_0000000141E7D704; // 0x141E7D704
struct D2UnitStrc;
void sub_00000001400B96B0(D2UnitStrc*, int, int); // 0x1400B96B0

// 0x14018CE80
int sub_000000014018CE80(D2UnitStrc* unit)
{
    unsigned int now = g_0000000141D22448->ticks;
    if (now > g_0000000141E7D704)
    {
        g_0000000141E7D704 = now + 200;
        sub_00000001400B96B0(unit, 1, 0);
    }
    return 1;
}
