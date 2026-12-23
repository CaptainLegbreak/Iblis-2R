extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int g_0000000141D66230;   // 0x0000000141D66230

// 0x00000001415846DC
long sub_00000001415846DC()
{
    return _InterlockedExchange((volatile long*)&g_0000000141D66230, 1);
}
