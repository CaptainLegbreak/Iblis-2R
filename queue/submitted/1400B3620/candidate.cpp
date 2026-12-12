// 0x00000001419D4CC8
extern unsigned int g_00000001419D4CC8;
// 0x0000000141ECE43C
extern int g_0000000141ECE43C;
// 0x0000000141ECE438
extern int g_0000000141ECE438;

// 0x00000001400B3620
int sub_00000001400B3620(int nValue)
{
    if (((g_00000001419D4CC8 + 0x873D87A3) ^ 0xA6EFB2E7) == 1 && nValue == 1)
    {
        nValue = g_0000000141ECE43C == 0 ? 2 : 0;
    }
    g_0000000141ECE43C = nValue;
    g_0000000141ECE438 = nValue;
    return nValue;
}
