// 0x00000001405F4A00  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Object_00000001405F7690;
struct Object_1405F4A00
{
    const void* pVtbl;
};
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};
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
extern const char g_0000000141651448[];   // 0x0000000141651448

// 0x00000001405F4A00
Object_1405F4A00* sub_00000001405F4A00(Object_1405F4A00* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141651448;
    ((Object_00000001405F7690*)pThis)->~Object_00000001405F7690();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x108);
    }
    return pThis;
}
