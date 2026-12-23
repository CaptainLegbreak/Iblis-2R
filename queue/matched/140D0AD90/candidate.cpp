// 0x0000000140D0AD90  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Object_140D0AD90
{
    const void* pVtbl;
};
struct Panel_1406736F0
{
    ~Panel_1406736F0();   // 0x00000001406736F0
};
void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address
extern const char g_000000014179BA78[];   // 0x000000014179BA78

// 0x0000000140D0AD90
Object_140D0AD90* sub_0000000140D0AD90(Object_140D0AD90* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014179BA78;
    ((Panel_1406736F0*)((void*)pThis))->~Panel_1406736F0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x5C8);
    }
    return pThis;
}
