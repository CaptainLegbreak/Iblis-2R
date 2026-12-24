extern const int g_000000014157AAAC;   // 0x000000014157AAAC
void sub_0000000140ACA190(void* pTarget, int nValue);   // 0x0000000140ACA190
// iblis: differs the caller loads rcx and edx just before the tail jump, so the callee takes a pointer and an int

// 0x0000000140ACA2A0
void sub_0000000140ACA2A0(void* pThis, void* pUnused, void* pTarget)
{
    sub_0000000140ACA190(pTarget, g_000000014157AAAC);
}
