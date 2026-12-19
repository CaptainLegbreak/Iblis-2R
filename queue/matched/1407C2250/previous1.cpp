extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)

// 0x00000001407C2250
char* sub_00000001407C2250(char* pThis)
{
    return _InterlockedDecrement((volatile long*)(pThis + 8)) == 0 ? pThis : 0;
}
