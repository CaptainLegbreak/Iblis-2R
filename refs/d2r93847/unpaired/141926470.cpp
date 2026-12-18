// Returns the instance at 0x143BF9A98, creating it first (0x141926630) when there is none yet.

void sub_0000000141926630();   // 0x0000000141926630
extern void* g_0000000143BF9A98;   // 0x0000000143BF9A98

// 0x0000000141926470
void* sub_0000000141926470()
{
    if (!g_0000000143BF9A98)
    {
        sub_0000000141926630();
    }

    return g_0000000143BF9A98;
}
