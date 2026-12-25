// iblis: std:c++17
// 0x0000000141C7D150
extern int g_0000000141C7D150;
// 0x0000000141DDF164
extern int g_0000000141DDF164;
// 0x0000000141DDF160
extern int g_0000000141DDF160;

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140097BD0();   // 0x0000000140097BD0
void sub_00000001407B3040(void* pObject, int nValue); // 0x00000001407B3040
// iblis: differs the second argument is passed as a full int (the cycled index), not a bool

static int GetMode()
{
    int c_nValue = g_0000000141DDF160; int nValue = c_nValue;
    if (g_0000000141C7D150 == 1 && nValue == 1)
    {
        nValue = g_0000000141DDF164 == 0 ? 2 : 0;
        g_0000000141DDF160 = nValue;
    }
    return nValue;
}

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x000000014012B9D0
void sub_000000014012B9D0(long long u0_, long long u1_, long long u2_)
{
    int& nIndex = *(int*)&u1_; nIndex = (GetMode() + 1) % 4;
    sub_00000001407B3040(((void*)sub_0000000140097BD0()), nIndex);
}
