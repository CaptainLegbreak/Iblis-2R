// Scalar deleting destructor of a class whose destructor only resets the vtable; sized operator delete (0x40 bytes).
void operator delete(void* pMemory, unsigned long long nSize); // 0x00000001405462D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_0000000141557B60[];   // 0x0000000141557B60

struct Unk1414C29E4 { void** pVtbl; };

// 0x00000001414C29E4
Unk1414C29E4* sub_00000001414C29E4(Unk1414C29E4* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141557B60;
    if (nFlags & 1)
        operator delete(pThis, 0x40);
    return pThis;
}
