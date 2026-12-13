// Returns this type's id, taken once from the shared type-id counter on first use (thread-safe static).

extern "C" long __cdecl _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248

// 0x0000000140F3DFC0
int sub_0000000140F3DFC0()
{
    static int s_nTypeId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    return s_nTypeId;
}
