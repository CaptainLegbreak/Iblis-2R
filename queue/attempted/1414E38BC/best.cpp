extern "C" int __vcrt_FlsFree(unsigned long nIndex);
extern unsigned long g_000000014189C1A0;   // 0x000000014189C1A0

// 0x00000001414E38BC
bool sub_00000001414E38BC()
{
    if (g_000000014189C1A0 != 0xFFFFFFFF) {
        __vcrt_FlsFree(g_000000014189C1A0);
        g_000000014189C1A0 = 0xFFFFFFFF;
    }
    return true;
}
