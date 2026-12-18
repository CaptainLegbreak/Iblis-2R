// Returns the instance at 0x1435E0D80, creating it first (0x14136DE70) when there is none yet.

void sub_000000014136DE70();   // 0x000000014136DE70
extern void* g_00000001435E0D80;   // 0x00000001435E0D80

// 0x000000014136DE40
void* sub_000000014136DE40()
{
    if (!g_00000001435E0D80)
    {
        sub_000000014136DE70();
    }

    return g_00000001435E0D80;
}
