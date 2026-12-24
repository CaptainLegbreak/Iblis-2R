// iblis: std:c++17
// 0x00000001419D4CC8
extern unsigned int g_00000001419D4CC8;
// 0x0000000141ECE43C
extern int g_0000000141ECE43C;
// 0x0000000141ECE438
extern int g_0000000141ECE438;

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A87A0();   // 0x00000001400A87A0
void sub_0000000140824160(void* pObject, int nValue); // 0x0000000140824160
// iblis: differs the second argument is passed as a full int (the cycled index), not a bool

static int GetMode()
{
    int c_nValue = g_0000000141ECE438; int nValue = c_nValue;
    if (((g_00000001419D4CC8 + 0x873D87A3) ^ 0xA6EFB2E7) == 1 && nValue == 1)
    {
        nValue = g_0000000141ECE43C == 0 ? 2 : 0;
        g_0000000141ECE438 = nValue;
    }
    return nValue;
}

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140156A90
void sub_0000000140156A90(long long u0_, long long u1_, long long u2_)
{
    int& nIndex = *(int*)&u1_; nIndex = (GetMode() + 1) % 4;
    sub_0000000140824160(((void*)sub_00000001400A87A0()), nIndex);
}
