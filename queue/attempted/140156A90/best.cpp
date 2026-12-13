// 0x00000001419D4CC8
extern unsigned int g_00000001419D4CC8;
// 0x0000000141ECE43C
extern int g_0000000141ECE43C;
// 0x0000000141ECE438
extern int g_0000000141ECE438;

void* sub_00000001400A87A0();   // 0x00000001400A87A0
void sub_0000000140824160(void* pObject, int nValue);   // 0x0000000140824160
// iblis: differs the second argument is passed as a full int (the cycled index), not a bool

static int GetMode()
{
    int nValue = g_0000000141ECE438;
    if (((g_00000001419D4CC8 + 0x873D87A3) ^ 0xA6EFB2E7) == 1 && nValue == 1)
    {
        nValue = g_0000000141ECE43C == 0 ? 2 : 0;
        g_0000000141ECE438 = nValue;
    }
    return nValue;
}

// 0x0000000140156A90
void sub_0000000140156A90()
{
    int nIndex = (GetMode() + 1) % 4;
    sub_0000000140824160(sub_00000001400A87A0(), nIndex);
}
