extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)
extern char g_00000001415EE380[];   // 0x00000001415EE380

// 0x000000014159B634
long sub_000000014159B634(char* pLocale)
{
    if (pLocale && pLocale != g_00000001415EE380)
        return _InterlockedDecrement((long volatile*)(pLocale + 0x15C));
    return 0x7FFFFFFF;
}
