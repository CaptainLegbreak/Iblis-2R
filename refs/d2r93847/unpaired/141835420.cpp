// Returns the instance at 0x143BF6DD8, creating it first (0x141835FB0) when there is none yet.

void sub_0000000141835FB0();   // 0x0000000141835FB0
extern void* g_0000000143BF6DD8;   // 0x0000000143BF6DD8

// 0x0000000141835420
void* sub_0000000141835420()
{
    if (!g_0000000143BF6DD8)
    {
        sub_0000000141835FB0();
    }

    return g_0000000143BF6DD8;
}
