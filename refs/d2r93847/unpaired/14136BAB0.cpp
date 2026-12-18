// Returns the instance at 0x1435E0D40, creating it first (0x14136BAE0) when there is none yet.

void sub_000000014136BAE0();   // 0x000000014136BAE0
extern void* g_00000001435E0D40;   // 0x00000001435E0D40

// 0x000000014136BAB0
void* sub_000000014136BAB0()
{
    if (!g_00000001435E0D40)
    {
        sub_000000014136BAE0();
    }

    return g_00000001435E0D40;
}
