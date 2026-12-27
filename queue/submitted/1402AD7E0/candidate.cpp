// The Debug build's source for this function (Iblis-2R-Debug 0x140B66B30) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_140B66B30;
struct Object_140B66B30_1;
struct Object_140B66B30
{
    int _unk0x00[9];
};
struct Object_140B66B30_1
{
    long long _unk0x00[2];
};

struct Row_1402ADC20{int a[2];}; extern const Row_1402ADC20 g_00000001415703D0[12];   // 0x00000001415703D0
extern char g_00000001416441D0[];   // 0x00000001416441D0

extern Object_140B66B30_1 g_0000000141570710[];   // 0x0000000141570710

// 0x00000001402AD7E0
int sub_00000001402AD7E0(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5)
{
    if (nArg1 < 0)
    {
        nArg1 -= 2;
    }
    else
    {
        if (nArg1 > 0)
        {
            nArg1 += 2;
        }
    }
    if (nArg3 < 0)
    {
        nArg3 -= 2;
    }
    else
    {
        if (nArg3 > 0)
        {
            nArg3 += 2;
        }
    }
    int nLocal1 = ((int*)((Object_140B66B30*)g_00000001416441D0 + (nArg3 + nArg4 + 4)))[nArg1 + nArg2 + 4];
    if (nLocal1 == -1)
    {
        return 0;
    }
    if (nArg5 >= 4)
    {
        return g_00000001415703D0[nLocal1 - 1].a[nArg5 - 4];
    }
    return ((int*)(g_0000000141570710 + (nLocal1 - 1)))[nArg5];
}
