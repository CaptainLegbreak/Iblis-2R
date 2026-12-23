// Scalar deleting destructor: the destructor frees the owned buffer, then the base resets the vtable.
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the callee frees its argument (rcx holds the buffer); the void() declaration elsewhere drops it
void sub_00000001405B4DA0(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs sized operator delete: callers pass the size in rdx, which the definition ignores
extern const char g_00000001415E7568[];   // 0x00000001415E7568
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60

struct Object_14155136C
{
    const void* pVtbl;                      // 0x00
    char pad08[0x8];                       // 0x08
    void* pBuffer;                          // 0x10
};

// 0x000000014155136C
Object_14155136C* sub_000000014155136C(Object_14155136C* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E7568;
    sub_000000014157AA04(pThis->pBuffer);
    pThis->pVtbl = (const char*)g_00000001415E5B60;
    if (nFlags & 1)
        sub_00000001405B4DA0(pThis, 0x18);
    return pThis;
}
