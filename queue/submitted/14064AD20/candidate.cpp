extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

extern volatile char g_sub_000000014064AD20_Flag;   // 0x0000000141E28F18

// 0x000000014064AD20
char sub_000000014064AD20()
{
    return _InterlockedExchange8(&g_sub_000000014064AD20_Flag, 1);
}
