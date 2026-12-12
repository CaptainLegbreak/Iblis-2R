extern "C" int __acrt_FlsFree(unsigned long nIndex);
extern unsigned long g_000000014198B660;   // 0x000000014198B660

// 0x0000000141596358
bool sub_0000000141596358()
{
    if (g_000000014198B660 != 0xFFFFFFFF) {
        __acrt_FlsFree(g_000000014198B660);
        g_000000014198B660 = 0xFFFFFFFF;
    }
    return true;
}
