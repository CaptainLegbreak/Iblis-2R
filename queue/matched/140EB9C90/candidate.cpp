// Returns this type's id, taken once from the shared type-id counter on first use (thread-safe static).

extern "C" long __cdecl _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141DCBE74;   // 0x0000000141DCBE74

// 0x0000000140EB9C90
int sub_0000000140EB9C90()
{
    static int s_nTypeId = _InterlockedExchangeAdd(&g_0000000141DCBE74, 1);
    return s_nTypeId;
}
