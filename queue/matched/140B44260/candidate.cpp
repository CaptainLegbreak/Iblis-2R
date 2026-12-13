extern const int g_000000014165C8EC;   // 0x000000014165C8EC
void sub_0000000140B44150(void* pTarget, int nValue);   // 0x0000000140B44150
// iblis: differs the caller loads rcx and edx just before the tail jump, so the callee takes a pointer and an int

// 0x0000000140B44260
void sub_0000000140B44260(void* pThis, void* pUnused, void* pTarget)
{
    sub_0000000140B44150(pTarget, g_000000014165C8EC);
}
