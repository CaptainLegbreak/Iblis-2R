// Returns the instance at 0x1435E1010, creating it first (0x141378580) when there is none yet.

void sub_0000000141378580();   // 0x0000000141378580
extern void* g_00000001435E1010;   // 0x00000001435E1010

// 0x00000001413784C0
void* sub_00000001413784C0()
{
    if (!g_00000001435E1010)
    {
        sub_0000000141378580();
    }

    return g_00000001435E1010;
}
