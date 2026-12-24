extern "C" long _InterlockedIncrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedIncrement)

// 0x0000000140B45050
long sub_0000000140B45050(char* pThis)
{
    return _InterlockedIncrement((volatile long*)(pThis + 0x18));
}
