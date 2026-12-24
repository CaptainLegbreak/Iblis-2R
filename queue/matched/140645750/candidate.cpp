// Deleting destructor: sets the class vtable, destroys the three 0x140-byte parts (last first), then frees the object
// if asked.
void sub_00000001401865C0(void* pThis);   // 0x00000001401865C0
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416580B0[];   // 0x00000001416580B0

struct Object_140645750
{
    void** pVtbl;                           // 0x000
    char tFirst[0x140 - 0x008];
    char tSecond[0x140];                    // 0x140
    char tThird[0x158];                     // 0x280
};

// 0x0000000140645750
Object_140645750* sub_0000000140645750(Object_140645750* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416580B0;
    sub_00000001401865C0(pThis->tThird);
    sub_00000001401865C0(pThis->tSecond);
    sub_00000001401865C0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x3D8);
    }
    return pThis;
}
