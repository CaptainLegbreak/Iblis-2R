extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int g_0000000141C77030;   // 0x0000000141C77030

// 0x00000001414F5FBC
long sub_00000001414F5FBC()
{
    return _InterlockedExchange((volatile long*)&g_0000000141C77030, 1);
}
