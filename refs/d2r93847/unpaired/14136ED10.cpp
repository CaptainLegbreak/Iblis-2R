// Returns the instance at 0x1435E0DC0, creating it first (0x14136ED40) when there is none yet.

void sub_000000014136ED40();   // 0x000000014136ED40
extern void* g_00000001435E0DC0;   // 0x00000001435E0DC0

// 0x000000014136ED10
void* sub_000000014136ED10()
{
    if (!g_00000001435E0DC0)
    {
        sub_000000014136ED40();
    }

    return g_00000001435E0DC0;
}
