// Scalar deleting destructor: the destructor frees the owned buffer, then the base resets the vtable.
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the callee frees its argument (rcx holds the buffer); the void() declaration elsewhere drops it
void sub_00000001405462D0(void* pMemory, unsigned long long nSize);   // 0x00000001405462D0
// iblis: differs sized operator delete: callers pass the size in rdx, which the definition ignores
extern const char g_0000000141559568[];   // 0x0000000141559568
extern void* g_0000000141557B60[];   // 0x0000000141557B60

struct Object_1414C2D2C
{
    const void* pVtbl;                      // 0x00
    char pad08[0x8];                       // 0x08
    void* pBuffer;                          // 0x10
};

// 0x00000001414C2D2C
Object_1414C2D2C* sub_00000001414C2D2C(Object_1414C2D2C* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141559568;
    sub_00000001414E8158(pThis->pBuffer);
    pThis->pVtbl = (const char*)g_0000000141557B60;
    if (nFlags & 1)
        sub_00000001405462D0(pThis, 0x18);
    return pThis;
}
