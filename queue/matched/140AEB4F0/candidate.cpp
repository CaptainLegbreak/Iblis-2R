extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef void (*sub_0000000140AEB4F0_Fn)(void* pTarget, const void** ppValue);
extern sub_0000000140AEB4F0_Fn g_0000000141C2D870;   // 0x0000000141C2D870

// Calls the hook with the target and the address of a constant.
// 0x0000000140AEB4F0
void sub_0000000140AEB4F0(void* pTarget)
{
    const void* pValue = "";
    // non-original: compiler barrier and a volatile read, keep the store before the load and the hook in a register
    _ReadWriteBarrier();
    sub_0000000140AEB4F0_Fn pfn = *(sub_0000000140AEB4F0_Fn volatile*)&g_0000000141C2D870;
    pfn(pTarget, &pValue);
}
