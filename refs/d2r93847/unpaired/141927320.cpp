// Returns the instance at 0x143BF9B50, creating it first (0x141927350) when there is none yet.

void sub_0000000141927350();   // 0x0000000141927350
extern void* g_0000000143BF9B50;   // 0x0000000143BF9B50

// 0x0000000141927320
void* sub_0000000141927320()
{
    if (!g_0000000143BF9B50)
    {
        sub_0000000141927350();
    }

    return g_0000000143BF9B50;
}
