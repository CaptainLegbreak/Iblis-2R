struct Object_14065B7B0
{
    void** pVtbl;
};
extern void* g_000000014173D878[];   // 0x000000014173D878
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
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

// Deleting destructor of the base-class part: resets the vtable, destroys, then frees the object if asked.
// 0x000000014065B7B0
Object_14065B7B0* sub_000000014065B7B0(Object_14065B7B0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014173D878;
    ((Widget_14066E3D0*)((char*)pThis))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x4c8);
    }
    return pThis;
}
