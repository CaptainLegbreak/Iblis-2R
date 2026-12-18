// Returns the instance at 0x1435E0CC0, creating it first (0x14136A510) when there is none yet.

void sub_000000014136A510();   // 0x000000014136A510
extern void* g_00000001435E0CC0;   // 0x00000001435E0CC0

// 0x000000014136A4E0
void* sub_000000014136A4E0()
{
    if (!g_00000001435E0CC0)
    {
        sub_000000014136A510();
    }

    return g_00000001435E0CC0;
}
