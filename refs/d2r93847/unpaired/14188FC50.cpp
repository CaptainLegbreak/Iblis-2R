// Returns the instance at 0x143BF8020, creating it first (0x14188FE20) when there is none yet.

void sub_000000014188FE20();   // 0x000000014188FE20
extern void* g_0000000143BF8020;   // 0x0000000143BF8020

// 0x000000014188FC50
void* sub_000000014188FC50()
{
    if (!g_0000000143BF8020)
    {
        sub_000000014188FE20();
    }

    return g_0000000143BF8020;
}
