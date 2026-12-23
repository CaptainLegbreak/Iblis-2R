struct Object_140CC3330
{
    char pad000[0x188];
    char tMember[0x40];                     // 0x188
};
struct Array_140CA9F90;
void sub_0000000140CA9F90(Array_140CA9F90* pArray);   // 0x0000000140CA9F90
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

// Deleting destructor: destroys the member at 0x188 and the base, then frees the object if asked.
// 0x0000000140CC3330
Object_140CC3330* sub_0000000140CC3330(Object_140CC3330* pThis, unsigned int nFlags)
{
    sub_0000000140CA9F90((Array_140CA9F90*)pThis->tMember);
    ((Widget_14066E3D0*)((char*)pThis))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x1c8);
    }
    return pThis;
}
