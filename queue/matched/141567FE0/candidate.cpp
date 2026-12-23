extern const char g_00000001415E80D8[];   // 0x00000001415E80D8
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime free, called with the buffer here
void sub_00000001405B4DA0(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs the sized delete, called with the object size here

struct sub_0000000141567FE0_Obj
{
    const void* pVtbl;
    void* p8;
    void* pA;
    void* pB;
    void* pC;
};

// Scalar deleting destructor: frees the three buffers, restores the base vtable, then deletes.
// 0x0000000141567FE0
sub_0000000141567FE0_Obj* sub_0000000141567FE0(sub_0000000141567FE0_Obj* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E80D8;
    sub_000000014157AA04(pThis->pA);
    sub_000000014157AA04(pThis->pB);
    sub_000000014157AA04(pThis->pC);
    pThis->pVtbl = (const char*)g_00000001415E5B60;
    if (nFlags & 1)
        sub_00000001405B4DA0(pThis, 0x58);
    return pThis;
}
