// 0x0000000141550FBC  lane 2r-djd1
// Scalar deleting destructor of a 0x78-byte object (probably a locale facet): frees its four owned buffers, then the base resets the
// vtable.
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the callee frees its argument (rcx holds the buffer); the void() declaration elsewhere drops it
void sub_00000001405B4DA0(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs sized operator delete: callers pass the size in rdx, which the definition ignores
extern const char g_00000001415E7780[];   // 0x00000001415E7780
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60

struct Object_141550FBC
{
    const void* pVtbl;                      // 0x00
    char pad08[0x8];                        // 0x08
    void* pBuffer10;                        // 0x10
    char pad18[0x8];                        // 0x18
    void* pBuffer20;                       // 0x20
    void* pBuffer28;                        // 0x28
    void* pBuffer30;                           // 0x30
    char pad38[0x78 - 0x38];                // 0x38
};

// 0x0000000141550FBC
Object_141550FBC* sub_0000000141550FBC(Object_141550FBC* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E7780;
    sub_000000014157AA04(pThis->pBuffer10);
    sub_000000014157AA04(pThis->pBuffer20);
    sub_000000014157AA04(pThis->pBuffer28);
    sub_000000014157AA04(pThis->pBuffer30);
    pThis->pVtbl = (const char*)g_00000001415E5B60;
    if (nFlags & 1)
        sub_00000001405B4DA0(pThis, 0x78);
    return pThis;
}
