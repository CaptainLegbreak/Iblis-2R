// 0x0000000140C88830  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Object_140C88830
{
    const void* pVtbl;
};
struct Panel_140603E40
{
    ~Panel_140603E40();   // 0x0000000140603E40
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
extern const char g_00000001416AE518[];   // 0x00000001416AE518

// 0x0000000140C88830
Object_140C88830* sub_0000000140C88830(Object_140C88830* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416AE518;
    ((Panel_140603E40*)((void*)pThis))->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x5C8);
    }
    return pThis;
}
