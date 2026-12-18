// Returns the instance at 0x143BF9C00, creating it first (0x141929CE0) when there is none yet.

void sub_0000000141929CE0();   // 0x0000000141929CE0
extern void* g_0000000143BF9C00;   // 0x0000000143BF9C00

// 0x0000000141929CB0
void* sub_0000000141929CB0()
{
    if (!g_0000000143BF9C00)
    {
        sub_0000000141929CE0();
    }

    return g_0000000143BF9C00;
}
