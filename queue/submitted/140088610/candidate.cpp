// The Debug build's source for this function (Iblis-2R-Debug 0x14046A3A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_14046AEB0_1;
struct Object_14046AEB0_2;
struct Object_14046A3A0;
struct Object_14046A3A0_1;
struct Object_14046A3A0
{
    void* _unk0x00[32];
};
struct Object_14046A3A0_1
{
    void* _unk0x00[32];
};

extern Object_14046AEB0_1 g_0000000141DDAFF0[];   // 0x0000000141DDAFF0
extern int g_0000000141DD23CC;   // 0x0000000141DD23CC
extern int g_0000000141DD23D8;   // 0x0000000141DD23D8
extern int g_0000000141DD23C4;   // 0x0000000141DD23C4
extern Object_14046AEB0_2 g_0000000141DD6FE0[];   // 0x0000000141DD6FE0
// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static int g_0000000149D53CB0;

// 0x0000000140088610
void sub_0000000140088610(int nArg1, int nArg2)
{
    switch (g_0000000141DD23C4)
    {
    case 0:
        return;
    case 2:
    {
        int nLocal1 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + nArg2))[nArg1 + g_0000000141DD23CC];
        if (!nLocal1)
        {
            nLocal1 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1 + g_0000000141DD23CC];
        }
        int nLocal2 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + (nArg2 + g_0000000141DD23D8)))[nArg1 + g_0000000141DD23CC];
        if (!nLocal2)
        {
            nLocal2 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + (nArg2 + g_0000000141DD23D8)))[nArg1 + g_0000000141DD23CC];
        }
        ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1] = nLocal1 * (256 - g_0000000149D53CB0) + nLocal2 * g_0000000149D53CB0 >> 8;
        break;
    }
    case 3:
    {
        int nLocal3 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + (nArg2 + g_0000000141DD23D8)))[nArg1];
        if (!nLocal3)
        {
            nLocal3 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + (nArg2 + g_0000000141DD23D8)))[nArg1];
        }
        int nLocal4 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + (nArg2 + g_0000000141DD23D8)))[nArg1 + g_0000000141DD23CC];
        if (!nLocal4)
        {
            nLocal4 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + (nArg2 + g_0000000141DD23D8)))[nArg1 + g_0000000141DD23CC];
        }
        ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1] = nLocal3 * (256 - g_0000000149D53CB0) + nLocal4 * g_0000000149D53CB0 >> 8;
        break;
    }
    case 1:
    {
        int nLocal5 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + nArg2))[nArg1 + g_0000000141DD23CC];
        if (!nLocal5)
        {
            nLocal5 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1 + g_0000000141DD23CC];
        }
        ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1] = nLocal5;
        break;
    }
    case 4:
    {
        int nLocal6 = ((int*)((Object_14046A3A0*)g_0000000141DD6FE0 + (nArg2 + g_0000000141DD23D8)))[nArg1];
        if (!nLocal6)
        {
            nLocal6 = ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + (nArg2 + g_0000000141DD23D8)))[nArg1];
        }
        ((int*)((Object_14046A3A0_1*)g_0000000141DDAFF0 + nArg2))[nArg1] = nLocal6;
    }
    }
}
