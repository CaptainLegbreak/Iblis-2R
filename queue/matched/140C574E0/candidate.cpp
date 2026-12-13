extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

// 0x0000000140C574E0
char sub_0000000140C574E0(char* pThis)
{
    return _InterlockedExchange8((volatile char*)(pThis + 0x348), 1);
}
