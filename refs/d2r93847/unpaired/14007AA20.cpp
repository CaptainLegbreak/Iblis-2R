// Clears the flag 0x142A232D0 (atomic exchange), releases the lock 0x142A232B8 when 0x14122B180 says it is held,
// then runs 0x140D241A0. Written from the disassembly.

extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

extern unsigned char g_0000000142A232B8[];   // 0x0000000142A232B8
extern volatile char g_0000000142A232D0;   // 0x0000000142A232D0
bool sub_000000014122B180(void* pLock);   // 0x000000014122B180
void sub_000000014122B190(void* pMember);   // 0x000000014122B190
void sub_0000000140D241A0();   // 0x0000000140D241A0

// 0x000000014007AA20
void sub_000000014007AA20()
{
    _InterlockedExchange8(&g_0000000142A232D0, 0);
    if (sub_000000014122B180(g_0000000142A232B8))
        sub_000000014122B190(g_0000000142A232B8);
    sub_0000000140D241A0();
}
