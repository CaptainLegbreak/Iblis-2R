// 0x0000000141C7D150
extern unsigned int g_0000000141C7D150;
// 0x0000000141DDF164
extern int g_0000000141DDF164;
// 0x0000000141DDF160
extern int g_0000000141DDF160;

// 0x00000001400A1410
int sub_00000001400A1410(int nValue)
{
    if (g_0000000141C7D150 == 1 && nValue == 1)
    {
        nValue = g_0000000141DDF164 == 0 ? 2 : 0;
    }
    g_0000000141DDF164 = nValue;
    g_0000000141DDF160 = nValue;
    return nValue;
}
