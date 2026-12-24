extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

extern volatile char g_sub_00000001405DB570_Flag;   // 0x0000000141D39C98

// 0x00000001405DB570
char sub_00000001405DB570()
{
    return _InterlockedExchange8(&g_sub_00000001405DB570_Flag, 1);
}
