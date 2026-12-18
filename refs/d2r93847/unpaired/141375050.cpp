// Returns the instance at 0x1435E0F60, creating it first (0x1413750B0) when there is none yet.

void sub_00000001413750B0();   // 0x00000001413750B0
extern void* g_00000001435E0F60;   // 0x00000001435E0F60

// 0x0000000141375050
void* sub_0000000141375050()
{
    if (!g_00000001435E0F60)
    {
        sub_00000001413750B0();
    }

    return g_00000001435E0F60;
}
