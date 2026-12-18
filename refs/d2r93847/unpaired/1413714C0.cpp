// Returns the instance at 0x1435E0E80, creating it first (0x1413714F0) when there is none yet.

void sub_00000001413714F0();   // 0x00000001413714F0
extern void* g_00000001435E0E80;   // 0x00000001435E0E80

// 0x00000001413714C0
void* sub_00000001413714C0()
{
    if (!g_00000001435E0E80)
    {
        sub_00000001413714F0();
    }

    return g_00000001435E0E80;
}
