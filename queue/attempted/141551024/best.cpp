// Scalar deleting destructor of a class whose destructor only resets the vtable; sized operator delete (0x40 bytes).
void sub_00000001405B4DA0(void* pMemory, unsigned long long nSize); // 0x00000001405B4DA0
extern void* g_00000001415E5B60[];   // 0x00000001415E5B60

struct Unk141551024 { void** pVtbl; };

// 0x0000000141551024
Unk141551024* sub_0000000141551024(Unk141551024* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001415E5B60;
    if (nFlags & 1)
        sub_00000001405B4DA0(pThis, 0x40);
    return pThis;
}
