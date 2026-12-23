// 0x0000000140688050  lane 2r-djd1
// Deleting destructor: sets this class's vtable, runs the base destructor, then frees the object if asked.
struct Owner_1401C8C90;
struct Object_140688050
{
    const void* pVtbl;
};
void sub_00000001401C8B20(Owner_1401C8C90* pThis);   // 0x00000001401C8B20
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
extern const char g_0000000141740528[];   // 0x0000000141740528

// 0x0000000140688050
Object_140688050* sub_0000000140688050(Object_140688050* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141740528;
    sub_00000001401C8B20((Owner_1401C8C90*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xa90);
    }
    return pThis;
}
