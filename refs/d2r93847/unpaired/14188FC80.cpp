// Returns the instance at 0x143BF8028, creating it first (0x14188FE20) when there is none yet.

void sub_000000014188FE20();   // 0x000000014188FE20
extern void* g_0000000143BF8028;   // 0x0000000143BF8028

// 0x000000014188FC80
void* sub_000000014188FC80()
{
    if (!g_0000000143BF8028)
    {
        sub_000000014188FE20();
    }

    return g_0000000143BF8028;
}
