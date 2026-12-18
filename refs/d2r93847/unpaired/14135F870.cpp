// Returns the instance at 0x1435E0A50, creating it first (0x14135F910) when there is none yet.

void sub_000000014135F910();   // 0x000000014135F910
extern void* g_00000001435E0A50;   // 0x00000001435E0A50

// 0x000000014135F870
void* sub_000000014135F870()
{
    if (!g_00000001435E0A50)
    {
        sub_000000014135F910();
    }

    return g_00000001435E0A50;
}
