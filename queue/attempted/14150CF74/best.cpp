extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)
extern char g_0000000141560380[];   // 0x0000000141560380

// 0x000000014150CF74
long sub_000000014150CF74(char* pLocale)
{
    if (pLocale && pLocale != g_0000000141560380)
        return _InterlockedDecrement((long volatile*)(pLocale + 0x15C));
    return 0x7FFFFFFF;
}
