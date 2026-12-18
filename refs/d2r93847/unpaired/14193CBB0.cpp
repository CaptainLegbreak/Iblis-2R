// Returns the instance at 0x143BF9ED0, creating it first (0x14193CBE0) when there is none yet.

void sub_000000014193CBE0();   // 0x000000014193CBE0
extern void* g_0000000143BF9ED0;   // 0x0000000143BF9ED0

// 0x000000014193CBB0
void* sub_000000014193CBB0()
{
    if (!g_0000000143BF9ED0)
    {
        sub_000000014193CBE0();
    }

    return g_0000000143BF9ED0;
}
