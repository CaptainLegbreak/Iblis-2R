// Returns the instance at 0x1435E0D00, creating it first (0x14136B090) when there is none yet.

void sub_000000014136B090();   // 0x000000014136B090
extern void* g_00000001435E0D00;   // 0x00000001435E0D00

// 0x000000014136B060
void* sub_000000014136B060()
{
    if (!g_00000001435E0D00)
    {
        sub_000000014136B090();
    }

    return g_00000001435E0D00;
}
