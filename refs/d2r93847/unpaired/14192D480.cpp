// Returns the instance at 0x143BF9CE0, creating it first (0x14192D4B0) when there is none yet.

void sub_000000014192D4B0();   // 0x000000014192D4B0
extern void* g_0000000143BF9CE0;   // 0x0000000143BF9CE0

// 0x000000014192D480
void* sub_000000014192D480()
{
    if (!g_0000000143BF9CE0)
    {
        sub_000000014192D4B0();
    }

    return g_0000000143BF9CE0;
}
