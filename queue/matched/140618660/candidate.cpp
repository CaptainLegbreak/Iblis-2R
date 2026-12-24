// 0x0000000140618660  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Owner_140186870;
struct Object_140618660
{
    const void* pVtbl;
};
void sub_0000000140186700(Owner_140186870* pThis);   // 0x0000000140186700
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
extern const char g_00000001416538A0[];   // 0x00000001416538A0

// 0x0000000140618660
Object_140618660* sub_0000000140618660(Object_140618660* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416538A0;
    sub_0000000140186700((Owner_140186870*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0xa90);
    }
    return pThis;
}
