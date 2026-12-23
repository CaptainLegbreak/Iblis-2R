struct Object_140CC2AB0;
struct Widget_140CFEEA0;
void sub_0000000140CFEEA0(Widget_140CFEEA0* pThis);   // 0x0000000140CFEEA0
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

// Deleting destructor: destroys the object, then frees it if asked.
// 0x0000000140CC2AB0
Object_140CC2AB0* sub_0000000140CC2AB0(Object_140CC2AB0* pThis, unsigned int nFlags)
{
    sub_0000000140CFEEA0((Widget_140CFEEA0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1f0);
    }
    return pThis;
}
