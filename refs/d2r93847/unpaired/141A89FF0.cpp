// Returns the instance at 0x143BFACE8, creating it first (0x141A8A320) when there is none yet.

void sub_0000000141A8A320();   // 0x0000000141A8A320
extern void* g_0000000143BFACE8;   // 0x0000000143BFACE8

// 0x0000000141A89FF0
void* sub_0000000141A89FF0()
{
    if (!g_0000000143BFACE8)
    {
        sub_0000000141A8A320();
    }

    return g_0000000143BFACE8;
}
