extern "C" int __acrt_FlsFree(unsigned long nIndex);
extern unsigned long g_000000014189C660;   // 0x000000014189C660

// 0x0000000141507C98
bool sub_0000000141507C98()
{
    if (g_000000014189C660 != 0xFFFFFFFF) {
        __acrt_FlsFree(g_000000014189C660);
        g_000000014189C660 = 0xFFFFFFFF;
    }
    return true;
}
