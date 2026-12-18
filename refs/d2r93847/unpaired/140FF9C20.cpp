// When the flag at 0x14282C2EE is set, runs 0x140FFA540 and then clears the flag atomically.

extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

void sub_0000000140FFA540();   // 0x0000000140FFA540
extern volatile char g_000000014282C2EE;   // 0x000000014282C2EE

// 0x0000000140FF9C20
void sub_0000000140FF9C20()
{
    if (g_000000014282C2EE)
    {
        sub_0000000140FFA540();
        _InterlockedExchange8(&g_000000014282C2EE, 0);
    }
}
