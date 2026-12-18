// Returns the instance at 0x143BF8010, creating it first (0x14188FE20) when there is none yet.

void sub_000000014188FE20();   // 0x000000014188FE20
extern void* g_0000000143BF8010;   // 0x0000000143BF8010

// 0x000000014188FCE0
void* sub_000000014188FCE0()
{
    if (!g_0000000143BF8010)
    {
        sub_000000014188FE20();
    }

    return g_0000000143BF8010;
}
