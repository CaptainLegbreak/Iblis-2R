extern const char g_00000001415598B8[];   // 0x00000001415598B8
extern void* g_0000000141557B60[];   // 0x0000000141557B60
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the runtime free, called with the buffer here
void sub_00000001405462D0(void* pMemory, unsigned long long nSize);   // 0x00000001405462D0
// iblis: differs the sized delete, called with the object size here

struct sub_00000001414C2C80_Obj
{
    const void* pVtbl;
    void* p8;
    void* pA;
    void* pB;
    void* pC;
};

// Scalar deleting destructor: frees the three buffers, restores the base vtable, then deletes.
// 0x00000001414C2C80
sub_00000001414C2C80_Obj* sub_00000001414C2C80(sub_00000001414C2C80_Obj* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415598B8;
    sub_00000001414E8158(pThis->pA);
    sub_00000001414E8158(pThis->pB);
    sub_00000001414E8158(pThis->pC);
    pThis->pVtbl = (const char*)g_0000000141557B60;
    if (nFlags & 1)
        sub_00000001405462D0(pThis, 0x58);
    return pThis;
}
