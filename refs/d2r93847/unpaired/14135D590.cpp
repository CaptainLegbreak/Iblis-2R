// Returns the instance at 0x1435E0A08, creating it first (0x14135D5C0) when there is none yet.

void sub_000000014135D5C0();   // 0x000000014135D5C0
extern void* g_00000001435E0A08;   // 0x00000001435E0A08

// 0x000000014135D590
void* sub_000000014135D590()
{
    if (!g_00000001435E0A08)
    {
        sub_000000014135D5C0();
    }

    return g_00000001435E0A08;
}
