// 0x000000014064C610  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Object_14064C610
{
    const void* pVtbl;
};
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
extern const char g_0000000141658BA0[];   // 0x0000000141658BA0

// 0x000000014064C610
Object_14064C610* sub_000000014064C610(Object_14064C610* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141658BA0;
    sub_00000001401865C0((void*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x2c8);
    }
    return pThis;
}
