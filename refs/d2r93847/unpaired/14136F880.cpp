// Returns the instance at 0x1435E0E00, creating it first (0x14136F8B0) when there is none yet.

void sub_000000014136F8B0();   // 0x000000014136F8B0
extern void* g_00000001435E0E00;   // 0x00000001435E0E00

// 0x000000014136F880
void* sub_000000014136F880()
{
    if (!g_00000001435E0E00)
    {
        sub_000000014136F8B0();
    }

    return g_00000001435E0E00;
}
