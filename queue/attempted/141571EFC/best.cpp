extern "C" int __vcrt_FlsFree(unsigned long nIndex);
extern unsigned long g_000000014198B1A0;   // 0x000000014198B1A0

// 0x0000000141571EFC
bool sub_0000000141571EFC()
{
    if (g_000000014198B1A0 != 0xFFFFFFFF) {
        __vcrt_FlsFree(g_000000014198B1A0);
        g_000000014198B1A0 = 0xFFFFFFFF;
    }
    return true;
}
