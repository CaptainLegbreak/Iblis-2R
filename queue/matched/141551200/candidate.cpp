extern const char g_00000001415E7668[];   // 0x00000001415E7668
extern const char g_00000001415E5B60[];   // 0x00000001415E5B60
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime free, called with the buffer here
void operator delete(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs the sized delete, called with the object size here

struct sub_0000000141551200_Obj
{
    const void* pVtbl;
    void* p8;
    void* pA;
    void* p18;
    void* pB;
    void* pC;
};

// Scalar deleting destructor: frees the three buffers, restores the base vtable, then deletes.
// 0x0000000141551200
sub_0000000141551200_Obj* sub_0000000141551200(sub_0000000141551200_Obj* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E7668;
    sub_000000014157AA04(pThis->pA);
    sub_000000014157AA04(pThis->pB);
    sub_000000014157AA04(pThis->pC);
    pThis->pVtbl = g_00000001415E5B60;
    if (nFlags & 1)
        operator delete(pThis, 0x30);
    return pThis;
}
