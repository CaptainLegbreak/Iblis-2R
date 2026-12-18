// Returns the instance at 0x1435E0C80, creating it first (0x1413696B0) when there is none yet.

void sub_00000001413696B0();   // 0x00000001413696B0
extern void* g_00000001435E0C80;   // 0x00000001435E0C80

// 0x0000000141369680
void* sub_0000000141369680()
{
    if (!g_00000001435E0C80)
    {
        sub_00000001413696B0();
    }

    return g_00000001435E0C80;
}
