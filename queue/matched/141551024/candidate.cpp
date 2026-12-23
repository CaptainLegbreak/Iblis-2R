// Scalar deleting destructor of a class whose destructor only resets the vtable; sized operator delete (0x40 bytes).
void operator delete(void* pMemory, unsigned long long nSize); // 0x00000001405B4DA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60
// iblis: differs legacy source spelling; ABI-identical to the verified type

struct Unk141551024 { void** pVtbl; };

// 0x0000000141551024
Unk141551024* sub_0000000141551024(Unk141551024* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E5B60;
    if (nFlags & 1)
        operator delete(pThis, 0x40);
    return pThis;
}
